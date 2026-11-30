#include "keyboard-capture.h"

#include <string.h>

bool keyboard_capture_initialize(void)
{
	return false;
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
