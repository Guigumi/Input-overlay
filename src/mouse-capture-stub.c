#include "mouse-capture.h"

bool mouse_capture_initialize(void)
{
	return false;
}

void mouse_capture_shutdown(void)
{
}

size_t mouse_capture_get_monitor_count(void)
{
	return 0;
}

bool mouse_capture_get_monitor_name(size_t index, char *name, size_t name_size)
{
	(void)index;
	if (name && name_size)
		name[0] = '\0';
	return false;
}

bool mouse_capture_sample_position(int monitor_index, float *x, float *y)
{
	(void)monitor_index;
	(void)x;
	(void)y;
	return false;
}

void mouse_capture_get_relative_totals(int64_t *x, int64_t *y)
{
	*x = 0;
	*y = 0;
}

bool mouse_capture_relative_available(void)
{
	return false;
}

bool mouse_capture_absolute_available(void)
{
	return false;
}

bool mouse_capture_detect_game_mode(void)
{
	return false;
}

void mouse_capture_get_button_sequences(long *left, long *right)
{
	*left = 0;
	*right = 0;
}

void mouse_capture_sample_button_sequences(long *left, long *right, bool *left_down, bool *right_down)
{
	*left = 0;
	*right = 0;
	*left_down = false;
	*right_down = false;
}
