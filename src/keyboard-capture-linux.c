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

#include "keyboard-capture.h"

#include <string.h>

/* Stage 1 stub: evdev capture lands in stage 2, so every sample is empty. */
bool keyboard_capture_initialize(void)
{
	return true;
}

void keyboard_capture_shutdown(void)
{
}

void keyboard_capture_sample(enum keyboard_capture_layout layout, bool arrow_aliases,
			     struct keyboard_capture_snapshot *snapshot)
{
	(void)layout;
	(void)arrow_aliases;
	memset(snapshot, 0, sizeof(*snapshot));
}
