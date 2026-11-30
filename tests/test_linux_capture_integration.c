#include "test_harness.h"

#include "evdev-core-linux.h"
#include "keyboard-capture.h"
#include "mouse-capture.h"

#include <linux/input-event-codes.h>
#include <linux/input.h>

struct test_subscription {
	evdev_event_callback callback;
	void *context;
	bool keyboard;
	bool mouse;
};

static struct test_subscription subscriptions[2];
static size_t subscription_count;
static bool subscribe_result = true;

bool evdev_core_subscribe(evdev_event_callback callback, void *context, bool keyboard, bool mouse)
{
	if (!subscribe_result || subscription_count >= 2)
		return false;
	subscriptions[subscription_count++] = (struct test_subscription){
		.callback = callback,
		.context = context,
		.keyboard = keyboard,
		.mouse = mouse,
	};
	return true;
}

void evdev_core_unsubscribe(evdev_event_callback callback, void *context)
{
	for (size_t i = 0; i < subscription_count; i++) {
		if (subscriptions[i].callback == callback && subscriptions[i].context == context) {
			subscriptions[i] = subscriptions[--subscription_count];
			break;
		}
	}
}

static void emit_event(unsigned int slot, unsigned int type, unsigned int code, int value, bool keyboard, bool mouse)
{
	for (size_t i = 0; i < subscription_count; i++) {
		if ((keyboard && subscriptions[i].keyboard) || (mouse && subscriptions[i].mouse))
			subscriptions[i].callback(subscriptions[i].context, slot, type, code, value);
	}
}

static void reset_test_core(void)
{
	subscription_count = 0;
	subscribe_result = true;
}

static void test_keyboard_capture_uses_evdev_callback_and_ignores_repeat(void)
{
	reset_test_core();
	ASSERT_TRUE(keyboard_capture_initialize());
	emit_event(0, EV_KEY, KEY_W, 2, true, false);
	struct keyboard_capture_snapshot snapshot = {0};
	keyboard_capture_sample(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_FALSE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(0, snapshot.press_sequences[KEYBOARD_KEY_W]);

	emit_event(0, EV_KEY, KEY_W, 1, true, false);
	emit_event(0, EV_KEY, KEY_W, 2, true, false);
	keyboard_capture_sample(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_TRUE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);

	emit_event(0, EV_KEY, KEY_W, 0, true, false);
	keyboard_capture_sample(KEYBOARD_LAYOUT_100, false, &snapshot);
	ASSERT_FALSE(snapshot.pressed[KEYBOARD_KEY_W]);
	ASSERT_EQ_INT(1, snapshot.press_sequences[KEYBOARD_KEY_W]);
	keyboard_capture_shutdown();
}

static void test_mouse_capture_uses_evdev_buttons_and_relative_events(void)
{
	reset_test_core();
	ASSERT_TRUE(mouse_capture_initialize());
	emit_event(0, EV_KEY, BTN_LEFT, 1, false, true);
	emit_event(0, EV_KEY, BTN_LEFT, 0, false, true);
	emit_event(0, EV_REL, REL_X, -5, false, true);
	emit_event(0, EV_REL, REL_Y, 8, false, true);

	long left = 0;
	long right = 0;
	bool left_down = true;
	bool right_down = true;
	mouse_capture_sample_button_sequences(&left, &right, &left_down, &right_down);
	ASSERT_EQ_INT(1, left);
	ASSERT_EQ_INT(0, right);
	ASSERT_FALSE(left_down);
	ASSERT_FALSE(right_down);
	int64_t x = 0;
	int64_t y = 0;
	mouse_capture_get_relative_totals(&x, &y);
	ASSERT_EQ_INT(-5, x);
	ASSERT_EQ_INT(8, y);
	ASSERT_TRUE(mouse_capture_relative_available());
	mouse_capture_shutdown();
}

static void test_capture_initialization_reports_unavailable_device_class(void)
{
	reset_test_core();
	subscribe_result = false;
	ASSERT_FALSE(keyboard_capture_initialize());
	subscribe_result = true;
	ASSERT_TRUE(mouse_capture_initialize());
	ASSERT_EQ_INT(1, subscription_count);
	mouse_capture_shutdown();
}

int main(void)
{
	RUN_TEST(test_keyboard_capture_uses_evdev_callback_and_ignores_repeat);
	RUN_TEST(test_mouse_capture_uses_evdev_buttons_and_relative_events);
	RUN_TEST(test_capture_initialization_reports_unavailable_device_class);
	TEST_MAIN_END();
}
