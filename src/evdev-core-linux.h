#pragma once

#include "linux-capture-common.h"

#include <stdbool.h>
#include <limits.h>

#define EVDEV_CORE_EVENT_DEVICE_REMOVED UINT_MAX

typedef void (*evdev_event_callback)(void *context, unsigned int device_slot, unsigned int type, unsigned int code,
				    int value);

struct evdev_device_caps {
	bool has_ev_key;
	bool has_keyboard_key;
	bool has_rel;
	bool has_rel_x;
	bool has_rel_y;
	bool has_btn_left;
	bool has_btn_right;
};

void evdev_core_classify_device(const struct evdev_device_caps *caps, bool *keyboard, bool *mouse);
bool evdev_core_subscribe(evdev_event_callback callback, void *context, bool keyboard, bool mouse);
void evdev_core_unsubscribe(evdev_event_callback callback, void *context);
