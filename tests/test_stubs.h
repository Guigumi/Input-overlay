#pragma once

#include <stdbool.h>
#include "keyboard-capture.h"

extern long test_left_click_sequence;
extern long test_right_click_sequence;
extern bool test_left_button_down;
extern bool test_right_button_down;

extern void test_key_set_pressed(enum keyboard_overlay_key key, bool pressed, long sequence);
