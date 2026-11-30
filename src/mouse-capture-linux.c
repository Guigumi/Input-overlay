/*
  Mouse
 Copyright (C) 2026 GUI

 This program is free software; you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation; either version 2 of the License, or
 (at your option) any later version.

 This program is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License along
 with this program. If not, see <https://www.gnu.org/licenses/>
 */

#include "mouse-capture.h"

#include <stdio.h>

/* Stage 1 stub: evdev capture lands in stage 2. The plugin stays loadable and
 * reports one generic monitor with no cursor, motion, clicks or game mode. */
bool mouse_capture_initialize(void)
{
	return true;
}

void mouse_capture_shutdown(void)
{
}

size_t mouse_capture_get_monitor_count(void)
{
	return 1;
}

bool mouse_capture_get_monitor_name(size_t index, char *name, size_t name_size)
{
	if (index != 0 || !name || name_size == 0)
		return false;
	snprintf(name, name_size, "Display");
	return true;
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
