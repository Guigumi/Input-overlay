# Input Overlay GG

Mouse and keyboard sources for [OBS Studio](https://obsproject.com), made for gameplay streams, tutorials and other
videos where showing the pressed buttons is useful.

## What it does

The plugin adds two sources:

- **Mouse** shows the cursor (always, or only while in a game), a trail behind it, and a highlight effect on clicks. You pick the monitor, then set the size, opacity, and color of each piece.
- **Keyboard** is an on-screen keyboard that lights up as you type. It includes `W A S D`, `Keyboard 100%`,
  `Extras`, `OSU! mania`, `OSU!standard`, `CS2` and `Valorant` layouts.

Neither is a filter. You add them as sources, the same way you'd add a browser or an image.

## Installation

### Option A: ZIP package (recommended — no installer, no SmartScreen)

1. Install OBS Studio 33 from <https://obsproject.com> if you don't have it yet.
2. Download `Input_overlay_gg_v1.1.1.zip` from the [releases](https://github.com/Guigumi/obs-plugin-gg/releases) page, or build it yourself with `.\package.ps1`.
3. Close OBS Studio.
4. Extract the zip into:
   `%PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\`
   (create the folder if it doesn't exist).
5. Start OBS again.

> No `.exe` is involved, so Windows Defender / SmartScreen will not flag anything.

### Option B: install script (PowerShell)

Run `install.ps1` as administrator. It copies the DLL and assets into
`%PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\` for you.

### Option C: installer (classic .exe)

Download `Input_overlay_gg_v1.1.1_Setup.exe` from the [releases](https://github.com/Guigumi/obs-plugin-gg/releases) page, close OBS Studio, and run it as administrator.

> **Note on Windows Defender / SmartScreen:** The `.exe` installer is a new, open-source tool that hooks into keyboard/mouse inputs, so Windows might flag it. This is a false positive. Use Option A to avoid the `.exe` entirely, or click "More info" -> "Run anyway".
>
> **OBS 33 plugin location:** The installer places the DLL directly in
   `%PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\` (no `bin\64bit` subfolder), which is the
   location OBS 33 uses. The old `bin\64bit` location is marked Legacy and stops loading in OBS 34.

OBS is the only dependency. No extra programs or drivers required.

## Quick start

**Adding the mouse:**

1. In **Sources**, click `+` and pick **Mouse**.
2. Give it a name and confirm. The source shows up in your scene.
3. In the properties, use the **Cursor**, **Trail**, and **Clicks** checkboxes to turn each part on or off.
4. Move the source above your game capture in the scene list so the overlay sits on top.

**Adding the keyboard:**

1. Click `+` in **Sources** and pick **Keyboard**.
2. The **W A S D** layout is already set up: the four keys appear dimmed and light up as you press them.
3. Choose another layout to show the main keyboard, extras, OSU! controls, CS2 or Valorant keys.
4. Use the layout-specific `Key: ...` fields to change the displayed labels.
5. Resize and move the source freely; it only decides where the keyboard sits on screen.

When you're starting out, just adjust **Key Size** and **Spacing**. Everything else has a default that works fine in most scenes.

## Going further

The steps above are enough to get you started. For Game Mode, the custom layout, capture details, building from source, and other advanced settings, check out the [wiki](https://github.com/Guigumi/obs-plugin-gg/wiki).

Found a bug or have an idea? Open an issue on the project page.

## License

Licensed under the [GPL-2.0](LICENSE). You're free to copy, modify, and distribute it, as long as you keep the same license and copyright notices.

## Changelog

### 1.1.1

- Build distribuído como pacote ZIP (sem instalador `.exe`) para evitar o SmartScreen do Windows; script `package.ps1` para gerar o pacote e `install.ps1` para instalação manual.
- `obs-studio` atualizado de `32.2.1` para `33.0.1` no `buildspec.json`.
- `plugin-support.c.in`: `obs_log` não faz mais alocação de heap por linha de log (usa buffer fixo), removendo alocações recorrentes no caminho quente.
- `keyboard-overlay.c`: remoção da amostragem duplicada de captura em `video_render` (o `video_tick` já amostra o estado).
- Instalação Windows para OBS 33: DLL e assets vão direto em `%PROGRAMDATA%\obs-studio\plugins\mouse-overlay-gg\` (sem `bin\64bit`). A localização antiga fica Legacy e para de carregar no OBS 34.
- `install.ps1`, `installer.iss` e `helpers.cmake` atualizados para o novo destino do OBS 33.
