#include "keyboard-evdev-map.h"

#include <linux/input-event-codes.h>

bool keyboard_evdev_map_key(unsigned int ev_code, enum keyboard_overlay_key *key)
{
	if (!key)
		return false;

	switch (ev_code) {
	case KEY_W: *key = KEYBOARD_KEY_W; break;
	case KEY_A: *key = KEYBOARD_KEY_A; break;
	case KEY_S: *key = KEYBOARD_KEY_S; break;
	case KEY_D: *key = KEYBOARD_KEY_D; break;
	case KEY_SPACE: *key = KEYBOARD_KEY_SPACE; break;
	case KEY_LEFTSHIFT: *key = KEYBOARD_KEY_SHIFT; break;
	case KEY_RIGHTSHIFT: *key = KEYBOARD_KEY_RIGHT_SHIFT; break;
	case KEY_LEFTCTRL: *key = KEYBOARD_KEY_CTRL; break;
	case KEY_RIGHTCTRL: *key = KEYBOARD_KEY_RIGHT_CTRL; break;
	case KEY_Q: *key = KEYBOARD_KEY_Q; break;
	case KEY_E: *key = KEYBOARD_KEY_E; break;
	case KEY_R: *key = KEYBOARD_KEY_R; break;
	case KEY_F: *key = KEYBOARD_KEY_F; break;
	case KEY_TAB: *key = KEYBOARD_KEY_TAB; break;
	case KEY_CAPSLOCK: *key = KEYBOARD_KEY_CAPS; break;
	case KEY_1: *key = KEYBOARD_KEY_1; break;
	case KEY_2: *key = KEYBOARD_KEY_2; break;
	case KEY_3: *key = KEYBOARD_KEY_3; break;
	case KEY_4: *key = KEYBOARD_KEY_4; break;
	case KEY_5: *key = KEYBOARD_KEY_5; break;
	case KEY_6: *key = KEYBOARD_KEY_6; break;
	case KEY_7: *key = KEYBOARD_KEY_7; break;
	case KEY_8: *key = KEYBOARD_KEY_8; break;
	case KEY_9: *key = KEYBOARD_KEY_9; break;
	case KEY_0: *key = KEYBOARD_KEY_0; break;
	case KEY_ESC: *key = KEYBOARD_KEY_ESCAPE; break;
	case KEY_F1: *key = KEYBOARD_KEY_F1; break;
	case KEY_F2: *key = KEYBOARD_KEY_F2; break;
	case KEY_F3: *key = KEYBOARD_KEY_F3; break;
	case KEY_F4: *key = KEYBOARD_KEY_F4; break;
	case KEY_F5: *key = KEYBOARD_KEY_F5; break;
	case KEY_F6: *key = KEYBOARD_KEY_F6; break;
	case KEY_F7: *key = KEYBOARD_KEY_F7; break;
	case KEY_F8: *key = KEYBOARD_KEY_F8; break;
	case KEY_F9: *key = KEYBOARD_KEY_F9; break;
	case KEY_F10: *key = KEYBOARD_KEY_F10; break;
	case KEY_F11: *key = KEYBOARD_KEY_F11; break;
	case KEY_F12: *key = KEYBOARD_KEY_F12; break;
	case KEY_SYSRQ: *key = KEYBOARD_KEY_PRINT_SCREEN; break;
	case KEY_SCROLLLOCK: *key = KEYBOARD_KEY_SCROLL_LOCK; break;
	case KEY_PAUSE: *key = KEYBOARD_KEY_PAUSE; break;
	case KEY_GRAVE: *key = KEYBOARD_KEY_GRAVE; break;
	case KEY_MINUS: *key = KEYBOARD_KEY_MINUS; break;
	case KEY_EQUAL: *key = KEYBOARD_KEY_EQUAL; break;
	case KEY_BACKSPACE: *key = KEYBOARD_KEY_BACKSPACE; break;
	case KEY_T: *key = KEYBOARD_KEY_T; break;
	case KEY_Y: *key = KEYBOARD_KEY_Y; break;
	case KEY_U: *key = KEYBOARD_KEY_U; break;
	case KEY_I: *key = KEYBOARD_KEY_I; break;
	case KEY_O: *key = KEYBOARD_KEY_O; break;
	case KEY_P: *key = KEYBOARD_KEY_P; break;
	case KEY_LEFTBRACE: *key = KEYBOARD_KEY_LEFT_BRACKET; break;
	case KEY_RIGHTBRACE: *key = KEYBOARD_KEY_RIGHT_BRACKET; break;
	case KEY_BACKSLASH: *key = KEYBOARD_KEY_BACKSLASH; break;
	case KEY_G: *key = KEYBOARD_KEY_G; break;
	case KEY_H: *key = KEYBOARD_KEY_H; break;
	case KEY_J: *key = KEYBOARD_KEY_J; break;
	case KEY_K: *key = KEYBOARD_KEY_K; break;
	case KEY_L: *key = KEYBOARD_KEY_L; break;
	case KEY_SEMICOLON: *key = KEYBOARD_KEY_SEMICOLON; break;
	case KEY_APOSTROPHE: *key = KEYBOARD_KEY_APOSTROPHE; break;
	case KEY_ENTER: *key = KEYBOARD_KEY_ENTER; break;
	case KEY_Z: *key = KEYBOARD_KEY_Z; break;
	case KEY_X: *key = KEYBOARD_KEY_X; break;
	case KEY_C: *key = KEYBOARD_KEY_C; break;
	case KEY_V: *key = KEYBOARD_KEY_V; break;
	case KEY_B: *key = KEYBOARD_KEY_B; break;
	case KEY_N: *key = KEYBOARD_KEY_N; break;
	case KEY_M: *key = KEYBOARD_KEY_M; break;
	case KEY_COMMA: *key = KEYBOARD_KEY_COMMA; break;
	case KEY_DOT: *key = KEYBOARD_KEY_PERIOD; break;
	case KEY_SLASH: *key = KEYBOARD_KEY_SLASH; break;
	case KEY_LEFTALT: *key = KEYBOARD_KEY_LEFT_ALT; break;
	case KEY_LEFTMETA: *key = KEYBOARD_KEY_LEFT_WINDOWS; break;
	case KEY_RIGHTALT: *key = KEYBOARD_KEY_RIGHT_ALT; break;
	case KEY_RIGHTMETA: *key = KEYBOARD_KEY_RIGHT_WINDOWS; break;
	case KEY_COMPOSE: *key = KEYBOARD_KEY_MENU; break;
	case KEY_INSERT: *key = KEYBOARD_KEY_INSERT; break;
	case KEY_HOME: *key = KEYBOARD_KEY_HOME; break;
	case KEY_PAGEUP: *key = KEYBOARD_KEY_PAGE_UP; break;
	case KEY_DELETE: *key = KEYBOARD_KEY_DELETE; break;
	case KEY_END: *key = KEYBOARD_KEY_END; break;
	case KEY_PAGEDOWN: *key = KEYBOARD_KEY_PAGE_DOWN; break;
	case KEY_UP: *key = KEYBOARD_KEY_UP; break;
	case KEY_LEFT: *key = KEYBOARD_KEY_LEFT; break;
	case KEY_DOWN: *key = KEYBOARD_KEY_DOWN; break;
	case KEY_RIGHT: *key = KEYBOARD_KEY_RIGHT; break;
	case KEY_NUMLOCK: *key = KEYBOARD_KEY_NUM_LOCK; break;
	case KEY_KPSLASH: *key = KEYBOARD_KEY_NUMPAD_DIVIDE; break;
	case KEY_KPASTERISK: *key = KEYBOARD_KEY_NUMPAD_MULTIPLY; break;
	case KEY_KPMINUS: *key = KEYBOARD_KEY_NUMPAD_SUBTRACT; break;
	case KEY_KP7: *key = KEYBOARD_KEY_NUMPAD_7; break;
	case KEY_KP8: *key = KEYBOARD_KEY_NUMPAD_8; break;
	case KEY_KP9: *key = KEYBOARD_KEY_NUMPAD_9; break;
	case KEY_KPPLUS: *key = KEYBOARD_KEY_NUMPAD_ADD; break;
	case KEY_KP4: *key = KEYBOARD_KEY_NUMPAD_4; break;
	case KEY_KP5: *key = KEYBOARD_KEY_NUMPAD_5; break;
	case KEY_KP6: *key = KEYBOARD_KEY_NUMPAD_6; break;
	case KEY_KP1: *key = KEYBOARD_KEY_NUMPAD_1; break;
	case KEY_KP2: *key = KEYBOARD_KEY_NUMPAD_2; break;
	case KEY_KP3: *key = KEYBOARD_KEY_NUMPAD_3; break;
	case KEY_KP0: *key = KEYBOARD_KEY_NUMPAD_0; break;
	case KEY_KPDOT: *key = KEYBOARD_KEY_NUMPAD_DECIMAL; break;
	case KEY_KPENTER: *key = KEYBOARD_KEY_NUMPAD_ENTER; break;
	default: return false;
	}
	return true;
}
