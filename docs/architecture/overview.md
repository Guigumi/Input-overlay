# Visão Geral da Arquitetura

O Input-overlay é um plugin OBS Studio escrito em C, licenciado sob GPL-2.0. Ele registra duas fontes de entrada (`mouse_overlay_gg` e `keyboard_overlay_gg`) que desenham overlays de teclado e mouse diretamente na cena do OBS.

## Módulos principais

| Módulo | Responsabilidade |
|--------|------------------|
| `plugin-main.c` | Ponto de entrada do módulo OBS (`obs_module_load`/`unload`) |
| `keyboard-overlay.c` | Fonte de teclado: ciclo de vida, propriedades, renderização |
| `keyboard-overlay-layout.c` | Posicionamento das teclas por preset (WASD, 100%, CS2, etc.) |
| `keyboard-overlay-keys.c` | Estado das teclas, mapeamento de captura, animação |
| `keyboard-overlay-resources.c` | Carregamento de imagens, efeitos, rótulos de texto (GDI) |
| `keyboard-capture-win32.c` | Captura de teclado via Raw Input + fallback `GetAsyncKeyState` |
| `mouse-overlay.c` | Fonte de mouse: ciclo de vida, propriedades, renderização |
| `mouse-overlay-cursor.c` | Desenho do cursor, modo desktop/game, sensibilidade |
| `mouse-overlay-trail.c` | Trilha do mouse (pontos, fade, encolhimento) |
| `mouse-overlay-click.c` | Efeito de clique (esquerdo/direito, animação) |
| `mouse-overlay-resources.c` | Imagens e efeitos do mouse (cursor, trail, click) |
| `mouse-capture-win32.c` | Captura de mouse via Raw Input (movimento relativo, botões) |
| `raw-input-window.c` | Helper compartilhado: janela de mensagem Raw Input |
| `plugin-support.c.in` | Utilitários de logging e constantes do plugin |

## Fluxo de dados

1. **Captura:** Threads dedicadas (teclado e mouse) leem eventos Raw Input e armazenam estado compartilhado (pressionado, sequências de pressão).
2. **Tick:** Em cada `video_tick`, o overlay amostra o estado de captura e atualiza animações (fade, pulse, scale).
3. **Render:** Em `video_render`, os estados são desenhados com GS shaders e texturas (imagens de teclas, rótulos GDI).
