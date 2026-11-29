# Standardization and compatibility audit (pre-4C revision)

This page records the audit requested before expanding Companion 4C. It does
not change code. It defines the standard the Switch port must follow from now
on, lists the incompatibilities found, and gives the adjusted 4C proposal.

## 0. The three mandatory rules

1. **100% Android fidelity, with reuse when it really matches.**
   Android `app/` is the visual, functional and touch specification, in
   landscape, within Horizon OS limits. If a C/C++ menu from `linux/`,
   `windows-support`, `macos-support` or `mac-launcher` matches a large part of
   Android, reuse it and adapt it to native 720p/1080p with TTF. **Every button,
   tab, list, modal and control that is touch in Android must accept HID touch
   on Switch (handheld and tabletop), not only the controller.**
2. **Compatibility and standardization on every commit.**
   The build mixes `3ds/`, `linux/`, `switch/ui/`, `libretro/`, mac/windows
   branches, Fulldex and libnx. Every commit must keep one renderer, one
   input/focus/touch model, one path/save model and one data model. No duplicate
   libraries or conflicting state.
3. **At most one build per turn.**
   Make all C/C++ changes and checks first, then build once at the end. If no
   C/C++ changed, do not build at all. This audit changed only `.md` files, so
   it has **zero builds**.

## 0.1 100% audit standard (current)

Android `app/` is the only truth. **Official decision:** the Switch launcher
uses the classic single-screen `LibraryScreen` structure and adapts the
`LauncherScreen.kt` console experience to the one screen (A/B/X/Y legend,
B menu, X media page, white last-played row). The Android second-screen
`Presentation` is the only platform difference; the media page is a
one-screen adaptation. See [AUDIT_100.md](AUDIT_100.md) S1.

**UI first, backend second.** Every Android control, row, menu entry and page
is drawn even before its engine exists. A missing engine shows the Android
blocked/notice state or a neutral shared notice; it never removes or crops the
control. This supersedes the old hide-until-backend rule.

**Nothing procedural in the frame path.** Static icons, frames, cards and the
backdrop are pre-rendered textures/9-slices/atlases; text is cached; only
dirty rectangles are uploaded. See [PORT_PLAN_100.md](PORT_PLAN_100.md) §10.

**One reference surface and one stack.** Classic frame plus the console
controls is the single reference; do not reintroduce Android's two-display
`Presentation`. Do not add a second Companion/pause/settings renderer. The
legacy stack is listed in [LEGACY_REMOVAL.md](LEGACY_REMOVAL.md).

**Every touch surface is HID.** Tap, drag, fling, long-press, dismiss-outside,
focus-return and auto-scroll must match UI_BEHAVIOUR_SPEC.md. Controller and
touch are equal.

**Audit docs are part of the standard:** [AUDIT_100.md](AUDIT_100.md),
[UI_BEHAVIOUR_SPEC.md](UI_BEHAVIOUR_SPEC.md),
[PARITY_GAPS.md](PARITY_GAPS.md).

## 0.2 Current implementation status (Phase 6D + 7A)

Built in `dist/PokeDaisy-NX-android-classic-7a.nro` (SHA-256
`79F82FD5AACCF6B3D53A6C356E2140D064B7A10C2AD891EC1FAEF040E380DE04`,
0 undefined symbols): live ITEMS USE/GIVE, PARTY TAKE/EVOLVE, Quick-Menu and
MAP FLY/REPEL, PixelSmall default with a FONT switch, one host overlay owner,
`pk_cheats` linked with per-CRC `.cheats`, a master switch, ADD CODE through
`Swkbd` and the 15 built-in GBA cheats. Earlier `classic-6c`
(`19323B72...`), `classic-6` (`B1F0ECE5...`), `classic-5` (`B720A43E...`),
`classic-4` (`AD9F2456...`), `classic-3` (`1FBFA0D1...`), `classic-2`
(`02161206...`) and `classic-1` (`6156C45A...`) remain as references.
## 1. Module inventory and current incompatibilities

| Module | Role today | Problem / risk |
|---|---|---|
| `switch/ui/ui_kit.c/.h` | Native ARGB/TTF primitives, text cache, Glass helpers | Only two fonts (PixelSmall/PixelOperator); no Atkinson; canvas is 24-bit RGB, so alpha is lost; no shared presenter. |
| `switch/ui/launcher_ui.c` | Native launcher presentation | **Removed.** It guessed header icons, row heights and background art; the launcher now reuses `linux/library.c`. |
| `switch/ui/pause_ui.c` | Native `L3` list | Own ARGB texture and key-color compositing; no scroll; not Android RING/GRID; touch rows/confirm only. |
| `switch/ui/companion_ui.c` | Native 4C shell | Own ARGB texture and key-color compositing; tabs/close/rows touchable, but content scroll is controller-only; duplicate overlay ownership with pause. |
| `switch/ui/companion_party.c` | Native PARTY | Touch slots/chips, but LEARN list scroll is D-pad-only; slot art is a palette approximation, not the game-specific Android slot assets. |
| `switch/ui/companion_settings.c` | Native SETTINGS | Touch rows/pick-lists, but the long list cannot be dragged; some rows configure core state not yet reflected by the native window. |
| `linux/main.c` | Host: SDL, HID, paths, audio, pacing, input globals | `pointerPulse`, `libraryClick`, `mouseWindowX`, `hostSet`, `muted` are shared globals; each screen consumes them differently. Legacy 320x240 host menu still reachable. |
| `linux/library.c` | Classic launcher renderer + data/actions | **It is the Switch launcher now.** Uses Android's `PD_LOGO`, `PD_ICON_*`, `LIB_ICON_*`, `CategoryArt`, pills, rows, rail and legend on the 640x360 design grid. It still owns its own paths, settings and cover worker. |
| `libretro/pd_libretro.c` | Core bridge, `pd_canvas` 24-bit, settings, quick/HUD | `pd_settings` and `pd_canvas` are core-owned; native UI uses another model. `PD_ACTION_SETTINGS_CHANGED` and `pd_core_settings_apply` are two apply paths. |
| `3ds/core/pd_ui*.c` | Companion state machine, 320x240 drawing | Data/actions reusable; pixel drawing is not native 720p; focus IDs and touch state are a third input model. |
| `linux/quick_menu.c` | 320x240 RING/GRID Quick Menu | Good geometry/step/touch hit model; pixel visual. |
| `linux/hud.c` | Pixel HUD, four layouts, three looks, sizes, parts | Missing Android GAME look and MOVE ADVICE; visual pixel; hit model useful. |
| `linux/libretro-ds/companion_ui.cpp` | DS companion adapter | DS-specific layout/pages; pattern only, not Android GBA. |
| `windows/ds-core/pd_ds_overlay.cpp` | Windows DS overlay | DS-specific engine and two-screen layout; not the Android GBA Companion. |
| `linux/status_bar.c` | Does not exist | Android `GameStatusBar` (place, money, clock, battery) has no C implementation yet. |

## 2. The single standard from now on

**The code is the single source of truth.** Screenshots and user feedback are
diagnostics: they can reveal a translation error, but they never define the
layout. When a picture and `app/` disagree, find the code path
(`LibraryFrame`, `LibraryProjection.shown`, `launcherHeader`, `GbaTextMetrics`)
and port that behavior. Never move, hide or redraw a control to match a photo.

**Nothing is hand-drawn.** Every icon, bitmap, palette and shape is generated
from `app/` by a checked-in generator (`3ds/tools/gen_icons.py`,
`3ds/tools/gen_tool_icons.py`, the ImageVector path data) or ported from the
actual composable. No hand-written pixel matrices, no invented
`stroke_circle`/`fill_tri` icons, no custom backgrounds.

### 2.1 One renderer

- **Native TTF/Glass UI:** `switch/ui/ui_kit.c/.h` for pause and the 4C
  Companion. It owns SDL_TTF, fonts, the text cache, ARGB primitives and the
  full-screen presenter.
- **Classic launcher:** `linux/library.c`/`pd_canvas` on the 640x360 Android
  design grid, scaled whole to 720p/1080p. This is not a legacy fallback: it is
  the existing cross-platform port of Android's classic library and the only
  launcher renderer after `launcher_ui.c` was removed.
- **Required change:** keep the alpha-aware `ui_kit` surface for pause and the
  Companion; do not create a second launcher skin. The old key-color layers in
  those two screens are gone; `library_draw_top` keeps its key-color mask only
  inside the classic presenter, which converts it to alpha.

### 2.2 One color/texture model

- Standard: **ARGB8888 `0xAARRGGBB`** at the renderer output, with alpha.
- `pd_canvas` stays RGB only for core drawing; native UI must not treat its
  key-color layer as alpha.
- One full-screen texture/presenter path for overlays; no per-screen texture
  ownership duplicated in `pause_ui` and `companion_ui`.

### 2.3 One input/focus/touch model

- Add `switch/ui/input.c` (or equivalent) with a normalized `ui_event`:
  pointer down/up/move, controller press/repeat/release, wheel, and a consumed
  flag.
- One owner at a time: launcher, game, pause, companion. Each screen exposes
  `on_event()` and hit rectangles; the router sends the event once.
- HID touch in handheld and tabletop is the same path as the mouse; dock has no
  pointer.
- **Every Android-touch surface must be touchable:** header actions, rail, tabs,
  pills, cards, lists, modals, pick-lists, summary pages, scroll, long lists,
  X/close and outside-dismiss. Controller-only scrolling is a bug.

### 2.4 One path/save model

- One `pd_paths`/`host_io` service owns `sdmc:/switch/pokedaisy/` and its
  `roms/`, `saves/`, `states/`, `covers/`, `backups/`, `host.ini`, core
  `settings.ini` and `game-settings/`.
- `linux/library.c`, `linux/main.c`, `libretro/pd_libretro.c` and the native UI
  must ask that service; no ad-hoc `snprintf` paths in each module.

### 2.5 One data model

- `pd_snapshot`: live game data.
- `pd_settings`: core/Companion settings.
- `library_native_*`: library data/actions.
- `hostSet`: only host playback/audio/window settings.
- `pd_ui`: state machine for core screens not yet native.
- Native UI reads these; it does not keep parallel copies of game/settings
  state.

### 2.6 One action path

- `PD_ACTION_SETTINGS_CHANGED` and `pd_core_settings_apply()` must become one
  path: mutate `pd_settings`, persist, apply look/HUD, refresh.
- Host volume/mute and core `gameVolume`/`gameMuted` must be unified or one must
  be explicitly read-only.

### 2.7 One overlay lifecycle

- One owner flag/manager for `nativePause`, `nativeOverlay`, `pause_ui` and
  `companion_ui`. Screens do not set each other's flags ad hoc.
- The legacy 320x240 host menu (`START+SELECT`/`MENU`) is a duplicate path. It
  stays only until native SETTINGS/STATES/HOTKEYS cover it, then it is removed
  on Switch.

## 3. Regressions and fragile points found

| Area | Finding | Impact |
|---|---|---|
| Launcher | No Android rail; Add omitted; no drag; top bar only | Not 100% Android horizontal; touch list is click/hold, not drag. |
| Pause | `PAUSED` list is not Android Quick Menu; long list has no scroll | Touch cannot reach all rows; 4C.1 required. |
| Companion shell | Key-color compositing; duplicate texture/presenter; only PARTY/SETTINGS | Visual fringes; architecture duplication; missing tabs. |
| PARTY touch | Slots/chips touchable; LEARN scroll only D-pad | Android touch parity broken for long learnsets. |
| SETTINGS touch | Rows/pick-lists touchable; list not draggable | Long list cannot be dragged; D-pad only. |
| Party swap | Writes live party records with `busWrite8` while the game runs | Risk if the game is mid-transition; needs a paused/transactional path. |
| Settings | `pd_core_settings_apply` bypasses the core action; host/core volume duplicated | Two behaviors can drift. |
| Legacy host menu | Still reachable with `START+SELECT` | Two in-game menus, neither Android. |
| Pointer globals | `pointerPulse`/`libraryClick` consumed by multiple screens | Risk of double handling or lost taps. |
| Fonts | `ui_kit` lacks Atkinson; core uses bitmap | Reading text not at Android fidelity; two font systems. |
| Status bar | No C implementation | Android `GameStatusBar` missing. |
| HUD | Missing GAME look and MOVE ADVICE | Android HUD parity incomplete. |
| Launcher | No badges/media page/ToolsPage | Android launcher parity incomplete. |

## 4. Launcher comparison

Estimates are feature coverage, not a pixel diff.

| Source | Structure vs Android classic | Visual vs Android | Touch | Verdict |
|---|---:|---:|---|---|
| `linux/library.c` (Linux/Mac/Windows branches) | ~75%: rail, header, pills, list/grid, game menu, settings, covers | ~55%: pixel classic library at 640x360; missing Android's exact 1.25 metrics and media page | Pointer/wheel; rail/game actions; HID drag | **Use as the launcher.** Its 640x360 grid is the classic Android design; add the missing header actions and media page; the Switch layout is full width, no rail. |
| `switch/ui/launcher_ui.c` | ~55%: top bar, pills, list/grid, game menu subset; no rail/Add/media | ~45%: guessed TTF/Glass, wrong icons/proportions | Click/hold; no drag | **Removed.** It was a second design, not a port. |
| `origin/macos-support` / `origin/mac-launcher` | Same `library.c` classic design; mac-launcher adds fixes/DS engine | Same ~55%; Cocoa menu not portable | Same | **Same renderer; reuse its fixes, not a new skin.** |
| `origin/drake-dot-o/windows-support` | Same older `library.c` classic design | ~50%; no separate native UI | Same | **Same renderer; reuse its fixes.** |
| Android `app/` | 100% spec | 100% spec | 100% spec | **Truth.** |

Conclusion: `linux/library.c` is the existing C port of Android's classic
library and is now the Switch launcher. The previous plan to replace it with a
new native TTF drawing was wrong; it produced a screen that did not resemble
Android. The correct work is to extend this renderer with the missing Android
actions (SEARCH, REFRESH, HELP, SETTINGS), keep ADD out on Switch, and add the
media page in Launcher 1B.

## 5. Pause menu comparison

| Source | Android overlap | Touch | Verdict |
|---|---:|---|---|
| `switch/ui/pause_ui.c` | ~20-30%: save/load/FF/quick actions, but not RING/GRID | Rows/confirm yes; no scroll | Interim; replace with 4C.1. |
| `linux/quick_menu.c` | ~80%: RING/GRID, action model, touch hits | `quick_hit` / `quick_list_hit` | **Reuse geometry/step/action model; redraw with TTF.** |
| `windows/ds-core/pd_ds_overlay.cpp` | ~15-20%: DS quick menu/overlay | DS touch | Not Android GBA; pattern only. |

## 6. Companion, HUD and Quick Menu comparison

| Source | Behavior/data vs Android | Visual vs Android | Touch | Reuse |
|---|---:|---:|---|---|
| `3ds/core/pd_ui*.c` | ~85-90%: tabs, party, bag, dex, map, guide, battle, settings, states, boxes, card, nuzlocke | ~35-45%: 320x240 pixel | `pd_ui_touch` + hit ids | **State/data/actions yes; drawing no.** |
| `linux/quick_menu.c` | ~80% | ~40% | `quick_hit` | **Geometry/action model for 4C.1.** |
| `linux/hud.c` | ~75-85%: four layouts, three looks, sizes, parts | ~40-50% | `hud_hits`; host routes | **Data/hits; native 4F drawing.** |
| `linux/libretro-ds/companion_ui.cpp` | ~20-30% (DS pages) | DS | DS touch | **Pattern only.** |
| `windows/ds-core/pd_ds_overlay.cpp` | ~15-25% (DS) | DS | DS touch | **Pattern only.** |
| `linux/status_bar.c` | 0% (missing) | 0% | — | **Implement in 4F.** |

## 7. Adjusted 4C proposal

The 4C base (shell + PARTY + SETTINGS) exists from commit `943d7989`. Before
expanding it, apply this revision:

1. **Standardize the renderer first.**
   - `ui_kit` gets an alpha-aware surface and shared presenter.
   - Migrate `pause_ui`/`companion_ui`; remove key-color fringing.
   - The launcher uses `linux/library.c`; `launcher_ui` is removed.
2. **Standardize input/touch.**
   - Add the `ui_event` router; screens return `consumed`.
   - Add drag scrolling to launcher, pause, companion PARTY learn list and
     SETTINGS list.
   - Add touch to every Android-touch surface; verify handheld/tabletop.
3. **Fix the party swap transaction.**
   - Pause emulation or write between safe frames; check battle/transition;
     verify rollback. Add logs and a refusal path.
4. **Unify SETTINGS apply.**
   - One `pd_settings` -> save -> `pd_look_apply` -> HUD refresh path.
   - Unify host volume/mute with core settings or mark core rows read-only.
5. **Shell fidelity.**
   - Android tab bar rules: max 5 + gear, MORE only when native tabs exist.
   - Add Android frame/backdrop details; keep the 879x634 / 1317x950 geometry.
6. **PARTY fidelity.**
   - Add INFO/EXP/type/gender; reuse `pd_party_source` palettes.
   - EVOLVE/TAKE only when the live-memory backend exists; otherwise hidden.
7. **SETTINGS fidelity.**
   - Use the `pd_ui_settings.c` row catalogue; show a row only when its backend
     is real for Switch.
   - Add the missing rows as their engines land.
8. **4C.1 Quick Menu.**
   - Reuse `linux/quick_menu.c` RING/GRID geometry/step/action list.
   - Redraw native TTF; ensure touch hits for every tile and list row.
9. **Launcher 1B.**
   - Add the Android landscape rail, exact frames, drag, badges, ToolsPage,
     media page. Keep `library.c` as data/action backend.
10. **Validation.**
    - Controller and HID touch on every surface.
    - No omitted/cropped Android rows. Missing backends show the Android blocked/notice state.
    - One build at the end of the turn.

## 8. Audit result for this turn

### 5A implementation status

- `ui_kit` alpha surface + presenter: **done**; `pause_ui` and `companion_ui`
  migrated, no key-color layers.
- `input.c` pointer/drag router: **done**; drag added to launcher, pause,
  PARTY LEARN and SETTINGS.
- Safe party swap: **done** by freezing emulation while the Companion is open.
- Volume/mute: **unified** in `pd_settings`; host bridge keeps only FF SPEED,
  REWIND and LCD.
- PARTY: INFO page, EXP bar, types/gender and `pd_party_source` hook.
- Still open: full controller focus router, single path/save service, single
  overlay owner, legacy 320x240 host menu. The launcher presenter migration is
  resolved by removing the second renderer (see section 9).
- Build: `dist/PokeDaisy-NX-companion-5a.nro`, 15,162,752 bytes,
  `5A4D61B604C36E4466592E16194BE68FE0383D9BAF7ECCB789A6C5A46FB9624C`,
  0 undefined symbols, commit `23263c8d`.

### Build and validation

- **One successful artifact** for 5A; failed compiles were retried until clean.
- 0 undefined symbols and 0 warnings; `_GBCore`/`GBContext` and
  `_GBACore`/`GBAContext` symbols present, so GB/GBC/GBA support is intact.
- Docs updated: this page, `README.md`, `DONE.md`, `PENDING.md`, `SCHEDULE.md`,
  `HARDWARE_TEST.md`, `ANDROID_PARITY.md`, `DAISY_LAUNCHER.md`, `PORT.md`.
- Protected NROs verified unchanged.
- 4C is now the validated-by-build 5A implementation; hardware validation and
  4C.1 remain.

## 9. Launcher literal translation: `linux/library_android.c`

The 5A launcher and the later `library.c` full-width pass were not a literal
translation of current `app/`. `switch/ui/launcher_ui.c` and its custom skin
are gone. The launcher is now `linux/library_android.c`, a C translation of the
real composables; `linux/library.c` remains the data/action backend.

Translated composables:

- `LibraryFrame` and `LibraryNav` (`GAMES / TOOLS / SETTINGS` rail,
  `NAV_RAIL_ITEM=76.dp`, `NAV_ICON=36`, docked frame, open white block).
- `OptionTitleWindow` and `OptionListWindow` with the exact
  `OptionColors.titleLayers` / `listLayers`, fills, radius and padding.
- `launcherHeader()`: SORT, SEARCH, VIEW, REFRESH, HELP; ADD omitted because
  Horizon has no file picker.
- `QuickViewPills` (`PILL_RADIUS=5`, `7u/5u`, `star`/`clock`, counts), with
  empty views hidden.
- `LibraryRomRow`, `LibraryRomTile`, `LibraryCover`, `CategoryArt.kt` and
  `ButtonLegend`.
- `DaisyBackdrop.kt`: page, three radial blobs, dot grid and six rotating logo
  petals. No `blur_h` or custom glass panel.
- `GbaText.kt` / `GbaTextMetrics`: Pixel Operator TTF, 1.25 / 1.0 sizes,
  three shadow copies, native 1280x720 / 1920x1080.
- Header icons rasterised from `LibraryIcons.kt` / Material ImageVector path
  data, not drawn with circles or `?`.
- `ToolsPage`: eight `LibraryTool` cards, `TOOL_CARD_MIN=300.dp`, 8u gaps,
  fixed card height, generated `ToolIcons` (`patch`, `link`, `trade`, `edit`,
  `sprites`, `palPark`, `collection`, `transfer`) and title/blurb from
  `LibraryActivity.kt` via `gen_tool_icons.py`; one visible cursor, touch and
  D-pad, scroll.
- `SETTINGS`: the grouped `GroupedRows` page with the real `settingsLookRows` /
  `HomeScreen` / host rows and the VERSION row; unsupported Android pages are
  hidden. The cursor is drawn only while the page owns focus.
- SORT BY and the two-column game menu are the Android `LibrarySort` /
  `LibraryGameMenu` structures, with `gen_library_icons.py` generating
  `linux/library_icons.h` from `LibraryIcons.kt` and the Material core Edit/Delete.
- TOOLS speed: rounded fills use one span per row; wrapped blurbs measure once
  per word. HELP is a full page (manual reader still pending).

Build: `dist/PokeDaisy-NX-launcher-classic.nro`, 15,195,520 bytes,
`448F65CE88415D19445095469781A588DB08CF3BC58D7DD48AA2B8AFEF13180B`,
0 undefined symbols, commit `30df397e`.

The 100% audit block changed only .md files: **0 C/C++ changes, 0 builds, no
new NRO**. The current NRO/hash above is unchanged.

Remaining audit: `companion_ui`/`companion_party`/`companion_settings` and
`pause_ui` are still Switch-authored. Replace them with the existing
`pd_ui_party.c`/`pd_ui_settings.c` translations and `QuickMenu.kt` (4C.1);
`QuickMenu` RING/GRID is the next code block.
