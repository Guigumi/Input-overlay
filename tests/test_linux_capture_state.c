#include "test_harness.h"

#include "keyboard-capture.h"
#include "keyboard-capture-linux-state.h"
#include "keyboard-evdev-map.h"
#include "mouse-capture-linux-state.h"

#include <linux/input-event-codes.h>
#include <linux/input.h>
#include <stdint.h>

static void test_keyboard_aggregates_devices_and_preserves_tap_sequence(void)
{
	keyboard_capture_linux_state_reset();
	struct keyboard_capture_snapshot snapshot = {0};
	keyboard_capture_linux_state_event(0, KEY_D, 1);
	keyboard_capture_linux_state_event(0, KEY_D, 0);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_FALSE(snapshot.pressed[KEYBOARD_KEY_D]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_D]);

	keyboard_capture_linux_state_event(0, KEY_W, 1);
	keyboard_capture_linux_state_event(1, KEY_W, 1);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_TRUE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);

	keyboard_capture_linux_state_event(0, KEY_W, 0);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_TRUE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);

	keyboard_capture_linux_state_event(1, KEY_W, 0);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_FALSE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);
}

static void test_keyboard_alias_stays_down_when_letter_is_released(void)
{
	keyboard_capture_linux_state_reset();
	struct keyboard_capture_snapshot snapshot = {0};
	keyboard_capture_linux_state_event(0, KEY_W, 1);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_WASD, true, &snapshot);
	ASSERT_TRUE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);

	keyboard_capture_linux_state_event(0, KEY_UP, 1);
	keyboard_capture_linux_state_event(0, KEY_W, 0);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_WASD, true, &snapshot);
	ASSERT_TRUE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);

	keyboard_capture_linux_state_event(0, KEY_UP, 0);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_WASD, true, &snapshot);
	ASSERT_FALSE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);
}

static void test_mouse_aggregates_button_state_and_relative_motion(void)
{
	mouse_capture_linux_state_reset();
	mouse_capture_linux_state_event(0, EV_KEY, BTN_LEFT, 1);
	mouse_capture_linux_state_event(1, EV_KEY, BTN_LEFT, 1);
	mouse_capture_linux_state_event(0, EV_KEY, BTN_LEFT, 0);
	long left = 0;
	long right = 0;
	bool left_down = false;
	bool right_down = false;
	mouse_capture_linux_state_buttons(&left, &right, &left_down, &right_down);
	ASSERT_TRUE(left_down);
	ASSERT_FALSE(right_down);
	ASSERT_EQ_INT(1, left);
	ASSERT_EQ_INT(0, right);

	mouse_capture_linux_state_event(1, EV_KEY, BTN_LEFT, 0);
	mouse_capture_linux_state_event(0, EV_KEY, BTN_RIGHT, 1);
	mouse_capture_linux_state_event(0, EV_KEY, BTN_RIGHT, 0);
	mouse_capture_linux_state_event(0, EV_REL, REL_X, -7);
	mouse_capture_linux_state_event(1, EV_REL, REL_X, 4);
	mouse_capture_linux_state_event(1, EV_REL, REL_Y, 9);
	mouse_capture_linux_state_buttons(&left, &right, &left_down, &right_down);
	ASSERT_FALSE(left_down);
	ASSERT_FALSE(right_down);
	ASSERT_EQ_INT(1, left);
	ASSERT_EQ_INT(1, right);

	int64_t x = 0;
	int64_t y = 0;
	mouse_capture_linux_state_totals(&x, &y);
	ASSERT_EQ_INT(-3, x);
	ASSERT_EQ_INT(9, y);
}

static void test_device_removal_releases_its_pressed_keys_and_buttons(void)
{
	keyboard_capture_linux_state_reset();
	mouse_capture_linux_state_reset();
	struct keyboard_capture_snapshot snapshot = {0};
	keyboard_capture_linux_state_event(3, KEY_A, 1);
	mouse_capture_linux_state_event(3, EV_KEY, BTN_RIGHT, 1);
	keyboard_capture_linux_state_remove_device(3);
	mouse_capture_linux_state_remove_device(3);
	keyboard_capture_linux_state_snapshot(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_FALSE(snapshot.pressed[KEYBOARD_KEY_A]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_A]);
	long left = 0;
	long right = 0;
	bool left_down = false;
	bool right_down = true;
	mouse_capture_linux_state_buttons(&left, &right, &left_down, &right_down);
	ASSERT_FALSE(right_down);
	ASSERT_EQ_INT(1, right);
}

int main(void)
{
	RUN_TEST(test_keyboard_aggregates_devices_and_preserves_tap_sequence);
	RUN_TEST(test_keyboard_alias_stays_down_when_letter_is_released);
	RUN_TEST(test_mouse_aggregates_button_state_and_relative_motion);
	RUN_TEST(test_device_removal_releases_its_pressed_keys_and_buttons);
	TEST_MAIN_END();
}
