# Linux evdev Capture Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Replace Linux input stubs with evdev keyboard, mouse button, and relative-motion capture, plus X11 monitor/cursor/game-mode support.

**Architecture:** A Linux-only evdev core enumerates readable devices and polls them on one stoppable thread. Linux keyboard and mouse modules consume dispatched events and maintain the existing shared snapshot/sequence semantics. XCB/RandR/EWMH provides optional X11-only cursor and monitor features.

**Tech Stack:** C17, Linux evdev ioctl/poll/pthread, XCB, XCB RandR, CTest, GitHub Actions.

**Spec:** `docs/superpowers/specs/2026-11-30-linux-evdev-capture-design.md`

## Global Constraints

- Preserve the public interfaces in `src/keyboard-capture.h` and `src/mouse-capture.h`.
- Do not change Windows capture behavior or source selection.
- Do not add libevdev/libinput; use the Linux evdev ABI directly.
- Linux capture failure must not prevent OBS from loading/registering sources.
- Keep tests runnable without `/dev/input` hardware or an X server.
- No hotplug, Wayland portal, Flatpak packaging, or Linux text rendering in this stage.

## Review Focus

- One physical key held on two keyboards remains logically down until both release; sequence increments only once per aggregate down edge.
- A press and release between overlay ticks still advances the sequence and is observable.
- WASD alias state does not release while either its letter or arrow key remains down.
- Closing/removing a device cannot leave keys/buttons stuck or race descriptor closure with the polling thread.
- Missing evdev permissions or X11 must disable only affected capture capabilities, not crash or block OBS source registration.

---

### Task 1: Pure Linux key mapping

**Files:**
- Create: `src/keyboard-evdev-map.h`
- Create: `src/keyboard-evdev-map.c`
- Create: `tests/test_keyboard_evdev_map.c`
- Modify: `tests/CMakeLists.txt`
- Modify: `CMakeLists.txt`

**Interfaces:**
- Produces `bool keyboard_evdev_map_key(unsigned int ev_code, enum keyboard_overlay_key *key)`. Returns false for unsupported codes and leaves `*key` untouched on failure.
- Uses the existing `enum keyboard_overlay_key` from `keyboard-capture.h`.

- [ ] **Step 1: Write mapping tests first.** Cover W/A/S/D, left/right modifiers, arrows, F1/F12, keypad 0/Enter, Print Screen, and an unsupported code. Assert both success and exact enum; assert output remains unchanged for unsupported input.
- [ ] **Step 2: Build and run the new test to confirm it fails because the mapping API is absent.**
- [ ] **Step 3: Implement the explicit EV_KEY mapping table/function.** Preserve the existing compatibility that regular Enter and keypad Enter map as the existing enum/API permits; document in the test if Linux can distinguish but the current model intentionally does not. Add the source to the Linux plugin target.
- [ ] **Step 4: Run `test_keyboard_evdev_map` and the existing CTest suite.**
- [ ] **Step 5: Commit the mapping and test.**

### Task 2: Testable event-state aggregation

**Files:**
- Create: `src/keyboard-capture-linux-state.h`
- Create: `src/keyboard-capture-linux-state.c`
- Create: `src/mouse-capture-linux-state.h`
- Create: `src/mouse-capture-linux-state.c`
- Create: `tests/test_linux_capture_state.c`
- Modify: `tests/CMakeLists.txt`
- Modify: `CMakeLists.txt`

**Interfaces:**
- `void keyboard_capture_linux_state_reset(void);`
- `void keyboard_capture_linux_state_event(unsigned int device_slot, unsigned int ev_code, bool down);`
- `void keyboard_capture_linux_state_remove_device(unsigned int device_slot);`
- `void keyboard_capture_linux_state_snapshot(enum keyboard_capture_layout layout, bool arrow_aliases, struct keyboard_capture_snapshot *snapshot);`
- `void mouse_capture_linux_state_reset(void);`
- `void mouse_capture_linux_state_event(unsigned int device_slot, unsigned int type, unsigned int code, int value);`
- `void mouse_capture_linux_state_remove_device(unsigned int device_slot);`
- `void mouse_capture_linux_state_totals(int64_t *x, int64_t *y);`
- `void mouse_capture_linux_state_buttons(long *left, long *right, bool *left_down, bool *right_down);`
- Device state is keyed by a bounded integer slot allocated by the evdev core; removal releases that slot's contributions without resetting monotonic sequences.

- [ ] **Step 1: Write state tests first.** Cover same-key multi-device aggregation, one complete press/release before sampling, alias letter+arrow overlap, button aggregation across devices, and REL_X/REL_Y sums.
- [ ] **Step 2: Run the test and confirm it fails because state APIs are absent.**
- [ ] **Step 3: Implement state processors with a fixed `EVDEV_CORE_MAX_DEVICES` slot limit shared with the core; update logical/alias/button sequences only on aggregate up-to-down transitions. Add both sources to the Linux plugin target.**
- [ ] **Step 4: Run the new tests repeatedly and run existing keyboard/mouse tests.**
- [ ] **Step 5: Commit state processors and tests.**

### Task 3: evdev device discovery and polling lifecycle

**Files:**
- Create: `src/evdev-core-linux.h`
- Create: `src/evdev-core-linux.c`
- Create: `tests/test_evdev_core_linux.c` (only if the core's enumeration/dispatch logic can be isolated without device nodes; otherwise keep lifecycle checks in manual/CI compilation)
- Modify: `CMakeLists.txt`

**Interfaces:**
- `typedef void (*evdev_event_callback)(void *context, unsigned int device_slot, unsigned int type, unsigned int code, int value);`
- `struct evdev_device_caps` contains booleans `has_ev_key`, `has_keyboard_key`, `has_rel`, `has_rel_x`, `has_rel_y`, `has_btn_left`, and `has_btn_right`.
- `void evdev_core_classify_device(const struct evdev_device_caps *caps, bool *keyboard, bool *mouse);` classifies a keyboard by `has_ev_key && has_keyboard_key`; classifies a mouse by `has_ev_key && (has_btn_left || has_btn_right || (has_rel && (has_rel_x || has_rel_y)))`.
- `bool evdev_core_subscribe(evdev_event_callback callback, void *context, bool keyboard, bool mouse);`
- `void evdev_core_unsubscribe(evdev_event_callback callback, void *context);`
- The core supports both capture modules subscribing independently. The first subscriber discovers devices/starts the thread; the last unsubscriber stops and joins it. Each subscriber receives events only for its requested capability.
- The core assigns stable slots for all currently discovered devices, filters capabilities using evdev ioctls, and polls descriptors on one dedicated thread.

- [ ] **Step 1: Add tests for the pure capability classifier.** Verify keyboard-only, mouse-only, combined, unsupported, and REL-only devices using exact `evdev_device_caps` values.
- [ ] **Step 2: Run the classifier test and confirm it fails before implementation.**
- [ ] **Step 3: Implement enumeration of `/dev/input/event*`, capability checks, non-blocking opens, poll loop, subscriber dispatch, stop signaling, and join-before-close shutdown. Skip inaccessible/unsupported devices; log when no usable devices are found.**
- [ ] **Step 4: Run the classifier test, compile the Linux target with `-Werror`, and verify the empty-device path returns unavailable without hanging.**
- [ ] **Step 5: Commit the evdev core.**

### Task 4: Wire Linux keyboard and mouse capture

**Files:**
- Modify: `src/keyboard-capture-linux.c`
- Modify: `src/mouse-capture-linux.c`
- Modify: `src/plugin-main.c` (Linux-specific permission/unavailable diagnostics only, if module-level logging is not sufficient)
- Modify: `CMakeLists.txt`
- Create: `src/keyboard-capture-stub.c`
- Create: `src/mouse-capture-stub.c`

**Interfaces:**
- Existing `keyboard_capture_*` and `mouse_capture_*` public functions remain unchanged.
- Each capture module owns its state processor and subscribes its callback to the shared evdev core. The core remains active until both modules unsubscribe.
- Capture initializers return false when no usable relevant device exists; OBS module loading still succeeds.
- CMake selects Win32 implementations on Windows, evdev implementations only on Linux, and portable empty stubs on macOS until a native backend exists.

- [ ] **Step 1: Add integration-level tests around callbacks/state processors for unsupported codes, release events, multiple devices, and initialization failure.**
- [ ] **Step 2: Confirm tests fail before replacing the stubs.**
- [ ] **Step 3: Connect core dispatch to keyboard mapping/state and mouse button/relative state.** Ensure each callback ignores unrelated event types and key repeat value `2` does not create a new press edge.
- [ ] **Step 4: Build and run all Linux tests; confirm Windows CI still builds the unchanged Win32 source selection and macOS selects only portable capture stubs.**
- [ ] **Step 5: Commit keyboard/mouse evdev integration.**

### Task 5: X11 monitor, cursor position, and game mode

**Files:**
- Modify: `src/mouse-capture-linux.c`
- Modify: `CMakeLists.txt`
- Modify: `.github/workflows/build.yml`

**Interfaces:**
- Implement the existing mouse capture API for monitor count/name, normalized position, and game mode.
- XCB/RandR/EWMH failures return safe unavailable/false results without disabling evdev input.

- [ ] **Step 1: Add tests for normalization, selected-monitor bounds, invalid monitor fallback, and X11-unavailable behavior using extracted pure calculations where needed.**
- [ ] **Step 2: Confirm tests fail before adding the X11 implementation.**
- [ ] **Step 3: Implement XCB connection, RandR monitor enumeration, cursor query, and `_NET_WM_STATE_FULLSCREEN` check.** Close XCB resources cleanly; return unavailable if no X11 display/extension is usable.
- [ ] **Step 4: Link `xcb` and `xcb-randr` only on Linux and install their development packages in the Linux CI job.**
- [ ] **Step 5: Run Linux CTest without `DISPLAY`; verify capture tests still pass and X11 APIs return unavailable safely.**
- [ ] **Step 6: Commit X11 support and build dependency changes.**

### Task 6: End-to-end verification and documentation

**Files:**
- Modify: `docs/architecture/responsibilities/capture.md`
- Modify: `docs/architecture/overview.md`
- Modify: `PLAN-LINUX.md`
- Modify: `docs/operations/troubleshooting.md` (permission guidance, if that file is the canonical troubleshooting location)

- [ ] **Step 1: Update architecture docs to describe evdev thread/state sharing and X11-only position support; document `input` group/udev permission setup and Wayland limitations.**
- [ ] **Step 2: Mark stage-2 capture items complete in `PLAN-LINUX.md`, leaving hotplug/portal/rendering items pending.**
- [ ] **Step 3: Run `git diff --check`, Windows CI, and Linux CI; confirm all tests pass.**
- [ ] **Step 4: Perform manual validation on a Linux X11 session with readable evdev devices: letters/modifiers/numpad, aliases, multiple keys, mouse buttons/motion, monitor selection, and shutdown. Record remaining limitations.**
- [ ] **Step 5: Commit the documentation and final verification updates.**
