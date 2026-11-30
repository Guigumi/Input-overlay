#include "mouse-capture.h"

#include "evdev-core-linux.h"
#include "mouse-capture-linux-state.h"

#include <linux/input-event-codes.h>
#include <linux/input.h>

#include <stdatomic.h>
#include <stdio.h>

static bool capture_initialized;
static atomic_bool relative_input_seen;

static void mouse_capture_on_event(void *context, unsigned int device_slot, unsigned int type, unsigned int code,
				  int value)
{
	(void)context;
	if (type == EVDEV_CORE_EVENT_DEVICE_REMOVED) {
		mouse_capture_linux_state_remove_device(device_slot);
		return;
	}
	if (type == EV_REL && (code == REL_X || code == REL_Y))
		atomic_store(&relative_input_seen, true);
	mouse_capture_linux_state_event(device_slot, type, code, value);
}

bool mouse_capture_initialize(void)
{
	if (capture_initialized)
		return true;
	mouse_capture_linux_state_reset();
	atomic_store(&relative_input_seen, false);
	capture_initialized = evdev_core_subscribe(mouse_capture_on_event, NULL, false, true);
	return capture_initialized;
}

void mouse_capture_shutdown(void)
{
	if (!capture_initialized)
		return;
	evdev_core_unsubscribe(mouse_capture_on_event, NULL);
	capture_initialized = false;
	mouse_capture_linux_state_reset();
	atomic_store(&relative_input_seen, false);
}

size_t mouse_capture_get_monitor_count(void)
{
	return 1;
}

bool mouse_capture_get_monitor_name(size_t index, char *name, size_t name_size)
{
	if (index != 0 || !name || name_size == 0)
		return false;
	snprintf(name, name_size, "Display");
	return true;
}

bool mouse_capture_sample_position(int monitor_index, float *x, float *y)
{
	(void)monitor_index;
	(void)x;
	(void)y;
	return false;
}

void mouse_capture_get_relative_totals(int64_t *x, int64_t *y)
{
	mouse_capture_linux_state_totals(x, y);
}

bool mouse_capture_relative_available(void)
{
	return capture_initialized && atomic_load(&relative_input_seen);
}

bool mouse_capture_detect_game_mode(void)
{
	return false;
}

void mouse_capture_get_button_sequences(long *left, long *right)
{
	bool left_down;
	bool right_down;
	mouse_capture_linux_state_buttons(left, right, &left_down, &right_down);
}

void mouse_capture_sample_button_sequences(long *left, long *right, bool *left_down, bool *right_down)
{
	mouse_capture_linux_state_buttons(left, right, left_down, right_down);
}
