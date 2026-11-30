#include "keyboard-capture-linux-state.h"

#include "keyboard-evdev-map.h"
#include "linux-capture-common.h"

#include <pthread.h>
#include <string.h>

static pthread_mutex_t state_lock = PTHREAD_MUTEX_INITIALIZER;
static bool device_keys[EVDEV_CORE_MAX_DEVICES][KEYBOARD_KEY_COUNT];
static bool logical_keys[KEYBOARD_KEY_COUNT];
static bool arrow_aliases[4];
static long key_press_sequences[KEYBOARD_KEY_COUNT];
static long alias_press_sequences[4];

static void update_aggregate_state(void)
{
	for (size_t key = 0; key < KEYBOARD_KEY_COUNT; key++) {
		bool down = false;
		for (size_t device = 0; device < EVDEV_CORE_MAX_DEVICES && !down; device++)
			down = device_keys[device][key];
		if (down && !logical_keys[key])
			key_press_sequences[key]++;
		logical_keys[key] = down;
	}

	static const enum keyboard_overlay_key arrow_keys[4] = {
		KEYBOARD_KEY_UP, KEYBOARD_KEY_LEFT, KEYBOARD_KEY_DOWN, KEYBOARD_KEY_RIGHT,
	};
	for (size_t i = 0; i < 4; i++) {
		const bool down = logical_keys[i] || logical_keys[arrow_keys[i]];
		if (down && !arrow_aliases[i])
			alias_press_sequences[i]++;
		arrow_aliases[i] = down;
	}
}

void keyboard_capture_linux_state_reset(void)
{
	pthread_mutex_lock(&state_lock);
	memset(device_keys, 0, sizeof(device_keys));
	memset(logical_keys, 0, sizeof(logical_keys));
	memset(arrow_aliases, 0, sizeof(arrow_aliases));
	memset(key_press_sequences, 0, sizeof(key_press_sequences));
	memset(alias_press_sequences, 0, sizeof(alias_press_sequences));
	pthread_mutex_unlock(&state_lock);
}

void keyboard_capture_linux_state_event(unsigned int device_slot, unsigned int ev_code, bool down)
{
	if (device_slot >= EVDEV_CORE_MAX_DEVICES)
		return;
	enum keyboard_overlay_key key;
	if (!keyboard_evdev_map_key(ev_code, &key))
		return;

	pthread_mutex_lock(&state_lock);
	if (device_keys[device_slot][key] != down) {
		device_keys[device_slot][key] = down;
		update_aggregate_state();
	}
	pthread_mutex_unlock(&state_lock);
}

void keyboard_capture_linux_state_remove_device(unsigned int device_slot)
{
	if (device_slot >= EVDEV_CORE_MAX_DEVICES)
		return;
	pthread_mutex_lock(&state_lock);
	memset(device_keys[device_slot], 0, sizeof(device_keys[device_slot]));
	update_aggregate_state();
	pthread_mutex_unlock(&state_lock);
}

void keyboard_capture_linux_state_snapshot(enum keyboard_capture_layout layout, bool use_arrow_aliases,
					   struct keyboard_capture_snapshot *snapshot)
{
	if (!snapshot)
		return;
	pthread_mutex_lock(&state_lock);
	for (size_t i = 0; i < KEYBOARD_KEY_COUNT; i++) {
		if (layout == KEYBOARD_LAYOUT_WASD && use_arrow_aliases && i < 4) {
			snapshot->pressed[i] = arrow_aliases[i];
			snapshot->press_sequences[i] = alias_press_sequences[i];
		} else {
			snapshot->pressed[i] = logical_keys[i];
			snapshot->press_sequences[i] = key_press_sequences[i];
		}
	}
	pthread_mutex_unlock(&state_lock);
}
