#define _POSIX_C_SOURCE 200809L

#include "test_harness.h"

#include "mouse-capture-linux-x11.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

static void test_normalizes_position_in_monitor_with_negative_origin(void)
{
	const struct mouse_capture_linux_rect desktop = {-1920, 0, 3840, 1080};
	const struct mouse_capture_linux_rect monitors[] = {
		{-1920, 0, 1920, 1080},
		{0, 0, 1920, 1080},
	};
	float x = 0.0f;
	float y = 0.0f;
	ASSERT_TRUE(mouse_capture_linux_x11_normalize_position(&desktop, monitors, 2, 0, -960, 540, &x, &y));
	ASSERT_FLOAT_NEAR(0.5f, x, 0.001f);
	ASSERT_FLOAT_NEAR(0.5f, y, 0.001f);
}

static void test_returns_unavailable_outside_selected_monitor(void)
{
	const struct mouse_capture_linux_rect desktop = {0, 0, 1920, 1080};
	const struct mouse_capture_linux_rect monitor = {0, 0, 1280, 1024};
	float x = 0.0f;
	float y = 0.0f;
	ASSERT_FALSE(mouse_capture_linux_x11_normalize_position(&desktop, &monitor, 1, 0, 1500, 540, &x, &y));
	ASSERT_FLOAT_NEAR(0.5f, x, 0.001f);
	ASSERT_FLOAT_NEAR(0.5f, y, 0.001f);
}

static void test_invalid_monitor_uses_virtual_desktop(void)
{
	const struct mouse_capture_linux_rect desktop = {-100, -50, 200, 100};
	const struct mouse_capture_linux_rect monitor = {-100, -50, 100, 100};
	float x = 0.0f;
	float y = 0.0f;
	ASSERT_TRUE(mouse_capture_linux_x11_normalize_position(&desktop, &monitor, 1, 9, 0, 0, &x, &y));
	ASSERT_FLOAT_NEAR(0.5f, x, 0.001f);
	ASSERT_FLOAT_NEAR(0.5f, y, 0.001f);
}

static void test_invalid_display_reports_x11_capabilities_unavailable(void)
{
	ASSERT_EQ_INT(0, setenv("DISPLAY", "/no/such/display", 1));
	ASSERT_EQ_INT(0, mouse_capture_linux_x11_get_monitor_count());
	char name[64] = "unchanged";
	ASSERT_FALSE(mouse_capture_linux_x11_get_monitor_name(0, name, sizeof(name)));
	float x = 0.0f;
	float y = 0.0f;
	ASSERT_FALSE(mouse_capture_linux_x11_sample_position(-1, &x, &y));
	ASSERT_FALSE(mouse_capture_linux_x11_detect_game_mode());
	mouse_capture_linux_x11_shutdown();
}

int main(void)
{
	RUN_TEST(test_normalizes_position_in_monitor_with_negative_origin);
	RUN_TEST(test_returns_unavailable_outside_selected_monitor);
	RUN_TEST(test_invalid_monitor_uses_virtual_desktop);
	RUN_TEST(test_invalid_display_reports_x11_capabilities_unavailable);
	TEST_MAIN_END();
}
