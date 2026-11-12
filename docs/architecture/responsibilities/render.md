# Renderização

## Pipeline GS (OBS Graphics)

Ambos os overlays usam `gs_effect_t` com técnicas definidas em arquivos `.effect`:

- **Teclado:** `keyboard.effect` — técnicas `DrawKeyboard`, `DrawKeyboardCircle`, `DrawKeyboardBorder`, `DrawKeyboardProcedural`.
- **Mouse:** `click.effect` — `DrawCursor`, `DrawClick`.
- **Mouse:** `trail.effect` — `DrawTrail`.

## Fluxo por frame

1. `video_tick`: Atualiza estados de animação (cor_level, press_time_ns).
2. `video_render`:
   - Prepara texturas de imagem (lazy init via `gs_image_file_ex_init_texture`).
   - Calcula opacidade e escala por tecla (idle vs active, fade, pulse).
   - Desenha corpos das teclas (técnica principal).
   - Desenha círculos (ripple) se animação Full.
   - Desenha bordas (pulse) se animação Full.
   - Desenha rótulos de texto (texturas GDI cacheadas).

## Cache de rótulos

Texturas de rótulo são reutilizadas quando texto, fonte, tamanho e dimensões não mudam. A chave de cache é um hash FNV-1a de: texto, face, tamanho, flags, largura e altura da tecla.

## Estilos de animação

- **Básica:** Mudança de cor + leve redução de escala.
- **Full:** Adiciona ripple (círculo), borda pulsante e escala.

## Estilos de renderização

- **Imagem:** Usa PNGs de teclas (main, wide, space, vertical).
- **Procedural:** Usa textura de 1x1 pixel branco com cantos arredondados.
