#pragma once

#include <stdbool.h>
#include <stdint.h>

void mouse_capture_linux_state_reset(void);
void mouse_capture_linux_state_event(unsigned int device_slot, unsigned int type, unsigned int code, int value);
void mouse_capture_linux_state_remove_device(unsigned int device_slot);
void mouse_capture_linux_state_totals(int64_t *x, int64_t *y);
void mouse_capture_linux_state_buttons(long *left, long *right, bool *left_down, bool *right_down);
