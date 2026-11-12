# Referência: Mapeamento de Teclas

## Enum `keyboard_overlay_key`

Ordem dos índices (mesma usada em `key_character_settings`):

| Índice | Tecla | Índice | Tecla |
|--------|-------|--------|-------|
| 0 | W | 50 | V |
| 1 | A | 51 | B |
| 2 | S | 52 | N |
| 3 | D | 53 | M |
| 4 | Space | 54 | Comma |
| 5 | Shift | 55 | Period |
| 6 | Ctrl | 56 | Slash |
| 7 | Q | 57 | Right Shift |
| 8 | E | 58 | Left Alt |
| 9 | R | 59 | Left Windows |
| 10 | F | 60 | Right Alt |
| 11 | Tab | 61 | Right Windows |
| 12 | Caps | 62 | Menu |
| 13 | 1 | 63 | Right Ctrl |
| 14 | 2 | 64 | Insert |
| 15 | 3 | 65 | Home |
| 16 | 4 | 66 | Page Up |
| 17 | 5 | 67 | Delete |
| 18 | Escape | 68 | End |
| 19 | F1 | 69 | Page Down |
| 20 | F2 | 70 | Up |
| 21 | F3 | 71 | Left |
| 22 | F4 | 72 | Down |
| 23 | F5 | 73 | Right |
| 24 | F6 | 74 | Num Lock |
| 25 | F7 | 75 | Numpad Divide |
| 26 | F8 | 76 | Numpad Multiply |
| 27 | F9 | 77 | Numpad Subtract |
| 28 | F10 | 78 | Numpad 7 |
| 29 | F11 | 79 | Numpad 8 |
| 30 | F12 | 80 | Numpad 9 |
| 31 | Print Screen | 81 | Numpad Add |
| 32 | Scroll Lock | 82 | Numpad 4 |
| 33 | Pause | 83 | Numpad 5 |
| 34 | Grave (`) | 84 | Numpad 6 |
| 35 | 6 | 85 | Numpad 1 |
| 36 | 7 | 86 | Numpad 2 |
| 37 | 8 | 87 | Numpad 3 |
| 38 | 9 | 88 | Numpad 0 |
| 39 | 0 | 89 | Numpad Decimal |
| 40 | Minus | 90 | Numpad Enter |
| 41 | Equal | 91 | COUNT |
| 42 | Backspace | | |
| 43 | T | | |
| 44 | Y | | |
| 45 | U | | |
| 46 | I | | |
| 47 | O | | |
| 48 | P | | |
| 49 | Left Bracket | | |

## Virtual Keys do Windows (fallback)

`GetAsyncKeyState` usa os seguintes VK para cada tecla:

- Letras/números: caractere ASCII direto
- Modificadores: VK_LSHIFT, VK_LCONTROL, VK_LMENU, VK_LWIN, etc.
- Numpad: VK_NUMPAD0 a VK_NUMPAD9, VK_DIVIDE, VK_MULTIPLY, etc.
- Navegação: VK_UP, VK_LEFT, VK_DOWN, VK_RIGHT, VK_HOME, etc.
