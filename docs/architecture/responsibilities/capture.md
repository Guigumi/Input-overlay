# Captura de Input

## Teclado

- **Raw Input:** Thread dedicada com janela de mensagem (`HWND_MESSAGE`), registrando `RIDEV_INPUTSINK | RIDEV_DEVNOTIFY` para dispositivos de teclado (usage page 0x01, usage 0x06).
- **Fallback:** Se o Raw Input não estiver disponível, usa `GetAsyncKeyState` a cada tick (5 ms de polling).
- **Estado compartilhado:** Todas as instâncias da fonte de teclado leem o mesmo estado. Sequências de pressão são monotônicas, preservando pressionamentos completos entre ticks.
- **Aliases de seta:** W/A/S/D também respondem às setas direcionais.
- **Enter:** Tecla normal e Enter do teclado numérico compartilham o mesmo input (decisão de compatibilidade).

## Mouse

- **Raw Input:** Thread dedicada com janela de mensagem para mouse (usage page 0x01, usage 0x02). Captura movimento relativo (`REL_X`, `REL_Y`).
- **Posição absoluta:** `GetCursorPos` normalizada por monitor ou desktop virtual.
- **Game mode:** Detecção de janela fullscreen + cursor confinado/oculto.
- **Cliques:** Sequências monotônicas para botões esquerdo e direito.

## Compartilhamento

Tanto teclado quanto mouse usam o helper `raw-input-window.c` para criar a janela de mensagem Raw Input, evitar duplicação de código e gerenciar o ciclo de vida da janela e thread.
