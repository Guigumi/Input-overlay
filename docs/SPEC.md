# Input Overlay GG — Especificação

Esta spec consolida os dois planos de desenvolvimento do plugin ([PLAN.md](../PLAN.md) e
[PLAN-LINUX.md](../PLAN-LINUX.md)) em requisitos verificáveis. Cada requisito tem um identificador
(`R<n>`) para rastreio. Requisitos marcados como **bloqueantes** impedem a release correspondente.

---

## 1. Visão geral do produto

Plugin do OBS Studio que adiciona duas fontes:

- **Mouse**: cursor (sempre visível ou apenas em jogos), trilha atrás do cursor e destaque de cliques.
  Configuráveis por monitor, tamanho, opacidade e cor de cada elemento.
- **Teclado**: teclado na tela que acende ao digitar, com layouts `W A S D`, `Teclado 100%`, `Extras`,
  `OSU! mania`, `OSU!standard`, `CS2` e `Valorant`.

Nem Mouse nem Teclado são filtros — são fontes, adicionadas como browser ou imagem.

## 2. Arquitetura de referência

- Código de overlay (`keyboard-overlay*.c`, `mouse-overlay*.c`) usa somente libobs — portável.
- Captura é abstraída por `keyboard-capture.h` e `mouse-capture.h`; implementações por plataforma
  (`*-capture-win32.c` hoje, `*-capture-linux.c` na versão Linux).
- Assets em `data/`, efeitos `.effect`, testes unitários com stubs (`tests/`).
- Build Windows: `build-release.ps1` → instalador Inno Setup (`installer.iss`).
- Build Linux: CMake contra `libobs` do sistema; empacotamento Flatpak.

## 3. Plano A — Lançamento Windows (v1.1.0)

### 3.1 Requisitos funcionais

| ID | Requisito | Bloqueante |
|----|-----------|------------|
| R1 | Cada layout (`W A S D`, `Teclado 100%`, `Extras`, `OSU! mania`, `OSU!standard`, `CS2`, `Valorant`) exibe todas as teclas previstas, sem teclas ausentes, duplicadas, sobrepostas ou fora dos limites da fonte. | Sim |
| R2 | Cada layout exibe apenas suas próprias teclas e opções de configuração (isolamento de propriedades dinâmicas). | Sim |
| R3 | Troca de layout não deixa teclas presas nem reinicia animações incorretamente. | Sim |
| R4 | Pressionamentos rápidos, teclas mantidas e combinações simultâneas são refletidos corretamente (press sequences monotônicas — nenhum press completo entre ticks pode ser perdido). | Sim |
| R5 | Modificadores, numpad e `Print`/`Scroll`/`Pause` funcionam; Enter normal e Enter do numpad compartilham o mesmo input (decisão de compatibilidade registrada). | Sim |
| R6 | Aliases de setas no layout `W A S D` validados. | Sim |
| R7 | Mouse: cursor, trilha e destaque de clique respeitam monitor, tamanho, opacidade e cor configurados. | Sim |
| R8 | Habilitar, desabilitar, duplicar, reconfigurar e remover fontes não corrompe estado nem vaza recursos. | Sim |
| R9 | Assets, locales, fontes ausentes, textos vazios/longos e Unicode não causam falha de carregamento nem texto quebrado; locales de `locale` e `data/locale` sincronizados. | Sim |

### 3.2 Requisitos não funcionais

| ID | Requisito | Bloqueante |
|----|-----------|------------|
| R10 | Sem crashes no carregamento, na troca de cena ou no encerramento do OBS. | Sim |
| R11 | Uso de CPU e memória adequado com uma ou mais fontes; custo proporcional ao número de teclas visíveis. | Sim |
| R12 | Caminho normal de renderização sem alocações recorrentes; texturas de rótulo recriadas somente quando fonte, texto ou tamanho mudam. | Sim |
| R13 | Captura não interfere no Raw Input do mouse nem em outros plugins. | Sim |
| R14 | Logs sem erros de textura, shader, fonte, thread, handle ou recurso não liberado. | Sim |

### 3.3 Empacotamento e release

| ID | Requisito | Bloqueante |
|----|-----------|------------|
| R15 | Instalador `Input_overlay_gg_v1.1.0_Setup.exe` gerado por `build-release.ps1` a partir de build `RelWithDebInfo` validado. | Sim |
| R16 | DLL em `bin\64bit`, assets e locales nas estruturas usadas pelo OBS; desinstalador remove somente os arquivos do plugin. | Sim |
| R17 | Instalação testada em pasta limpa: fontes Mouse e Teclado carregam no OBS. | Sim |
| R18 | README, versão do plugin, hash do instalador e notas da versão atualizados antes de publicar. | Sim |

### 3.4 Validação técnica (rotina de release)

1. `ctest` (ou os quatro testes de teclado/mouse diretamente, quando ctest indisponível) passando.
2. `git diff --check` limpo antes da instalação.
3. Hash da DLL compilada igual ao da DLL em `bin\64bit` do OBS.
4. OBS fechado antes de substituir a DLL.
5. Bateria manual: OBS em foco e fora de foco, tela cheia e janela sem borda; duas ou mais fontes com
   layouts diferentes; várias inicializações e encerramentos.

### 3.5 Decisões registradas (pós-lançamento — não bloqueiam 1.1.0)

- Manter `Básica` como animação padrão; `Ondulação`, `Pulso` e `Completa` como opções de maior custo.
- Sem sombra/contorno nos rótulos nesta etapa; opções novas aplicadas na atualização da fonte, não em
  `video_tick`/`video_render`.
- Personalização adicional (cor por tecla, fade/pulso/escala detalhados, presets, JSON de layouts,
  configurações persistentes) avaliada só após validação e medições.

## 4. Plano B — Port para Linux

### 4.1 Etapa 1 — Build sem captura

| ID | Requisito |
|----|-----------|
| R19 | Stubs `keyboard-capture-linux.c` e `mouse-capture-linux.c` implementam as interfaces de captura com respostas vazias. |
| R20 | `CMakeLists.txt` seleciona arquivos por plataforma (`-win32` vs `-linux`); presets Linux do plugin template revisados. |
| R21 | Plugin compila contra `libobs` do sistema, carrega no OBS Linux e abre os overlays (mesmo sem input). |
| R22 | Suíte de testes existente passa no Linux. |

### 4.2 Etapa 2 — Captura evdev

| ID | Requisito |
|----|-----------|
| R23 | Enumeração de `/dev/input/event*` via libevdev, filtrando teclados e mouses (`EV_KEY`, `BTN_*`). |
| R24 | Thread dedicada com `poll()`/`epoll()` lendo eventos, análoga à thread Raw Input do Windows. |
| R25 | Tabela de mapeamento EV code → `enum keyboard_overlay_key`, coberta por testes unitários com stubs. |
| R26 | Estado compartilhado com press sequences monotônicas (mesma semântica do Windows — R4 aplica-se ao Linux). |
| R27 | Botões do mouse (`BTN_LEFT`/`BTN_RIGHT`) geram sequências de clique + estado `*_down`. |
| R28 | Posição do cursor: v1 rastreia posição acumulando `EV_REL` (limitação de drift documentada); posição real do compositor (XCB/RandR no X11, portal no Wayland) quando disponível. |
| R29 | Movimento relativo via `REL_X`/`REL_Y` exposto por `mouse_capture_get_relative_totals()`. |
| R30 | Game mode: detecção de fullscreen via XCB/EWMH no X11; no Wayland retorna "indisponível" (fallback: sempre mostrar cursor). |
| R31 | Ausência de acesso a `/dev/input` produz mensagem de log clara instruindo grupo `input`/udev rule. |

### 4.3 Etapa 3 — Propriedades e UI

| ID | Requisito |
|----|-----------|
| R32 | Opções Windows-only ocultas ou adequadas no Linux. |
| R33 | Lista de monitores mostra nomes úteis (conector via RandR, ex.: `DP-1`, `HDMI-1`). |

### 4.4 Etapa 4 — Empacotamento Flatpak

| ID | Requisito |
|----|-----------|
| R34 | Manifest `com.obsproject.Studio.Plugin.InputOverlayGG` (ou namespace próprio) seguindo o padrão Flathub, com `--device=input` (permissão crítica — sandbox bloqueia `/dev/input`). |
| R35 | Instalação local testada: `flatpak install --user` + captura funcionando dentro do sandbox. |
| R36 | CI no GitHub Actions com o runtime do OBS. Distribuir `.flatpak` nas releases; submissão ao Flathub é opcional/pós-v1. |

### 4.5 Etapa 5 — CI e qualidade

| ID | Requisito |
|----|-----------|
| R37 | Job Linux no `.github/workflows/build.yml`: compilação + testes unitários no Ubuntu. |
| R38 | Testes estendidos para a tabela EV code → enum. |
| R39 | Conformidade clang-format/gersemi nos arquivos novos. |

### 4.6 Etapa 6 — Validação manual e release Linux

| ID | Requisito |
|----|-----------|
| R40 | Testado em GNOME (Wayland), KDE Plasma (X11 e Wayland) e uma sessão X11 simples. |
| R41 | Verificados: posição do cursor/multimonitor, trilha, cliques, todos os layouts, modificadores, numpad, game mode. |
| R42 | README (instruções Flatpak + grupo `input`) e wiki atualizados. |
| R43 | Release publicada com `.flatpak` e tarball do build manual. |

## 5. Riscos e mitigações (Plano B)

| Risco | Mitigação | Requisito |
|-------|-----------|-----------|
| Permissão de `/dev/input` confunde usuários | Log claro + wiki com udev rule pronta | R31 |
| Posição do cursor no Wayland puro | v1 aceita rastreamento relativo; portal quando possível; documentado | R28 |
| Flatpak bloqueia input global | `--device=input` no manifest + teste real | R34, R35 |
| Game mode indisponível no Wayland | Fallback "sempre mostrar cursor" + nota no README | R30 |

## 6. Marcos e ordem de entrega

1. **M1 — Windows v1.1.0**: R1–R18 completos (bloqueiam a release).
2. **M2 — Linux funcional**: R19–R33 (etapas 1–3; núcleo do port).
3. **M3 — Linux distribuído**: R34–R43 (Flatpak pode começar em paralelo assim que o build manual
   funcionar; etapas 5–6 fecham a primeira release Linux).

## 7. Critérios de aceite consolidados

Uma release (Windows ou Linux) é aceita quando:

- Todos os requisitos bloqueantes do plano correspondente estão verificados.
- Não existem crashes conhecidos, erros novos no log ou recursos sem liberação.
- Build validado, testes automatizados e bateria manual executados e registrados.
- Documentação (README, notas de versão, hash, wiki quando aplicável) atualizada.
