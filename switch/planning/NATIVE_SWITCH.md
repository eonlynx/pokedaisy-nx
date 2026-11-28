# Native Switch audit

> The 100% Android/Switch audit is in [`AUDIT_100.md`](AUDIT_100.md),
> [`PARITY_GAPS.md`](PARITY_GAPS.md) and
> [`PORT_PLAN_100.md`](PORT_PLAN_100.md). This page remains the native-call
> reference.

Comparison of PokeDaisy's native calls with the neighbouring ports that already
use them:

- Fulldex: `frontend/switch_platform.cpp`.
- Emerald NX: `switch_port/src/switch_lifecycle.c`, `switch_input.c`,
  `switch_main.c`, `switch_clock.c`.
- mkxp-z Switch: `switch/switch_swkbd.cpp`, `switch/switch_pickerui.cpp`,
  `docs/SWITCH.md`.
- The-Oracles-Project-NX: `launcher/main.c`, `sdl_*`, `ui/ui_anim.c`.

The rule: PokeDaisy keeps its Android landscape UI; from the neighbours we take
**calls, initialization order, and error handling**, not their interface. The
governing rule and feature ledger are in
[`ANDROID_PARITY.md`](ANDROID_PARITY.md).

Status: the `Swkbd` preset/guide/cancel/log change, tabletop touch, explicit
`appletMainLoop`, `__nx_applet_exit_mode`, and focus pause are **implemented**;
hardware validation is still pending.

---

## 1. Switch keyboard (`Swkbd`)

### What PokeDaisy does today

`linux/library.c` (SEARCH) and `switch/ui/pause_ui.c`/`ui_kit` (fonts):

```c
#ifdef __SWITCH__
static bool switch_text_input(const char *guide, const char *initial, char *out, size_t cap) {
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0))) return false;
  swkbdConfigMakePresetDefault(&kbd);
  swkbdConfigSetType(&kbd, SwkbdType_Normal);
  if (guide) swkbdConfigSetGuideText(&kbd, guide);
  swkbdConfigSetInitialText(&kbd, initial ? initial : "");
  swkbdConfigSetStringLenMax(&kbd, (u32)(cap - 1));
  Result rc = swkbdShow(&kbd, out, cap);
  swkbdClose(&kbd);
  return R_SUCCEEDED(rc);
}
#endif
```

### What is right

- Uses native `Swkbd`, not SDL text input (SDL text input can bring up the
  system keyboard at unexpected times; Fulldex avoids it).
- `swkbdCreate`/`swkbdClose` are paired.
- `swkbdConfigSetInitialText` for search/rename.
- `swkbdConfigSetStringLenMax` with the buffer size.
- `SwkbdType_Normal` is valid for game names with accents.
- Cancellation is treated as `false` (do not change anything).

### What is missing or wrong

1. **No `swkbdConfigMakePresetDefault`.**
   - `swkbdCreate` zeroes the config; it works, but loses
     `initialCursorPos=1` (cursor at the end), `returnButtonFlag`,
     `blurBackground`, and the default QWERTY type.
   - Fulldex reference: `swkbdConfigMakePresetDefault(&kbd)`.
   - mkxp reference: `swkbdConfigMakePresetDefault(&kbd)`.

2. **The header is probably not visible.**
   - `SwkbdTextDrawType_Line` only applies when `stringLenMax` is 1..32;
     PokeDaisy uses 63 (search) and 199 (rename). The keyboard uses `Box`, so
     the header does not show.
   - Fix: `swkbdConfigSetGuideText(&kbd, header)` (always visible) in addition
     to/instead of `HeaderText`.
   - Fulldex reference: `swkbdConfigSetGuideText(&kbd, guide)`.

3. **It does not log the `Result`.**
   - On hardware, `fprintf(stderr, "[swkbd] 0x%x\n", rc)` distinguishes
     cancellation from a real failure.
   - Fulldex reference: it prints the result.

4. **It does not clear `out[0]` before `swkbdShow`.**
   - If the user cancels, the caller must not read garbage. Even though the
     caller checks the bool, clearing is safer.

5. **Rename can produce an overlong filename.**
   - `out[200]` allows 199 bytes; the final name plus extension can exceed the
     FAT/exFAT limit. Cap to a safe length (for example 120) or validate
     `NAME_MAX`.

6. **No numeric mode for the future save editor.**
   - For level, IVs, EVs, money: `SwkbdType_NumPad` with a short
     `swkbdConfigSetStringLenMax`.
   - For keys/APIs: password preset (`swkbdConfigMakePresetPassword`).

### Proposed change

```c
static bool keyboard_text(const char *guide, const char *initial, char *out, size_t outsz) {
  if (!out || outsz < 2) return false;
  out[0] = 0;
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0))) return false;
  swkbdConfigMakePresetDefault(&kbd);
  swkbdConfigSetType(&kbd, SwkbdType_Normal);
  if (guide && *guide) swkbdConfigSetGuideText(&kbd, guide);
  swkbdConfigSetInitialText(&kbd, initial ? initial : "");
  swkbdConfigSetStringLenMax(&kbd, (u32)(outsz - 1));
  const Result rc = swkbdShow(&kbd, out, outsz);
  swkbdClose(&kbd);
  fprintf(stderr, "[swkbd] guide=\"%s\" rc=0x%x\n", guide ? guide : "", (unsigned)rc);
  if (R_FAILED(rc)) { out[0] = 0; return false; }
  return true;
}
```

`swkbdShow` must not be called from another thread: the host calls it on the
main thread, which is correct.

---

## 2. Touch

### Today

`linux/main.c`:

```c
if (appletGetOperationMode() != AppletOperationMode_Handheld) {
  switchTouchWasDown = false;
  pointerHeld = false;
  return;
}
```

- Calls `hidInitializeTouchScreen()` after `SDL_Init`.
- Reads `hidGetTouchScreenStates(&state, 1)`.
- Maps 1280x720 to the renderer output.
- Disables `SDL_HINT_TOUCH_MOUSE_EVENTS` to avoid double input.
- Uses `pointerPulse` so a fast tap still reaches the core.

### Problem

**Tabletop also has a touch screen**, but the code enables it only in
`Handheld`. In `Tabletop` the user cannot touch the UI.

Emerald NX reference (`switch_input.c`) disables touch only with
`AppletOperationMode_Console` (dock), not tabletop.

### Proposed change

```c
if (appletGetOperationMode() == AppletOperationMode_Console) {
  switchTouchWasDown = false;
  pointerHeld = false;
  return;
}
```

Keep the 1280x720 -> output mapping. In dock there is no touch, so it stays
disabled.

### Additional pending work

- Drag scrolling with momentum in launcher and Companion.
- In the native Companion, distinguish tap, long-press, and drag; the launcher
  currently uses ~400 ms for long-press.

---

## 3. Lifecycle, HOME, and exit

### Today

- `switch_clock_hook` listens for `AppletHookType_OnExitRequest` and
  `AppletFocusState`.
- `windowAway` is set by SDL `FOCUS_LOST`/`FOCUS_GAINED` events.
- `pauseAway` (host.ini) defaults to `false`.
- There is no explicit `appletMainLoop()` in `events()`; the binary contains a
  call (probably from SDL), but the host does not control it.
- `__nx_applet_exit_mode = 1` is not defined.

### References

- Emerald NX: `switch_lifecycle.c` uses `appletHook`, `appletMainLoop()` every
  frame, and `appletGetFocusState()`; `switch_main.c` defines
  `__nx_applet_exit_mode = 1` and exits through `__libnx_exit`.
- mkxp-z: `appletMainLoop()` every frame; focus loss pauses work and resets
  clocks on return.
- Fulldex: `appletMainLoop()` in its loops.

### Proposed changes

1. In `events()` or at the top of each loop:

```c
#ifdef __SWITCH__
if (!appletMainLoop())
  running = 0;
#endif
```

2. In `linux/main.c`, outside `main`:

```c
#ifdef __SWITCH__
u32 __nx_applet_exit_mode = 1;
#endif
```

Verify on hardware that exiting from title takeover does not show "The software
was closed because an error occurred".

3. Focus:
   - On `AppletHookType_OnFocusState`, set a `switchFocused` flag.
   - When unfocused, skip `core.run()` and mute audio, or force
     `windowAway = true` on Switch.
   - On return, reset clocks/audio and do not resume with held keys.

4. Do not call `svcExitProcess` except as an emergency; let `return` +
   `__nx_applet_exit_mode` exit cleanly.

---

## 4. CPU / memory clocks

### Today

- `clkrst` at 1785 MHz with a CPU session.
- Restores the previous clock on focus loss and exit.
- Does not touch EMC.

### References

- Fulldex: CPU 1785 and EMC 1600 during fast-forward; restores both.
- Emerald NX: CPU 1785; no EMC.
- mkxp-z: CPU 1785; `noboost.txt` disables it.

### Decision

- Keep CPU at 1785 MHz while the game runs.
- EMC 1600 is optional; measure with mGBA before making it permanent. If used,
  open `PcvModuleId_EMC` and restore it on focus/exit.
- Do not open/close sessions every frame; only on state changes.

---

## 5. Filesystem

- PokeDaisy uses `sdmc:/switch/pokedaisy` and `romfs:/` through newlib.
- There is no explicit `fsdevMountSdmc()` in `main.c`; the port works because
  SDL/romfs or libnx already leaves `sdmc:` available. If `fopen` failures
  appear on hardware, add it at startup and `fsdevUnmountAll()` on exit.
- Emerald NX does it explicitly in `switch_main.c`; use it as the reference if
  debugging is needed.
- `romfsInit` runs in `ui_kit_init` (pause/Companion call it); `romfsExit` runs
  on shutdown. That is correct for the fonts.

---

## 6. File dialogs and cover picker

- **Horizon has no native file dialog.** Confirmed by
  `The-Oracles-Project-NX/launcher/file_dialog.h` ("the Switch, which has no
  dialog") and applied by Fulldex with a dedicated folder.
- For SET COVER:
  - `sdmc:/switch/pokedaisy/covers/`
  - list PNG/JPG, show thumbnails, choose with A/touch.
  - persist the choice per ROM.
- For LOAD SAVE / SAVE FOLDER:
  - `sdmc:/switch/pokedaisy/load/` and `saves/`, with a custom picker.
- Do not use `SDL_ShowOpenFileDialog` on Switch: there is no backend.

---

## 7. Text and fonts

- The launcher uses `SDL_ttf` with `romfs:/PixelSmall.ttf` and
  `romfs:/PixelOperator.ttf`.
- `text_width` calls `TTF_SetFontSize` for measurement; the size is reused for
  drawing.
- The text cache (`TC_MAX 512`) is enough for the launcher; the native
  Companion should use a per-tab or per-size cache.
- Atkinson only for long text (GUIDE/DEX). Do not use Atkinson for all UI.
- The current core Companion uses the pixel font at 320x240; Phase 4 replaces it
  with TTF.

---

## 8. Packaging and startup

- Single NRO, static core, no `dlopen`.
- `romfs` with fonts and licences.
- NACP version from `app/build.gradle.kts`.
- 256x256 icon.
- `nx_create_nro` and `package.py`.
- HOME Menu title: `PokeDaisy`.
- Title takeover is recommended for memory and `clkrst`; album/applet mode may
  refuse clocks.

Pending:

- Verify the NRO exits cleanly when closed from title takeover.
- Verify it does not leave the clock boost on exit.
- Verify the stderr log does not grow without limit (today it goes to
  console/nxlink; there is no rotated file like Emerald NX). Optional: log to
  `sdmc:/switch/pokedaisy/pokedaisy.log` with rotation.

---

## 9. What not to copy

- **Fulldex UI**: `launcher.h`, `ui_settings.h`, `glass.h` are its visual
  language. Reuse loaders/structures only.
- **Emerald NX UI**: it is the game engine, not the launcher.
- **mkxp-z UI**: RPG Maker picker; only the keyboard/touch/lifecycle matter.
- **Oracles UI**: its `ui_draw`/`ui_font` is a CSS-like renderer; `ui_anim.c`
  (MIT) and `pause.c` patterns can be reused, not the style.
- **macOS code**: `mac_menu.m`, updater, signing, GameController; out of Switch.
- **Android code**: intents, document picker, Android `ADD TO HOME`; on Switch
  these are NRO forwarders.

---

## 10. Native action summary

| Action | Priority | Size | Reference |
|---|---|---|---|
| `Swkbd` preset + guide + cancel/log | P0 | S | Fulldex `Keyboard`, mkxp `switch_swkbd` |
| Touch in tabletop | P0 | S | Emerald NX `switch_input.c` |
| Explicit `appletMainLoop` | P0 | S | Emerald NX, mkxp, Fulldex |
| `__nx_applet_exit_mode = 1` | P0 (verify) | S | Emerald NX `switch_main.c` |
| Pause on focus loss | P1 | S/M | Emerald NX `switch_lifecycle.c` |
| Optional EMC 1600 | P2 | S | Fulldex `FastClock` |
| Rotated log | P3 | S | Emerald NX, mkxp |
| Custom cover picker | P1 | M | Fulldex `ImportArt` |
| Custom save picker | P2 | M | Fulldex `artwork/`, `saves_page.h` |
