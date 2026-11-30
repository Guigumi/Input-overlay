#include "test_harness.h"

#include "evdev-core-linux.h"

#include <stdbool.h>

static void assert_classification(struct evdev_device_caps caps, bool expected_keyboard, bool expected_mouse)
{
	bool keyboard = !expected_keyboard;
	bool mouse = !expected_mouse;
	evdev_core_classify_device(&caps, &keyboard, &mouse);
	ASSERT_EQ_INT(expected_keyboard, keyboard);
	ASSERT_EQ_INT(expected_mouse, mouse);
}

static void test_keyboard_only_device(void)
{
	assert_classification((struct evdev_device_caps){.has_ev_key = true, .has_keyboard_key = true}, true, false);
}

static void test_mouse_only_device(void)
{
	assert_classification((struct evdev_device_caps){.has_ev_key = true, .has_btn_left = true}, false, true);
}

static void test_combined_device(void)
{
	assert_classification((struct evdev_device_caps){
				      .has_ev_key = true,
				      .has_keyboard_key = true,
				      .has_rel = true,
				      .has_rel_x = true,
				      .has_rel_y = true,
				      .has_btn_left = true,
			      },
			      true, true);
}

static void test_relative_only_device_is_mouse_not_keyboard(void)
{
	assert_classification((struct evdev_device_caps){
				      .has_ev_key = true,
				      .has_rel = true,
				      .has_rel_x = true,
			      },
			      false, true);
}

static void test_incomplete_capabilities_are_unsupported(void)
{
	assert_classification((struct evdev_device_caps){.has_keyboard_key = true}, false, false);
	assert_classification((struct evdev_device_caps){.has_ev_key = true}, false, false);
}

int main(void)
{
	RUN_TEST(test_keyboard_only_device);
	RUN_TEST(test_mouse_only_device);
	RUN_TEST(test_combined_device);
	RUN_TEST(test_relative_only_device_is_mouse_not_keyboard);
	RUN_TEST(test_incomplete_capabilities_are_unsupported);
	TEST_MAIN_END();
}
