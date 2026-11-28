# Done

History of what is already in the tree and in the NROs. "Done" means built and
audited on the host; **it does not** mean tested on hardware.

## Port foundation

- [x] Single NRO with the mGBA libretro core linked statically
  (`POCKET_STATIC_CORE=ON`), with no `dlopen` and no `.so` on the SD card.
- [x] `PD_STATIC_CORE` in `linux/main.c` to call `retro_*` directly.
- [x] `M_CORE_GB` and `M_CORE_GBA` intact: `.gb`, `.gbc`, and `.gba`.
- [x] mGBA built with `-O3`; optional LTO (`-DPOCKET_LTO=ON`).
- [x] Performance parity: `idleOptimization=detect`, Switch audio 2048 + queue,
  60 Hz pacing with audio ratio, renderer override, quick-menu guards.
- [x] `clkrst` at 1785 MHz, restored on focus loss and exit.
- [x] libnx HID touch (`hidInitializeTouchScreen` /
  `hidGetTouchScreenStates`) mapped from 1280x720 to the renderer output.
- [x] SDL without synthetic touch-mouse events so a tap arrives once.
- [x] `romfs` with PixelSmall, PixelOperator, Atkinson Hyperlegible, and their
  licences.
- [x] NACP, icon, and `nx_create_nro`; `package.py` for the SD ZIP.
- [x] `switch/CMakeLists.txt` with devkitA64 toolchain, SDL2/SDL2_ttf,
  `pd_puff`, and `pd_png`.

## Native Switch hardening

- [x] `Swkbd`: `swkbdConfigMakePresetDefault`, `GuideText`, initial cursor,
  clean cancellation, result log, and a safe filename cap.
- [x] Touch enabled in handheld and tabletop; dock (`Console`) still disables it.
- [x] Explicit `appletMainLoop()` in the event pump; exit request stops the loop.
- [x] `__nx_applet_exit_mode = 1` for title-takeover NROs.
- [x] Focus loss pauses emulation/audio and restores the stock clock; focus
  return re-applies 1785 MHz.
- [ ] Hardware validation of the above is still pending.

## Companion 4A - shared kit and bridge

- [x] `switch/ui/ui_kit.c/.h` with the launcher's ARGB primitives, TTF cache,
  text draw/fit, dim and Glass panel.
- [x] The launcher uses `ui_kit` for those primitives without a visual change.
- [x] `libretro/pd_core_ui.h` with the core state accessors, native overlay flag,
  quick item bridge, state/FF/leave helpers.
- [x] `pd_ui_activate`, `pd_ui_set_tab`, `pd_ui_settings_changed`.
- [x] `nativeOverlay` in `pd_libretro.c`; the game keeps its native canvas.
- [ ] Hardware validation of the refactor is still pending.

## Companion 4B - native pause menu

- [x] `switch/ui/pause_ui.c/.h`: centered Glass panel, TTF title/rows, output
  size 720p/1080p.
- [x] L3 opens/closes it; the core's own Quick Menu is disabled while the host
  owns L3.
- [x] Rows: field quick actions from `pd_core_quick_items`, SAVE STATE,
  LOAD STATE, FAST-FORWARD, COMPANION, SETTINGS, LEAVE GAME, RESUME.
- [x] Blocked quick actions dimmed with their reason; two-step confirmations
  for LOAD STATE and LEAVE GAME.
- [x] D-pad/stick, A/B, touch; the game keeps running behind with input masked.
- [x] `pd_core_*` state/FF/leave/companion bridge.
- [ ] Hardware validation of the pause menu is still pending.

## Pre-4C audit and cleanup

- [x] Removed the obsolete `switch/spikes/ui_kit` prototype: tracked source,
  fonts, and build outputs.
- [x] Removed dead `draw_divider`, `lastSelected`, `ui_kit_dim`, and
  `ui_kit_panel`.
- [x] Fixed stale launcher comments ("six" actions, `headerSel`) and verified
  the Android header order: SORT, SEARCH, VIEW, ADD, REFRESH, HELP. Switch
  keeps SORT, SEARCH, VIEW, REFRESH, HELP; ADD is intentionally absent because
  ROMs go in `roms/`; Settings is the rail section.
- [x] Added `planning/ANDROID_PARITY.md`: governing rule, Android feature
  ledger, platform differences, engine gaps, legacy paths, forgotten
  requirements.
- [x] Revoked the no-rail launcher decision; the Android landscape rail is now
  required in Launcher 1B.
- [x] Identified missing Android features: HEAL, ROD, TURBO, HUD GAME look,
  MOVE ADVICE, status bar, full shaders, overlays, RING/GRID Quick Menu,
  launcher rail, media page, and the remaining tools.
- [x] Rebuilt after the cleanup with 0 undefined symbols:
  `dist/PokeDaisy-NX-pre4c-audit.nro`, 15,125,888 bytes, SHA-256
  `DC3A1BC267988DFFE27457E96DFD67858D6EEEBDED11398BD974E1FBCAF80B08`.
- [ ] Hardware validation of this cleanup build is pending.

## Companion 4C - native floating window, PARTY and SETTINGS

- [x] `switch/ui/companion_ui.c/.h`: Android `SidePanel.kt` geometry
  (879x634 at 720p, 1317x950 at 1080p), 0x8C scrim, blue/cream/gold frame,
  X, PARTY + SETTINGS tabs, L/R hints, touch and controller.
- [x] `switch/ui/companion_party.c`: 2x3 party slots with ROM icons,
  nickname, level, HP bar, status, held item; summary MOVES/STATS/LEARN;
  SWITCH through the live-memory party swap; EVOLVE/TAKE hidden because
  their libretro backends are not ported.
- [x] `switch/ui/companion_settings.c`: native groups and rows, pick-lists,
  HUD SHOW and TAB BAR modals, reset confirmation; saves with
  `pd_core_settings_apply`.
- [x] `switch/ui/switch_host.h` + `linux/main.c`: FF SPEED, REWIND, LCD,
  GAME VOLUME and MUTE bridge, persisted in `host.ini`.
- [x] `L3` pause's COMPANION/SETTINGS open the native window; the core
  320x240 Companion is no longer the 4B bridge for these two rows.
- [x] Build: `dist/PokeDaisy-NX-companion-4c.nro`, 15,158,656 bytes, SHA-256
  `FD3FE047780F7B95DAD0738B48A00A85B035CF30FE8FD9E9D1FE065DDD834058`,
  0 undefined symbols.
- [ ] Hardware validation of 4C is pending.
- [ ] 4C.1 Android RING/GRID Quick Menu remains next.

## Companion 5A - standardization and touch parity

- [x] `ui_kit`: one alpha-aware ARGB8888 `ui_surface` and one full-screen
  presenter. `pause_ui` and `companion_ui` migrated; key-color layers and
  per-screen textures removed (no magenta fringes).
- [x] `switch/ui/input.c/.h`: normalized `ui_event` (pointer, drag, wheel,
  buttons, consumed) fed by SDL/HID once per frame.
- [x] Touch drag: launcher list/grid, pause rows, PARTY LEARN, SETTINGS list.
- [x] Companion opens freeze emulation; party swap runs on a stopped emulator,
  refreshes the snapshot and keeps the rollback check.
- [x] Volume/mute unified in `pd_settings` (`gameVolume`/`gameMuted`); the host
  bridge keeps only FF SPEED, REWIND and LCD.
- [x] PARTY: INFO page, EXP bar, types/gender and `pd_party_source` palette hook.
- [x] Shell keeps PARTY + SETTINGS + gear; no MORE until more native tabs exist.
- [x] Build: `dist/PokeDaisy-NX-companion-5a.nro`, 15,162,752 bytes, SHA-256
  `5A4D61B604C36E4466592E16194BE68FE0383D9BAF7ECCB789A6C5A46FB9624C`,
  0 undefined symbols; commit `23263c8d`.
- [ ] Hardware validation of 5A is pending.
- [ ] 4C.1 Android RING/GRID Quick Menu remains next.

## Launcher correction - reuse `linux/library.c`

- [x] Removed `switch/ui/launcher_ui.c/.h`, the second Switch-only launcher
  that guessed icons, proportions and background art.
- [x] The launcher calls the existing `library_draw` / `library_draw_top` from
  `linux/library.c` (Linux, macOS and Windows renderer): `PD_LOGO`,
  `PD_ICON_STAR`, `PD_ICON_CLOCK`, `PD_ICON_SEARCH`, `PD_ICON_INFO`,
  `PD_ICON_GEAR`, `LIB_ICON_*`, `CategoryArt`, pills, rows, rail, legend.
- [x] Header extended from SORT + VIEW to SORT, VIEW, ADD, REFRESH, HELP and
  SETTINGS using the existing assets; ADD explains the `roms/` path.
- [x] Full-width page with **no left rail**, matching the Android screenshot;
  Settings moves to the header gear.
- [x] Touch drag on the list and SETTINGS uses the shared `ui_event` router
  (`library_drag`).
- [x] The 640x360 design grid is scaled whole (2x at 720p, 3x at 1080p); no
  guessed 1080p layout.
- [x] List rows match `LibraryRomRow`: the game's path under the title, no
  console tag; 54-px rows and 44-px covers on the 640x360 grid.
- [x] Build: `dist/PokeDaisy-NX-launcher-classic.nro`, 15,125,888 bytes, SHA-256
  `BA51E39C89BD01F65B8146D94ABD546CD1C650DB18A9913A0340351B0EC57AC5`,
  0 undefined symbols. The earlier `F9ED8D72...` build was superseded by the
  row correction above; commit `70857d4c` for the row, `78ff9ae6` for the
  full-width Android screenshot layout and `BA51E39C...` artifact.
- [ ] Hardware validation is pending.
- [ ] Audit `pause_ui` and the 4C Companion against existing `pd_ui` /
  `GbaPartySlot` / `QuickMenu` assets before 4C.1.

## Launcher (current: classic `library.c`)

> The launcher reuses the existing classic renderer from `linux/library.c`
> (Linux, macOS and Windows), not a second Switch-only drawing. Its 640x360
> grid is the Android classic library design and is scaled whole to 720p/1080p.
> The media page remains Launcher 1B. See [`LAUNCHER_UI.md`](LAUNCHER_UI.md).

- [x] `PD_LOGO`, `PD_ICON_STAR`, `PD_ICON_CLOCK`, `PD_ICON_SEARCH`,
  `PD_ICON_INFO`, `PD_ICON_GEAR`, `LIB_ICON_*` and `CategoryArt`; no invented
  header icons or flower.
- [x] Header actions SORT, VIEW, ADD, REFRESH, HELP, SETTINGS; ADD explains the
  Switch `roms/` path.
- [x] Pills ALL / FAVORITES / RECENT / GB / GBC / GBA / DS / HACKS with the
  existing colours and counts; empty views stay hidden.
- [x] List/grid rows, covers, titles, paths, favourite and save icons, and the
  selected ring from `library.c`.
- [x] Rail `GAMES / TOOLS / SETTINGS` remains on desktop; the Switch classic
  library is full width with Settings on the header gear, as in the screenshot.
  Bottom legend, game menu, rename/delete/backup/hide and light/dark themes.
- [x] Touch drag on the list and SETTINGS (`library_drag`).
- [ ] Media page and remaining classic-library details: Launcher 1B.

## Core and in-game experience

- [x] Core Companion (`pd_ui`) with PARTY, BAG, DEX, MAP, GUIDE, SETTINGS, and
  more.
- [x] Core Quick Menu in ring/grid (`quick_menu.c`).
- [x] Field HUD (`hud.c`) with layouts and looks.
- [x] EXPAND / ZOOM and host HUD at window resolution.
- [x] Battery saves with automatic backups before opening.
- [x] Save states and rewind.
- [x] Configurable fast-forward and smart FF.
- [x] LCD filter and A/B swap.
- [x] Core touch panel for DS when the DS core arrives.
- [x] GB/GBC/GBA and hacks through `pd_configs_gen.h`.

## Documentation

- [x] `switch/PORT.md`: port architecture, static core, frontend, data, build,
  and limitations.
- [x] `switch/DAISY_LAUNCHER.md`: `mac-launcher` merge, `clkrst`, HID, artifacts,
  and test guide.
- [x] `switch/UPSTREAM_BRANCHES.md`: audit of `macos-support` and
  `mac-launcher`.
- [x] `switch/ANDROID_LAUNCHER_CHECKLIST.md`: reduced to a pointer to the
  planning directory (the duplicate checklist was removed).
- [x] `switch/planning/ANDROID_PARITY.md`: governing rule and full Android
  feature ledger.
- [x] `switch/planning/STANDARDIZATION.md`: compatibility/reuse audit,
  one-renderer/input/path standard, regressions and adjusted 4C proposal.
- [x] `README.md`: description, features, install, build, and "What is not in
  this build".
- [x] `docs/manual/*`: Companion, cheats, saves, link play, Pal Park/Poké
  Transfer specs.

## Reference commits

| Commit | Description |
|---|---|
| `78ff9ae6` | Launcher: full-width Android screenshot layout, no Switch rail, SORT/VIEW/ADD/REFRESH/HELP/SETTINGS. |
| `70857d4c` | Launcher rows: Android path under the title, 54-px list row, 44-px cover. |
| `6baff8ea` | Launcher correction: reuse `linux/library.c`, remove `launcher_ui.c`, Android header actions, `Swkbd` search, touch drag. |
| `23263c8d` | Companion 5A: alpha presenter, touch router, safe party swap, unified volume/mute, PARTY INFO/EXP/palette. |
| `6a5e7dc0` | Compatibility, reuse and standardization audit. |
| `9cfce40f` | Companion 4C lifecycle and party-swap logs. |
| `943d7989` | Companion 4C: native floating window, PARTY and SETTINGS. |
| `1b7fd8a3` | Pre-4C audit: cleanup, Android parity ledger, launcher header/rail reconciliation. |
| `51fa7cbc` | Companion 4B: native `L3` pause menu. |
| `7aa6d912` | Companion 4A: shared `ui_kit` and `pd_core_ui` bridge. |
| `f3b62251` | Native hardening: `Swkbd`, tabletop touch, lifecycle/exit/focus. |
| `c0918e11` | mGBA performance parity with FullDex. |
| `9d38d328` | Spike 1 UI kit: TTF, touch, clocks, Glass. |
| `9bba2f04` | Merge `origin/mac-launcher` into `switch/daisy-launcher`. |
| `0b0aec2f` | Switch integration: `clkrst`, HID touch, POSIX guards, 2x viewport. |
| `cf4fbd8b` | Native Android-style launcher and game menu (Phase 1B). |
| `3d3dac5c` | Menu trimmed to real actions; `Swkbd` for search/rename. |
| `86295199` | Strict launcher audit, real actions, and `Swkbd`. |

## Artifacts

| NRO | Size | SHA-256 | Status |
|---|---:|---|---|
| `PokeDaisy-NX-launcher-classic.nro` | 15,125,888 | `BA51E39C89BD01F65B8146D94ABD546CD1C650DB18A9913A0340351B0EC57AC5` | Current launcher correction; hardware pending |
| `PokeDaisy-NX-companion-5a.nro` | 15,162,752 | `5A4D61B604C36E4466592E16194BE68FE0383D9BAF7ECCB789A6C5A46FB9624C` | 5A build; hardware pending |
| `PokeDaisy-NX-companion-4c.nro` | 15,158,656 | `FD3FE047780F7B95DAD0738B48A00A85B035CF30FE8FD9E9D1FE065DDD834058` | Previous 4C build; hardware pending |
| `PokeDaisy-NX-pre4c-audit.nro` | 15,125,888 | `DC3A1BC267988DFFE27457E96DFD67858D6EEEBDED11398BD974E1FBCAF80B08` | Cleanup build; hardware pending |
| `PokeDaisy-NX-companion-4b.nro` | 15,125,888 | `AEE97521CE0F466F8A50D3C8455F003931E9E281173F4BCDAE1B8A5877BDAD02` | Protected 4B build; hardware pending |
| `PokeDaisy-NX-daisy-launcher-ttf.nro` | 15,109,504 | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` | Reference launcher; hardware pending |
| `PokeDaisy-NX-daisy-launcher.nro` | 13,322,424 | `3377B350503111E79C2D9121BB05DEC8244A6C114D8D1AFD9EDF54B3520B361A` | Previous pixel launcher |
| `PokeDaisy-NX-mGBA-base.nro` | 13,277,368 | `BB64E04F57CA95304D0321A6C128633A88D4DCBBD6FFF6127F59ABBCCE9B16BE` | mGBA base without launcher/clock |
| `PokeDaisy-NX-mGBA-lto.nro` | 13,445,304 | `907DF694B1663BA8CBBF0018CE6127059914736161DAF0A404BC293395344865` | mGBA + LTO |

## Done but not verified on hardware

- Boot and exit through title takeover.
- `clkrst` and restoration on focus loss.
- Touch in handheld; tabletop still needs the fix described in
  `NATIVE_SWITCH.md`.
- `Swkbd`: works, but the prompt is not clearly visible and the preset is
  missing.
- Core Companion/Quick Menu/HUD at scaled 320x240.
- Audio, pacing, and absence of crackle.
- Save/load states and backups.
- Local covers and `gamelist.xml`.

The checklist is in [`HARDWARE_TEST.md`](HARDWARE_TEST.md).
