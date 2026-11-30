#define _POSIX_C_SOURCE 200809L

#include "mouse-capture-linux-x11.h"

#include <xcb/randr.h>
#include <xcb/xcb.h>
#include <xcb/xproto.h>

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MONITOR_CACHE_MAX 32u
#define MONITOR_CACHE_NS 2000000000ull

struct named_monitor {
	struct mouse_capture_linux_rect bounds;
	char name[64];
};

static pthread_mutex_t x11_lock = PTHREAD_MUTEX_INITIALIZER;
static xcb_connection_t *connection;
static xcb_screen_t *screen;
static xcb_window_t root_window;
static int connection_attempted;
static struct named_monitor monitors[MONITOR_CACHE_MAX];
static struct mouse_capture_linux_rect monitor_bounds[MONITOR_CACHE_MAX];
static size_t monitor_count;
static struct mouse_capture_linux_rect virtual_desktop;
static uint64_t monitors_last_refresh_ns;

static uint64_t monotonic_ns(void)
{
	struct timespec now;
	if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
		return 0;
	return (uint64_t)now.tv_sec * 1000000000ull + (uint64_t)now.tv_nsec;
}

bool mouse_capture_linux_x11_normalize_position(const struct mouse_capture_linux_rect *desktop,
					       const struct mouse_capture_linux_rect *monitor_list, size_t count,
					       int monitor_index, int cursor_x, int cursor_y, float *x, float *y)
{
	if (!x || !y)
		return false;
	*x = 0.5f;
	*y = 0.5f;
	if (!desktop || desktop->width <= 0 || desktop->height <= 0)
		return false;

	const struct mouse_capture_linux_rect *bounds = desktop;
	bool selected_monitor = monitor_index >= 0 && (size_t)monitor_index < count;
	if (selected_monitor) {
		if (!monitor_list || monitor_list[monitor_index].width <= 0 || monitor_list[monitor_index].height <= 0)
			return false;
		bounds = &monitor_list[monitor_index];
		if (cursor_x < bounds->x || cursor_x >= bounds->x + bounds->width || cursor_y < bounds->y ||
		    cursor_y >= bounds->y + bounds->height)
			return false;
	}
	*x = (float)(cursor_x - bounds->x) / (float)bounds->width;
	*y = (float)(cursor_y - bounds->y) / (float)bounds->height;
	if (*x < 0.0f)
		*x = 0.0f;
	else if (*x > 1.0f)
		*x = 1.0f;
	if (*y < 0.0f)
		*y = 0.0f;
	else if (*y > 1.0f)
		*y = 1.0f;
	return true;
}

static bool connect_x11(void)
{
	if (connection)
		return xcb_connection_has_error(connection) == 0;
	if (connection_attempted)
		return false;
	connection_attempted = 1;
	int screen_number = 0;
	connection = xcb_connect(NULL, &screen_number);
	if (!connection || xcb_connection_has_error(connection)) {
		if (connection)
			xcb_disconnect(connection);
		connection = NULL;
		return false;
	}
	const xcb_query_extension_reply_t *randr = xcb_get_extension_data(connection, &xcb_randr_id);
	if (!randr || !randr->present) {
		xcb_disconnect(connection);
		connection = NULL;
		return false;
	}
	xcb_screen_iterator_t screens = xcb_setup_roots_iterator(xcb_get_setup(connection));
	for (int i = 0; screens.rem && i < screen_number; i++)
		xcb_screen_next(&screens);
	if (!screens.rem) {
		xcb_disconnect(connection);
		connection = NULL;
		return false;
	}
	screen = screens.data;
	root_window = screen->root;
	return true;
}

static bool get_atom(const char *name, xcb_atom_t *atom)
{
	const xcb_intern_atom_cookie_t cookie = xcb_intern_atom(connection, 0, (uint16_t)strlen(name), name);
	xcb_intern_atom_reply_t *reply = xcb_intern_atom_reply(connection, cookie, NULL);
	if (!reply)
		return false;
	*atom = reply->atom;
	free(reply);
	return true;
}

static void refresh_monitors(void)
{
	const uint64_t now = monotonic_ns();
	if (monitors_last_refresh_ns && now - monitors_last_refresh_ns < MONITOR_CACHE_NS)
		return;
	monitors_last_refresh_ns = now;
	monitor_count = 0;
	virtual_desktop = (struct mouse_capture_linux_rect){0};

	xcb_generic_error_t *error = NULL;
	xcb_randr_get_monitors_reply_t *reply =
		xcb_randr_get_monitors_reply(connection, xcb_randr_get_monitors(connection, root_window, 1), &error);
	free(error);
	if (!reply)
		return;

	xcb_randr_monitor_info_iterator_t iter = xcb_randr_get_monitors_monitors_iterator(reply);
	int right = 0;
	int bottom = 0;
	int left = 0;
	int top = 0;
	for (; iter.rem && monitor_count < MONITOR_CACHE_MAX; xcb_randr_monitor_info_next(&iter)) {
		const xcb_randr_monitor_info_t *info = iter.data;
		struct named_monitor *monitor = &monitors[monitor_count];
		monitor->bounds = (struct mouse_capture_linux_rect){info->x, info->y, info->width, info->height};
		monitor_bounds[monitor_count] = monitor->bounds;
		xcb_get_atom_name_reply_t *name =
			xcb_get_atom_name_reply(connection, xcb_get_atom_name(connection, info->name), NULL);
		if (name) {
			size_t length = (size_t)xcb_get_atom_name_name_length(name);
			if (length >= sizeof(monitor->name))
				length = sizeof(monitor->name) - 1;
			memcpy(monitor->name, xcb_get_atom_name_name(name), length);
			monitor->name[length] = '\0';
			free(name);
		} else {
			snprintf(monitor->name, sizeof(monitor->name), "Monitor %zu", monitor_count + 1);
		}
		if (monitor_count == 0) {
			left = monitor->bounds.x;
			top = monitor->bounds.y;
			right = monitor->bounds.x + monitor->bounds.width;
			bottom = monitor->bounds.y + monitor->bounds.height;
		} else {
			if (monitor->bounds.x < left)
				left = monitor->bounds.x;
			if (monitor->bounds.y < top)
				top = monitor->bounds.y;
			if (monitor->bounds.x + monitor->bounds.width > right)
				right = monitor->bounds.x + monitor->bounds.width;
			if (monitor->bounds.y + monitor->bounds.height > bottom)
				bottom = monitor->bounds.y + monitor->bounds.height;
		}
		monitor_count++;
	}
	free(reply);
	if (monitor_count)
		virtual_desktop = (struct mouse_capture_linux_rect){left, top, right - left, bottom - top};
}

size_t mouse_capture_linux_x11_get_monitor_count(void)
{
	pthread_mutex_lock(&x11_lock);
	const bool available = connect_x11();
	if (available)
		refresh_monitors();
	const size_t count = available ? monitor_count : 0;
	pthread_mutex_unlock(&x11_lock);
	return count;
}

bool mouse_capture_linux_x11_get_monitor_name(size_t index, char *name, size_t name_size)
{
	if (!name || !name_size)
		return false;
	pthread_mutex_lock(&x11_lock);
	const bool available = connect_x11();
	if (available)
		refresh_monitors();
	const bool found = available && index < monitor_count;
	if (found)
		snprintf(name, name_size, "%s", monitors[index].name);
	else
		name[0] = '\0';
	pthread_mutex_unlock(&x11_lock);
	return found;
}

bool mouse_capture_linux_x11_sample_position(int monitor_index, float *x, float *y)
{
	if (!x || !y)
		return false;
	*x = 0.5f;
	*y = 0.5f;
	pthread_mutex_lock(&x11_lock);
	if (!connect_x11()) {
		pthread_mutex_unlock(&x11_lock);
		return false;
	}
	refresh_monitors();
	if (!monitor_count) {
		pthread_mutex_unlock(&x11_lock);
		return false;
	}
	xcb_query_pointer_reply_t *pointer =
		xcb_query_pointer_reply(connection, xcb_query_pointer(connection, root_window), NULL);
	if (!pointer) {
		pthread_mutex_unlock(&x11_lock);
		return false;
	}
	const bool sampled = pointer->same_screen &&
		mouse_capture_linux_x11_normalize_position(
				     &virtual_desktop, monitor_bounds, monitor_count, monitor_index,
				     pointer->root_x, pointer->root_y, x, y);
	free(pointer);
	pthread_mutex_unlock(&x11_lock);
	return sampled;
}

bool mouse_capture_linux_x11_detect_game_mode(void)
{
	pthread_mutex_lock(&x11_lock);
	if (!connect_x11()) {
		pthread_mutex_unlock(&x11_lock);
		return false;
	}
	xcb_atom_t active_window_atom;
	xcb_atom_t state_atom;
	xcb_atom_t fullscreen_atom;
	if (!get_atom("_NET_ACTIVE_WINDOW", &active_window_atom) || !get_atom("_NET_WM_STATE", &state_atom) ||
	    !get_atom("_NET_WM_STATE_FULLSCREEN", &fullscreen_atom)) {
		pthread_mutex_unlock(&x11_lock);
		return false;
	}
	xcb_get_property_reply_t *active_reply =
		xcb_get_property_reply(connection,
				       xcb_get_property(connection, 0, root_window, active_window_atom, XCB_ATOM_WINDOW, 0, 1),
				       NULL);
	if (!active_reply || xcb_get_property_value_length(active_reply) < (int)sizeof(xcb_window_t)) {
		free(active_reply);
		pthread_mutex_unlock(&x11_lock);
		return false;
	}
	const xcb_window_t active_window = *(xcb_window_t *)xcb_get_property_value(active_reply);
	free(active_reply);
	xcb_get_property_reply_t *state_reply =
		xcb_get_property_reply(connection,
				       xcb_get_property(connection, 0, active_window, state_atom, XCB_ATOM_ATOM, 0, 64),
				       NULL);
	bool fullscreen = false;
	if (state_reply && state_reply->format == 32) {
		const xcb_atom_t *states = xcb_get_property_value(state_reply);
		const int count = xcb_get_property_value_length(state_reply) / (int)sizeof(*states);
		for (int i = 0; i < count; i++)
			fullscreen = fullscreen || states[i] == fullscreen_atom;
	}
	free(state_reply);
	pthread_mutex_unlock(&x11_lock);
	return fullscreen;
}

void mouse_capture_linux_x11_shutdown(void)
{
	pthread_mutex_lock(&x11_lock);
	if (connection)
		xcb_disconnect(connection);
	connection = NULL;
	screen = NULL;
	root_window = XCB_WINDOW_NONE;
	connection_attempted = 0;
	monitor_count = 0;
	monitors_last_refresh_ns = 0;
	virtual_desktop = (struct mouse_capture_linux_rect){0};
	pthread_mutex_unlock(&x11_lock);
}
