# Input-overlay

Mouse and keyboard sources for [OBS Studio](https://obsproject.com), made for gameplay streams, tutorials, and other videos where showing pressed buttons is useful.

## Goal

Fast and customizable input overlays for OBS — add them as sources and see your keys and mouse light up in real time.

## What it does

The plugin adds two sources:

- **Mouse** — shows the cursor, a trail behind it, and a highlight effect on clicks.
- **Keyboard** — on-screen keyboard that lights up as you type. Includes WASD, 100%, Extras, OSU! mania, OSU!standard, CS2, and Valorant layouts.

Neither is a filter. Add them as sources, the same way you'd add a browser or an image.

## Status

**Ready to use, but not yet fully stable.** The plugin works and is usable today, but there is still a lot to implement and improve. Expect changes and bugs.

## Installation

### Option A: ZIP package (recommended — no installer, no SmartScreen)

1. Install OBS Studio 33 from <https://obsproject.com> if you don't have it yet.
2. Download `Input-overlay_v1.1.1.zip` from the [releases](https://github.com/Guigumi/obs-plugin-gg/releases) page.
3. Close OBS Studio.
4. Extract the zip into:
   `%PROGRAMDATA%\obs-studio\plugins\input-overlay\`
   (create the folder if it doesn't exist).
5. Start OBS again.

> No `.exe` is involved, so Windows Defender / SmartScreen will not flag anything.

### Option B: installer (classic .exe)

Download `Input-overlay_v1.1.1_Setup.exe` from the [releases](https://github.com/Guigumi/obs-plugin-gg/releases) page, close OBS Studio, and run it as administrator.

> **Note on Windows Defender / SmartScreen:** The `.exe` installer may be flagged by Windows. This is a false positive — click "More info" → "Run anyway", or use Option A to avoid the `.exe` entirely.

> **OBS 33 plugin location:** The DLL goes directly in `%PROGRAMDATA%\obs-studio\plugins\input-overlay\` (no `bin\64bit` subfolder). The old location is marked Legacy and stops loading in OBS 34.

OBS is the only dependency. No extra programs or drivers required.

## Quick start

**Adding the mouse:**

1. In **Sources**, click `+` and pick **Mouse**.
2. Name it and confirm. The source appears in your scene.
3. In the properties, use **Cursor**, **Trail**, and **Clicks** to turn each part on or off.
4. Move the source above your game capture in the scene list.

**Adding the keyboard:**

1. Click `+` in **Sources** and pick **Keyboard**.
2. The **W A S D** layout is ready: the four keys appear dimmed and light up as you press them.
3. Choose another layout to show the main keyboard, extras, OSU!, CS2, or Valorant keys.
4. Resize and move the source freely; it only decides where the keyboard sits on screen.

Start by adjusting **Key Size** and **Spacing**. Everything else has a default that works in most scenes.

## Going further

For Game Mode, custom layouts, capture details, building from source, and other advanced settings, check out the [wiki](https://github.com/Guigumi/obs-plugin-gg/wiki).

Found a bug or have an idea? Open an issue on the project page.

## License

Licensed under the [GPL-2.0](LICENSE). You're free to copy, modify, and distribute it, as long as you keep the same license and copyright notices.
