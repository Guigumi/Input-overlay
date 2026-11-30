# Plano: Versão Linux do Input-overlay

## Objetivo

Criar uma versão Linux do plugin funcionando no OBS Studio nativo (e no OBS de Flatpak), mantendo todas as
funcionalidades atuais: overlay de mouse (cursor, trilha, cliques) e overlay de teclado com os layouts existentes.

## Decisões já tomadas

- **Captura de input:** ABI evdev do kernel (`/dev/input/event*`), sem dependência de libevdev/libinput.
  Requer permissão de leitura via grupo `input` ou regra udev administrada pelo sistema.
- **Posição e game mode:** XCB/RandR/EWMH em X11; indisponíveis em Wayland puro nesta etapa.
- **Distribuição:** pacote **Flatpak** (além do build manual).

## O que reaproveitamos sem mudança

- Todo o código de overlay (`keyboard-overlay*.c`, `mouse-overlay*.c`): só usa libobs, é portátil.
- As interfaces de captura já abstraem a plataforma: `keyboard-capture.h` e `mouse-capture.h`.
- Assets (`data/`), efeitos (`.effect`), testes unitários com stubs.

## Etapas

### 1. Build Linux básico (sem captura)

- [x] Criar a base de captura Linux e preservar stubs portáveis para plataformas sem backend.
- [x] Ajustar `CMakeLists.txt` para selecionar arquivos por plataforma (`-win32`, Linux evdev, stubs portáveis).
- [x] Revisar `cmake/linux/defaults.cmake` e `compilerconfig.cmake` (vieram do plugin template).
- [ ] Carregar o plugin no OBS Linux e validar visualmente os overlays.
- [ ] Rodar a suíte completa de testes OBS-backed no Linux via CI.

### 2. Captura evdev (núcleo do trabalho)

Implementar `keyboard-capture-linux.c` e `mouse-capture-linux.c`:

- [x] Enumerar dispositivos em `/dev/input/event*` com ioctls evdev, filtrando capacidades de teclado e mouse.
- [x] Thread dedicada lendo eventos com `poll()`, análoga à thread Raw Input do Windows.
- [x] Tabela de mapeamento: **EV code → `enum keyboard_overlay_key`** (a maioria dos KEY_* do Linux mapeia 1:1
       para os códigos já usados no enum).
- [x] Estado compartilhado com press sequences monotônicas, preservando a semântica: um press completo entre
       ticks não pode ser perdido (igual ao Raw Input no Windows).
- [x] Botões do mouse: `BTN_LEFT`/`BTN_RIGHT` → sequências de clique + estado `*_down`.
- [x] Posição absoluta normalizada por monitor via XCB/RandR em X11; Wayland puro retorna indisponível (portal fora do escopo).
- [x] Movimento relativo: `EV_REL` / `REL_X`, `REL_Y` → `mouse_capture_get_relative_totals()`.
- [x] Game mode (`mouse_capture_detect_game_mode`): verificar `_NET_WM_STATE_FULLSCREEN` via XCB/EWMH em X11; sem X11, retorna indisponível.
- [x] Quando não há dispositivos legíveis, o OBS registra aviso com orientação sobre grupo `input`/permissões udev e continua carregando.

### 3. Propriedades e UI

- [ ] Ocultar/adequar opções Windows-only (ex.: parâmetros de confinamento de cursor, se houver).
- [ ] Garantir que a lista de monitores (`mouse_capture_get_monitor_name`) mostre nomes úteis no Linux
      (nome do conector via RandR, ex.: `DP-1`, `HDMI-1`).

### 4. Empacotamento Flatpak

- [ ] Criar manifest `com.obsproject.Studio.Plugin.InputOverlayGG` (ou namespace próprio), seguindo o padrão
      dos plugins no Flathub.
- [ ] **Permissão crítica:** o sandbox do Flatpak bloqueia `/dev/input` por padrão — adicionar
      `--device=input` no manifest e documentar.
- [ ] Build no CI (GitHub Actions) com o runtime do OBS; testar instalação local: `flatpak install --user`.
- [ ] Submissão ao Flathub (após v1 estável) — opcional; distribuir o `.flatpak` nas releases antes disso.

### 5. CI e qualidade

- [x] Job Linux no `.github/workflows/build.yml`: compilação + testes unitários no Ubuntu.
- [x] Adicionar testes sem hardware para mapeamento EV code → enum, agregação de estados e APIs X11 indisponíveis.
- [ ] clang-format/gersemi já configurados — garantir conformidade nos arquivos novos.

### 6. Validação manual e release

- [ ] Testar em: GNOME (Wayland), KDE Plasma (X11 e Wayland), e uma sessão X11 simples.
- [ ] Verificar: posição do cursor/multimonitor, trilha, cliques, todos os layouts do teclado, teclas
      modificadoras, numpad, game mode.
- [ ] Atualizar README (instruções Flatpak + grupo `input`) e wiki.
- [ ] Publicar release com `.flatpak` e tarball do build manual.

## Riscos conhecidos

| Risco | Mitigação |
|---|---|
| Permissão de `/dev/input` confunde usuários | Mensagem de log clara + wiki com udev rule pronta |
| Posição do cursor no Wayland puro | v1 aceita limitação (rastreamento relativo) ou usa portal; documentar |
| Flatpak sandbox bloqueia input global | `--device=input` no manifest + teste de instalação real |
| Game mode não detectável no Wayland | Fallback "sempre mostrar cursor" + nota no README |

## Ordem sugerida de entrega

**Etapa 1 → 2** são o núcleo (plugin funcional). **4** (Flatpak) pode começar em paralelo assim que o build
manual funcionar. **5 e 6** fecham a primeira release Linux.
