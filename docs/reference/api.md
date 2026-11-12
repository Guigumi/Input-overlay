# Referência: API Interna

## Structs principais

### `struct keyboard_overlay_key_data`

Estado de uma tecla do overlay.

| Campo | Tipo | Descrição |
|-------|------|-----------|
| `capture_key` | `enum keyboard_overlay_key` | Tecla física capturada |
| `character_setting` | `const char *` | Chave de settings do OBS para rótulo |
| `label_texture` | `gs_texture_t *` | Textura do rótulo renderizado |
| `label_cache_key` | `uint64_t` | Hash FNV-1a para cache de textura |
| `label_cache_valid` | `bool` | Se a textura em cache é válida |
| `x`, `y` | `float` | Posição central da tecla |
| `width`, `height` | `float` | Dimensões da tecla |
| `normalized_x`, `normalized_y` | `float` | Posição normalizada (0-1) |
| `visible` | `bool` | Se a tecla é exibida neste preset |
| `pressed` | `bool` | Se a tecla está pressionada |
| `press_sequence` | `long` | Sequência monotônica de pressão |
| `color_level` | `float` | Intensidade da cor (0-1) |
| `press_time_ns` | `uint64_t` | Timestamp do último pressionamento |

### `struct keyboard_overlay_gg_data`

Estado completo da fonte de teclado.

| Campo | Tipo | Descrição |
|-------|------|-----------|
| `main_image`, `wide_image`, `space_image`, `vertical_image` | `gs_image_file_ex_t` | Texturas de teclas PNG |
| `procedural_texture` | `gs_texture_t *` | Textura procedural 1x1 |
| `effect` | `gs_effect_t *` | Efeito GS do teclado |
| `effect_*_technique` | `gs_technique_t *` | Técnicas do efeito |
| `effect_*_param` | `gs_eparam_t *` | Parâmetros do efeito |
| `enabled`, `arrow_aliases` | `bool` | Habilitado, aliases de seta |
| `layout_preset` | `enum keyboard_capture_layout` | Layout ativo |
| `key_size`, `spacing` | `float` | Tamanho e espaçamento |
| `keys[KEYBOARD_KEY_COUNT]` | `keyboard_overlay_key_data[]` | Estado de cada tecla |

## Funções públicas (headers)

| Função | Header | Descrição |
|--------|--------|-----------|
| `keyboard_keys_initialize` | `keyboard-overlay-keys.h` | Inicializa estado das teclas |
| `keyboard_keys_update` | `keyboard-overlay-keys.h` | Atualiza a partir de settings |
| `keyboard_keys_tick` | `keyboard-overlay-keys.h` | Atualiza animações por frame |
| `keyboard_layout_update` | `keyboard-overlay-layout.h` | Recalcula posições das teclas |
| `keyboard_layout_get_dimensions` | `keyboard-overlay-layout.h` | Retorna largura/altura total |
| `keyboard_resources_update_labels` | `keyboard-overlay-resources.h` | Recria texturas de rótulo se necessário |
| `keyboard_resources_render` | `keyboard-overlay-resources.h` | Renderiza todas as teclas |
| `keyboard_capture_sample` | `keyboard-capture.h` | Amostra estado de captura |
| `mouse_capture_sample_position` | `mouse-capture.h` | Posição do cursor normalizada |
| `mouse_capture_get_relative_totals` | `mouse-capture.h` | Movimento relativo do mouse |
