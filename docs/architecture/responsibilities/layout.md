# Sistema de Layouts

## Presets disponíveis

| Preset | Teclas | Uso |
|--------|--------|-----|
| WASD | W, A, S, D | Movimento básico de jogos |
| 100% | Teclado completo | Teclado padrão |
| Extras | Edição + Numpad | Teclas especiais e numpad |
| OSU! mania | D, F, J, K | Rhythm game 4k |
| OSU!standard | Z, X | Rhythm game 2k |
| CS2 | 1-5, QWER, WASD, etc. | FPS tático |
| Valorant | 1-4, QWER, WASD, etc. | FPS tático |

## Estrutura de dados

Cada tecla armazena:

- `capture_key`: Tecla física capturada (pode ser customizada)
- `character_setting`: Chave de settings do OBS para o rótulo
- `visible`: Se a tecla aparece neste preset
- `x`, `y`, `width`, `height`: Posição e tamanho na tela
- `pressed`, `color_level`, `press_time_ns`: Estado de animação

## Posicionamento

Layouts fixos são definidos em `keyboard_layout_update()` com coordenadas relativas ao `key_size` e `spacing`. Rotação é aplicada via matriz 4x4 no momento do render.
