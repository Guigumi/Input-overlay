#include "mouse-capture-linux-state.h"

#include "linux-capture-common.h"

#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <pthread.h>
#include <string.h>

static pthread_mutex_t state_lock = PTHREAD_MUTEX_INITIALIZER;
static bool device_buttons[EVDEV_CORE_MAX_DEVICES][2];
static bool button_down[2];
static long button_press_sequences[2];
static int64_t relative_total_x;
static int64_t relative_total_y;

static void update_button_state(size_t button)
{
	bool down = false;
	for (size_t device = 0; device < EVDEV_CORE_MAX_DEVICES && !down; device++)
		down = device_buttons[device][button];
	if (down && !button_down[button])
		button_press_sequences[button]++;
	button_down[button] = down;
}

void mouse_capture_linux_state_reset(void)
{
	pthread_mutex_lock(&state_lock);
	memset(device_buttons, 0, sizeof(device_buttons));
	memset(button_down, 0, sizeof(button_down));
	memset(button_press_sequences, 0, sizeof(button_press_sequences));
	relative_total_x = 0;
	relative_total_y = 0;
	pthread_mutex_unlock(&state_lock);
}

void mouse_capture_linux_state_event(unsigned int device_slot, unsigned int type, unsigned int code, int value)
{
	if (device_slot >= EVDEV_CORE_MAX_DEVICES)
		return;
	pthread_mutex_lock(&state_lock);
	if (type == EV_REL) {
		if (code == REL_X)
			relative_total_x += value;
		else if (code == REL_Y)
			relative_total_y += value;
	} else if (type == EV_KEY && (value == 0 || value == 1)) {
		const size_t button = code == BTN_LEFT ? 0 : code == BTN_RIGHT ? 1 : 2;
		if (button < 2 && device_buttons[device_slot][button] != (value == 1)) {
			device_buttons[device_slot][button] = value == 1;
			update_button_state(button);
		}
	}
	pthread_mutex_unlock(&state_lock);
}

void mouse_capture_linux_state_remove_device(unsigned int device_slot)
{
	if (device_slot >= EVDEV_CORE_MAX_DEVICES)
		return;
	pthread_mutex_lock(&state_lock);
	for (size_t button = 0; button < 2; button++) {
		device_buttons[device_slot][button] = false;
		update_button_state(button);
	}
	pthread_mutex_unlock(&state_lock);
}

void mouse_capture_linux_state_totals(int64_t *x, int64_t *y)
{
	pthread_mutex_lock(&state_lock);
	*x = relative_total_x;
	*y = relative_total_y;
	pthread_mutex_unlock(&state_lock);
}

void mouse_capture_linux_state_buttons(long *left, long *right, bool *left_down, bool *right_down)
{
	pthread_mutex_lock(&state_lock);
	*left = button_press_sequences[0];
	*right = button_press_sequences[1];
	*left_down = button_down[0];
	*right_down = button_down[1];
	pthread_mutex_unlock(&state_lock);
}
