#include "test_harness.h"

#include "mouse-overlay-cursor.h"
#include "test_stubs.h"

#include <string.h>

/* On Wayland the absolute pointer is unavailable, so desktop mode tracks
 * relative motion instead; it must stop at the edge rather than wrap. */
static void test_desktop_relative_stops_at_border(void)
{
	test_mouse_set_relative_available(true);
	test_mouse_set_absolute_available(false);
	test_mouse_set_relative_totals(0, 0);
	struct mouse_cursor_state cursor;
	memset(&cursor, 0, sizeof(cursor));
	cursor.configured_mode = MOUSE_CURSOR_MODE_DESKTOP;
	cursor.size = 25.0f;
	cursor.game_sensitivity = 1.0f;
	mouse_cursor_tick(&cursor);

	test_mouse_set_relative_totals(100000, 100000);
	mouse_cursor_tick(&cursor);
	ASSERT_FLOAT_NEAR(MOUSE_OVERLAY_WIDTH - 12.5f, cursor.x, 0.001f);
	ASSERT_FLOAT_NEAR(MOUSE_OVERLAY_HEIGHT - 12.5f, cursor.y, 0.001f);
	ASSERT_FALSE(cursor.wrapped);

	/* Further motion keeps the cursor on the border instead of wrapping. */
	test_mouse_set_relative_totals(200000, 200000);
	mouse_cursor_tick(&cursor);
	ASSERT_FLOAT_NEAR(MOUSE_OVERLAY_WIDTH - 12.5f, cursor.x, 0.001f);
	ASSERT_FLOAT_NEAR(MOUSE_OVERLAY_HEIGHT - 12.5f, cursor.y, 0.001f);
}

static void test_game_relative_wraps_at_border(void)
{
	test_mouse_set_relative_available(true);
	test_mouse_set_absolute_available(false);
	test_mouse_set_relative_totals(0, 0);
	struct mouse_cursor_state cursor;
	memset(&cursor, 0, sizeof(cursor));
	cursor.configured_mode = MOUSE_CURSOR_MODE_GAME;
	cursor.size = 25.0f;
	cursor.game_sensitivity = 1.0f;
	mouse_cursor_tick(&cursor);

	/* Starts centered, so one overlay-width of motion lands 10 px past center. */
	test_mouse_set_relative_totals((int64_t)MOUSE_OVERLAY_WIDTH + 10, 0);
	mouse_cursor_tick(&cursor);
	ASSERT_TRUE(cursor.wrapped);
	ASSERT_FLOAT_NEAR(10.0f + MOUSE_OVERLAY_WIDTH / 2.0f, cursor.x, 0.001f);
}

int main(void)
{
	printf("--- Testes do Cursor do Mouse ---\n");
	RUN_TEST(test_desktop_relative_stops_at_border);
	RUN_TEST(test_game_relative_wraps_at_border);
	TEST_MAIN_END();
}
