#include "test_harness.h"

#include "keyboard-capture.h"
#include "keyboard-evdev-map.h"

#include <linux/input-event-codes.h>

static void assert_key_mapping(unsigned int ev_code, enum keyboard_overlay_key expected)
{
	enum keyboard_overlay_key actual = KEYBOARD_KEY_COUNT;
	ASSERT_TRUE(keyboard_evdev_map_key(ev_code, &actual));
	ASSERT_EQ_INT(expected, actual);
}

static void test_letters_and_arrows(void)
{
	assert_key_mapping(KEY_W, KEYBOARD_KEY_W);
	assert_key_mapping(KEY_A, KEYBOARD_KEY_A);
	assert_key_mapping(KEY_S, KEYBOARD_KEY_S);
	assert_key_mapping(KEY_D, KEYBOARD_KEY_D);
	assert_key_mapping(KEY_UP, KEYBOARD_KEY_UP);
	assert_key_mapping(KEY_LEFT, KEYBOARD_KEY_LEFT);
	assert_key_mapping(KEY_DOWN, KEYBOARD_KEY_DOWN);
	assert_key_mapping(KEY_RIGHT, KEYBOARD_KEY_RIGHT);
}

static void test_modifiers_and_function_keys(void)
{
	assert_key_mapping(KEY_LEFTSHIFT, KEYBOARD_KEY_SHIFT);
	assert_key_mapping(KEY_RIGHTSHIFT, KEYBOARD_KEY_RIGHT_SHIFT);
	assert_key_mapping(KEY_LEFTCTRL, KEYBOARD_KEY_CTRL);
	assert_key_mapping(KEY_RIGHTCTRL, KEYBOARD_KEY_RIGHT_CTRL);
	assert_key_mapping(KEY_F1, KEYBOARD_KEY_F1);
	assert_key_mapping(KEY_F12, KEYBOARD_KEY_F12);
}

static void test_keypad_and_print_screen(void)
{
	assert_key_mapping(KEY_KP0, KEYBOARD_KEY_NUMPAD_0);
	assert_key_mapping(KEY_KPENTER, KEYBOARD_KEY_NUMPAD_ENTER);
	assert_key_mapping(KEY_ENTER, KEYBOARD_KEY_ENTER);
	assert_key_mapping(KEY_SYSRQ, KEYBOARD_KEY_PRINT_SCREEN);
}

static void test_unsupported_code_preserves_output(void)
{
	enum keyboard_overlay_key actual = KEYBOARD_KEY_COUNT;
	ASSERT_FALSE(keyboard_evdev_map_key(KEY_MAX + 1, &actual));
	ASSERT_EQ_INT(KEYBOARD_KEY_COUNT, actual);
}

int main(void)
{
	RUN_TEST(test_letters_and_arrows);
	RUN_TEST(test_modifiers_and_function_keys);
	RUN_TEST(test_keypad_and_print_screen);
	RUN_TEST(test_unsupported_code_preserves_output);
	TEST_MAIN_END();
}
