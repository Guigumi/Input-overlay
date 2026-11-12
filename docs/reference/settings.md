# Referência: Propriedades do OBS

## Teclado (`keyboard_overlay_gg`)

| Propriedade | Tipo | Padrão | Descrição |
|-------------|------|--------|-----------|
| `keyboard_enabled` | bool | true | Habilitar teclado |
| `keyboard_layout_preset` | int | 0 (WASD) | Layout ativo |
| `keyboard_key_size` | float | 64.0 | Tamanho da tecla |
| `keyboard_spacing` | float | 8.0 | Espaçamento entre teclas |
| `keyboard_rotation` | float | 0.0 | Rotação em graus |
| `keyboard_idle_opacity` | float | 35.0 | Opacidade em repouso (%) |
| `keyboard_active_opacity` | float | 100.0 | Opacidade pressionada (%) |
| `keyboard_animation_style` | int | 0 (Basic) | Estilo de animação |
| `keyboard_render_style` | int | 0 (Image) | Estilo de renderização |
| `keyboard_tint_color` | int | 0xFFFFFF | Cor base |
| `keyboard_font` | obj | Arial 36 bold | Fonte dos rótulos |
| `keyboard_font_color` | int | 0xFFFFFF | Cor do texto |

## Mouse (`mouse_overlay_gg`)

| Propriedade | Tipo | Padrão | Descrição |
|-------------|------|--------|-----------|
| `cursor_enabled` | bool | true | Habilitar cursor |
| `cursor_mode` | int | 0 (Automatic) | Desktop / Game / Automático |
| `cursor_size` | float | 25.0 | Tamanho do cursor |
| `cursor_opacity` | int | 100 | Opacidade (%) |
| `cursor_tint_color` | int | 0xFFFFFF | Cor do cursor |
| `monitor_index` | int | -1 (All) | Monitor selecionado |
| `game_sensitivity` | float | 1.0 | Sensibilidade no modo jogo |
| `trail_enabled` | bool | true | Habilitar trilha |
| `trail_points` | int | 25 | Número de pontos |
| `trail_duration` | float | 0.25 | Duração (s) |
| `click_enabled` | bool | true | Habilitar cliques |
| `click_left` | bool | true | Clique esquerdo |
| `click_right` | bool | true | Clique direito |
