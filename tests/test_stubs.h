#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "keyboard-capture.h"

extern long test_left_click_sequence;
extern long test_right_click_sequence;
extern bool test_left_button_down;
extern bool test_right_button_down;

void test_mouse_set_relative_available(bool available);
void test_mouse_set_absolute_available(bool available);
void test_mouse_set_relative_totals(int64_t x, int64_t y);

extern void test_key_set_pressed(enum keyboard_overlay_key key, bool pressed, long sequence);
