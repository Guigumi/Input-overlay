#pragma once

#include "keyboard-capture.h"

#include <stdbool.h>

bool keyboard_evdev_map_key(unsigned int ev_code, enum keyboard_overlay_key *key);
