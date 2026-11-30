# Linux evdev Capture Design

## Goal

Replace the Linux keyboard and mouse capture stubs with real evdev capture while preserving the existing capture interfaces and Windows behavior.

## Scope

- Read keyboard and mouse events from accessible `/dev/input/event*` devices.
- Aggregate state across multiple devices and retain press/click sequence semantics.
- Map Linux `KEY_*` codes to the existing `keyboard_overlay_key` enum.
- Capture relative mouse motion and left/right button presses.
- On X11, expose monitor names and normalized cursor position through XCB/RandR, and detect fullscreen game mode through EWMH.
- On Wayland sessions without an available X11 display, report cursor position and game mode as unavailable.
- Keep the existing Linux CI build and add hardware-independent mapping tests.

This stage does not implement device hotplug, Wayland portals, libinput, Flatpak packaging, or Linux text rendering. Devices are enumerated at initialization; unplugging a device during runtime is not handled in this stage.

## Architecture

### evdev event source

Add a small Linux-only evdev core that enumerates `/dev/input/event*`, opens devices non-blocking, identifies keyboard and mouse capabilities with evdev ioctls, and polls the open descriptors from one dedicated thread. Keyboard and mouse capture subscribe independently; the first subscription starts the core and the last unsubscribe stops it. The core dispatches events only to subscribers that requested the matching device capability. Device nodes that cannot be opened are skipped; if a capture module finds no usable relevant device, its initializer returns false and reports a clear permission/device diagnostic. As on Windows, `obs_module_load` still registers the sources and succeeds; capture unavailability must not prevent the plugin from loading.

Use Linux evdev directly rather than adding libevdev/libinput. The kernel evdev ABI provides the required event and capability interfaces, so this avoids an extra runtime/build dependency. Keep device enumeration and polling bounded and shut the thread down cleanly before closing descriptors.

### Keyboard capture

Keep the public API in `keyboard-capture.h`. The Linux implementation maintains per-device physical key states, aggregates identical keys across devices, updates logical key states on aggregate transitions, and increments each key's monotonic `press_sequence` only on the up-to-down edge. `keyboard_capture_sample` copies a coherent snapshot. In WASD layout with arrow aliases enabled, W/A/S/D report the OR of the corresponding arrow key and letter key, with an alias sequence incremented only when that aggregate alias changes from up to down.

Keep the EV-code mapping in a small pure function/module so it can be tested without `/dev/input`. Map supported keys explicitly; unsupported event codes are ignored. Preserve distinct left/right modifiers where the existing enum distinguishes them. The existing `KEYBOARD_KEY_ENTER` and `KEYBOARD_KEY_NUMPAD_ENTER` compatibility behavior remains unchanged unless the event code itself distinguishes them.

### Mouse capture

Keep the public API in `mouse-capture.h`. Aggregate mouse button-down state across devices; increment left/right click sequences only on aggregate up-to-down edges. Accumulate `REL_X` and `REL_Y` into shared signed 64-bit totals.

Under X11, use XCB and the RandR extension for monitor enumeration/names and cursor coordinates, normalized to the selected monitor or full virtual desktop according to the existing interface contract. Detect fullscreen mode using the active window and EWMH `_NET_WM_STATE_FULLSCREEN`. If XCB or the display connection is unavailable (including pure Wayland), return unavailable for position/game mode without preventing evdev keyboard and mouse button/motion capture.

## Build and dependencies

- Select Linux implementations only on Linux; retain current Win32 source selection.
- Link XCB and XCB RandR only for Linux, using pkg-config/CMake package discovery.
- Install the corresponding development packages in the Linux CI job.
- Do not route macOS through Linux source files. Keep macOS behavior explicit as unsupported/stubbed until a macOS implementation is requested.
- Record the direct-evdev and XCB/RandR choices in `docs/decisions/0001-linux-input-capture.md`.

## Failure handling and permissions

- Treat missing or inaccessible evdev nodes as non-fatal per-device errors.
- If a capture initializer finds no readable relevant devices, emit an OBS log message explaining the `input` group/udev permission requirement, return false from that capture initializer, and let `obs_module_load` continue registering the sources.
- X11 connection and RandR/EWMH failures only disable the relevant monitor/position/game-mode capability.
- Shutdown must stop and join the polling thread before closing file descriptors.

## Tests

- Add hardware-independent tests for representative EV-code mappings, including letters, modifiers, arrows, function keys, keypad keys, Print Screen, and unsupported codes.
- Test aggregate keyboard transitions and monotonic sequences, including two devices holding the same key and release from only one device.
- Test WASD/arrow alias transitions and press sequences.
- Test aggregate mouse-button transitions and relative totals through an injectable event/state boundary; tests must not need real `/dev/input` devices or an X server.
- Keep the existing Windows build/tests unchanged and run both Windows and Linux CI jobs.

## Acceptance criteria

1. Linux CI builds the plugin against the project's OBS 33.0.1 API and all unit tests pass without input hardware or an X server.
2. On a Linux desktop with readable evdev devices, keyboard keys, aliases, mouse buttons, and relative motion update using the existing interfaces and sequence semantics.
3. On X11, monitor names and cursor position are available when XCB/RandR operations succeed.
4. On Wayland without X11, evdev capture remains usable while cursor position and game mode report unavailable.
5. Inaccessible devices and shutdown are handled without hangs, crashes, or leaked descriptors.

## Known limitations

- Device hotplug is not handled until a later stage; devices are discovered at initialization.
- Wayland cursor coordinates and fullscreen detection are unavailable without compositor/portal support.
- Linux key labels remain transparent until a separate text-rendering implementation is added.
- Linux/macOS capture is not available through this design on macOS; this work targets Linux only.
