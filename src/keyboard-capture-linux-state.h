#pragma once

#include "keyboard-capture.h"

void keyboard_capture_linux_state_reset(void);
void keyboard_capture_linux_state_event(unsigned int device_slot, unsigned int ev_code, bool down);
void keyboard_capture_linux_state_remove_device(unsigned int device_slot);
void keyboard_capture_linux_state_snapshot(enum keyboard_capture_layout layout, bool arrow_aliases,
					   struct keyboard_capture_snapshot *snapshot);
