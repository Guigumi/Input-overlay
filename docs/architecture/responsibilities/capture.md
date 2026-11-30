# Captura de Input

## Teclado

- **Windows:** Raw Input numa thread dedicada com janela de mensagem (`HWND_MESSAGE`), registrando `RIDEV_INPUTSINK | RIDEV_DEVNOTIFY`; usa `GetAsyncKeyState` como fallback.
- **Linux:** `evdev-core-linux.c` enumera dispositivos legíveis em `/dev/input/event*` e os lê com `poll()` numa thread dedicada. Os códigos `KEY_*` são mapeados para `keyboard_overlay_key`; teclas de repetição não geram novas bordas de pressão.
- **Estado compartilhado:** Todas as instâncias da fonte de teclado leem o mesmo estado. Sequências de pressão são monotônicas, preservando pressionamentos completos entre ticks.
- **Aliases de seta:** W/A/S/D também respondem às setas direcionais.
- **Enter:** No Windows, Enter normal e Enter numérico compartilham a entrada por compatibilidade; no Linux, os códigos evdev distintos alimentam os respectivos índices do enum.

## Mouse

- **Windows:** Raw Input captura movimento relativo; `GetCursorPos` fornece posição normalizada por monitor ou desktop virtual.
- **Linux:** O core evdev soma movimento relativo (`REL_X`, `REL_Y`) e agrega estado/cliques de `BTN_LEFT`/`BTN_RIGHT` entre dispositivos.
- **Posição e monitores no Linux:** XCB/RandR fornece nomes e posição normalizada no X11. Em Wayland puro, posição global não está disponível nesta etapa.
- **Game mode:** Windows usa fullscreen + cursor confinado/oculto; Linux consulta `_NET_WM_STATE_FULLSCREEN` via EWMH no X11 e retorna indisponível sem X11.
- **Cliques:** Sequências monotônicas para botões esquerdo e direito.

## Compartilhamento

No Windows, teclado e mouse compartilham `raw-input-window.c`. No Linux, ambos assinam `evdev-core-linux.c`; o primeiro assinante inicia a thread e o último a encerra. Cada captura mantém estado próprio sincronizado para leitura pelas instâncias do OBS.

Se `/dev/input/event*` não estiver legível, a captura correspondente retorna indisponível e o plugin continua carregando. Configure acesso pelo grupo `input` ou por uma regra udev local; não altere permissões dos dispositivos para leitura global.
