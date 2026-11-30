#pragma once

#include <stdbool.h>
#include <stddef.h>

struct mouse_capture_linux_rect {
	int x;
	int y;
	int width;
	int height;
};

bool mouse_capture_linux_x11_normalize_position(const struct mouse_capture_linux_rect *desktop,
					       const struct mouse_capture_linux_rect *monitors, size_t monitor_count,
					       int monitor_index, int cursor_x, int cursor_y, float *x, float *y);
size_t mouse_capture_linux_x11_get_monitor_count(void);
bool mouse_capture_linux_x11_get_monitor_name(size_t index, char *name, size_t name_size);
bool mouse_capture_linux_x11_sample_position(int monitor_index, float *x, float *y);
bool mouse_capture_linux_x11_detect_game_mode(void);
void mouse_capture_linux_x11_shutdown(void);
