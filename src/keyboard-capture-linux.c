#include "keyboard-capture.h"

#include "evdev-core-linux.h"
#include "keyboard-capture-linux-state.h"

#include <linux/input.h>
#include <stddef.h>

static bool capture_initialized;

static void keyboard_capture_on_event(void *context, unsigned int device_slot, unsigned int type, unsigned int code,
				      int value)
{
	(void)context;
	if (type == EVDEV_CORE_EVENT_DEVICE_REMOVED) {
		keyboard_capture_linux_state_remove_device(device_slot);
		return;
	}
	if (type == EV_KEY && (value == 0 || value == 1))
		keyboard_capture_linux_state_event(device_slot, code, value == 1);
}

bool keyboard_capture_initialize(void)
{
	if (capture_initialized)
		return true;
	keyboard_capture_linux_state_reset();
	capture_initialized = evdev_core_subscribe(keyboard_capture_on_event, NULL, true, false);
	return capture_initialized;
}

void keyboard_capture_shutdown(void)
{
	if (!capture_initialized)
		return;
	evdev_core_unsubscribe(keyboard_capture_on_event, NULL);
	capture_initialized = false;
	keyboard_capture_linux_state_reset();
}

void keyboard_capture_sample(enum keyboard_capture_layout layout, bool arrow_aliases,
			     struct keyboard_capture_snapshot *snapshot)
{
	keyboard_capture_linux_state_snapshot(layout, arrow_aliases, snapshot);
}
