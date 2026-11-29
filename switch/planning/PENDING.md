# Pending

Everything still missing, by priority. Each entry says what is reused, what it
depends on, and where it lives.

Priorities:

- **P0**: blocks testing or can break the experience.
- **P1**: next visible delivery.
- **P2**: large roadmap feature.
- **P3**: extra or technical debt.

Open spikes and unanswered questions are tracked in
[`RESEARCH.md`](RESEARCH.md). The launcher-specific audit is in
[`LAUNCHER_AUDIT.md`](LAUNCHER_AUDIT.md).

Sizes: **S** / **M** / **L** / **XL**.

## 100% parity plan (current block: Phase 6D + 7A landed)

The exhaustive audit is in [AUDIT_100.md](AUDIT_100.md),
[UI_BEHAVIOUR_SPEC.md](UI_BEHAVIOUR_SPEC.md),
[PARITY_GAPS.md](PARITY_GAPS.md), [PORT_PLAN_100.md](PORT_PLAN_100.md)
and [LEGACY_REMOVAL.md](LEGACY_REMOVAL.md). The official surface is the
classic `LibraryScreen` frame plus the one-screen console adaptation, see
[AUDIT_100.md](AUDIT_100.md) S1. Phase 1 (RGBA tool atlas, panel cache,
pre-rendered TOOLS cards), Phase 2A (full header with ADD, ADD GAMES,
16-row game menu, A/B/X/Y legend, white last-played row, badges, long-press,
fling), Phase 2B (one-screen media page on X) and the Phase 3 launcher pieces
(SORT BY selector, Search dialog/strip with live accent-insensitive filtering,
offline DocsReader, exact pills/focus, blocked notices) are built in
`dist/PokeDaisy-NX-android-classic-7a.nro` (SHA-256
`79F82FD5AACCF6B3D53A6C356E2140D064B7A10C2AD891EC1FAEF040E380DE04`).
Phase 6D adds live ITEMS USE/GIVE, PARTY TAKE/EVOLVE, Quick-Menu and MAP
FLY/REPEL lists, PixelSmall default, FONT selection and one overlay owner.
Phase 7A links `pk_cheats`, per-CRC `.cheats`, the master switch, ADD CODE
through `Swkbd`, and the 15 built-in GBA cheats in Companion, launcher and
the game menu. Save editor/trade/Pal Park/Transfer/Collection and hardware
validation remain open.

Order:

1. **P0 renderer/assets foundation - Phase 1 landed**: RGBA tool atlas, panel
   cache, pre-rendered TOOLS cards. Still open: glyph atlas, dirty-rect upload
   telemetry and window-texture residency.
2. **P0 classic GAMES - Phase 2A/2B landed**: frame/header/rail/pills/cards/
   badges and touch/fling/long-press/focus; the X media page with facts and
   auto-scrolling story is live. Remaining: screen-by-screen shadow geometry.
3. **P1 launcher secondary UI - mostly landed**: SORT BY, Search dialog/strip,
   Add menu, offline DocsReader, 16-row game menu and blocked notices. Still
   open: full game subdialogs (INFO/RENAME/cover/load), TOOLS pages/backends.
4. **P1 full SETTINGS - Phase 4 landed**: all 28 screens/rows, HOME search and
   group tabs, footer, real FOLDERS/BACKUPS/HIDDEN/COVER data and DocsReader.
   Open: wiring the remaining row actions/backends.
5. **P1 Companion - Phase 5/6B landed**: Android shell, dynamic tab bar/MORE,
   all 10 tabs, 15 settings pages and native tab bodies. Open: item/field
   bridges, full dex/map/battle detail and hardware validation.
6. **P1 Quick Menu/HUD/touch - Phase 6 landed**: RING/GRID + 15 actions,
   native HUD/status bar and D-pad/A/B touch pad. Open: MOVE_ADVICE/battle
   panels, OFF/GAME/COMPANION status selector, touch presets/editor.
7. **P2 backends**: cheats, save editor/trade/Pal Park/Transfer/Collection,
   Link Play, achievements, DS, co-op, ROM patch/import, shaders/overlays,
   themes/fonts/language, setup, media/network.
8. **P2 legacy removal** per LEGACY_REMOVAL.md.
9. **P0 hardware/performance** after each visual milestone.

Blocking decisions:

- Decided: classic LibraryScreen frame + LauncherScreen.kt console controls on
  one screen. X media page is an approved one-screen adaptation.
- Decided: ADD/covers/RA/ScreenScraper/updater/shortcuts keep their Android
  rows and a clean blocked state; the manual is an offline generated copy.
- DS, co-op transport and network services are XL backends; the visual UI
  still lands first.


---

## P0 - Stabilization and native Switch

- [ ] **Test the current NRO on hardware** Â· S Â· no dependencies
  - Follow [`HARDWARE_TEST.md`](HARDWARE_TEST.md).
  - Record: boot, exit, `clkrst`, touch, audio, saves, Companion, Quick Menu,
    HUD.
  - Do not change code until the real failures are known.

- [x] **Fix the `Swkbd` prompt** Â· S Â· details in
  [`NATIVE_SWITCH.md`](NATIVE_SWITCH.md) â€” **implemented; hardware test pending**
  - `swkbdConfigMakePresetDefault()` after `swkbdCreate()`.
  - `swkbdConfigSetGuideText()` so "SEARCH GAMES" / "RENAME GAME" is visible;
    `HeaderText` does not show with `stringLenMax > 32`.
  - `swkbdConfigSetInitialCursorPos(1)`,
    `swkbdConfigSetBlurBackground(1)`.
  - Clear `out[0]`, log `Result`, treat cancellation as "do not change".
  - For rename: cap to a safe filename length (not 199 bytes).
  - References: `fulldex/frontend/switch_platform.cpp` (`Keyboard`),
    `mkxp-zSwitchPort/switch/switch_swkbd.cpp`.

- [x] **Touch in tabletop** Â· S â€” **implemented; hardware test pending**
  - `linux/main.c` disables touch when
    `appletGetOperationMode() != AppletOperationMode_Handheld`.
  - It must allow `Handheld` and `Tabletop`, and disable only `Console` (dock).
  - Reference: `emerald-3ds/switch_port/src/switch_input.c`.

- [x] **Verify exit and lifecycle** Â· S â€” **code implemented; hardware test
  pending**
  - `__nx_applet_exit_mode = 1` is not defined; the Emerald port uses it so an
    NRO in title takeover exits without the Horizon error. Verify and add if
    needed.
  - Explicit `appletMainLoop()` in `events()` (even if SDL already calls it
    somewhere); if it returns false, set `running = 0`.
  - Focus: `windowAway`/`pauseAway` or an `appletGetFocusState()` flag to pause
    emulation/audio when going to HOME.
  - References: `emerald-3ds/switch_port/src/switch_lifecycle.c`,
    `mkxp-zSwitchPort/docs/SWITCH.md`.

- [ ] **Decide on the EMC memory boost** Â· S
  - Today only CPU 1785 MHz. Fulldex raises EMC to 1600 MHz during
    fast-forward; Emerald NX only touches CPU.
  - Measure before leaving it always on: heat, battery, and real mGBA gain.

- [x] **Clean up checklist and stale comments** Â· S
  - `switch/ANDROID_LAUNCHER_CHECKLIST.md` was reduced to a pointer; its
    duplicate checklist is now in this directory.
  - `switch/ui/launcher_ui.c/.h` was removed: the launcher now reuses
    `linux/library.c`, so its stale comments and icons are gone.

### Standardization audit (5A implementation)

Full report: [`STANDARDIZATION.md`](STANDARDIZATION.md).

- [x] **One renderer/presenter** Â· L
  - `ui_kit` has an alpha-aware ARGB surface and one full-screen presenter.
  - `pause_ui` and `companion_ui` migrated; key-color layers and per-screen
    textures removed.
- [x] **Launcher presenter** Â· M
  - `launcher_ui` was removed. The launcher presents the existing
    `library.c` classic page and its `library_draw_top` overlay, so there is no
    second key-color path or duplicate icon set.
  - Its 640x360 design grid is scaled whole (2x/3x); the native `ui_kit`
    presenter remains for pause and the Companion.
- [x] **Pointer/drag router** Â· L
  - `switch/ui/input.c/.h` normalizes pointer, drag, wheel and buttons into one
    `ui_event` with `consumed`.
  - Drag scrolling added to launcher, pause, PARTY LEARN and SETTINGS.
- [ ] **Full focus router** Â· M
  - Controller focus/selection is still per-screen; unify it with the event
    router when the remaining tabs become native.
- [x] **Touch parity gaps** Â· M
  - The native surfaces that exist now accept HID touch; every Android-touch
    surface must stay that way as tabs are added.
- [ ] **One path/save service** Â· M
  - `roms/`, `saves/`, `states/`, `covers/`, backups, `host.ini`, core
    `settings.ini`, game settings.
- [x] **One settings volume/mute** Â· M
  - GAME VOLUME and MUTE now live in `pd_settings` and drive the host audio.
  - `PD_ACTION_SETTINGS_CHANGED` and `pd_core_settings_apply` still coexist;
    unify the action path in the next pass.
- [x] **Safe party swap** Â· M
  - The Companion freezes emulation while open; swaps run on a stopped core,
    refresh the snapshot and roll back on a failed read-back.
- [ ] **Overlay owner** Â· M
  - One manager for `nativePause`, `nativeOverlay`, pause and companion.
  - Retire the legacy 320x240 host menu when native pages cover it.
- [x] **At most one build per successful turn** Â· S
  - Zero builds when no C/C++ changed; failed builds may be retried until the
    final artifact is clean.

### Pre-4C audit (done)

- [x] Removed the obsolete `switch/spikes/ui_kit` prototype (source, fonts, and
  build outputs).
- [x] Removed `draw_divider`, `lastSelected`, `ui_kit_dim`, and `ui_kit_panel`.
- [x] Fixed the stale launcher header comment and `headerSel` comment.
- [x] Inventoried Android-only features and added them to
  [`ANDROID_PARITY.md`](ANDROID_PARITY.md) and this file.
- [x] Revoked the no-rail launcher decision; Android's landscape
  `GAMES / TOOLS / SETTINGS` rail is now required in Launcher 1B.
- [x] Recompiled after the cleanup: 0 undefined symbols.
- [ ] Hardware validation of the cleanup build is pending
  (`PokeDaisy-NX-pre4c-audit.nro` or the protected 4B NRO).

---

## P1 - Launcher: missing features

### Launcher 1B - visual parity + media page

Full detail and references: [`LAUNCHER_UI.md`](LAUNCHER_UI.md) and
[`ANDROID_PARITY.md`](ANDROID_PARITY.md). The launcher is now
`linux/library_android.c`, a literal translation of the Android composables;
`linux/library.c` remains data/actions. The media page is still missing.

- [x] **LibraryFrame + LibraryNav**: vertical rail GAMES / TOOLS / SETTINGS, `NAV_RAIL_ITEM=76.dp`, `NAV_ICON=36`, open white block.
- [x] **Header actions**: SORT, SEARCH, VIEW, REFRESH, HELP; ADD omitted (no Horizon picker). Icons come from the ImageVector paths.
- [x] **OptionTitleWindow / OptionListWindow**: exact layers, fills, radius and padding; 3-copy GbaText shadow.
- [x] **QuickViewPills, LibraryRomRow/Tile, CategoryArt, ButtonLegend**.
- [x] **DaisyBackdrop**: page, three radial blobs, dot grid, six petals.
- [x] **GbaTextMetrics** at native 720p/1080p with Pixel Operator.
- [ ] Animated `DaisyBackdrop` (blobs, dots, petals/logo) Â· M
- [ ] PixelSmall as default; PixelOperator optional; Atkinson for reading only Â· S
- [ ] Three-copy text shadow and 1.25/1.0 metrics Â· S
- [ ] Exact pixel frames: `LibraryCard`, `OptionTitleWindow`,
  `OptionListWindow`, pills Â· M
- [ ] NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED badges Â· M
- [ ] Sort: DATE ADDED as well as NAME / LAST PLAYED Â· S
- [ ] 3DS pill only when the 3DS core exists Â· S
- [x] ToolsPage view: all eight generated cards, adaptive columns, gaps,
  fixed height, focus/touch/scroll.
- [ ] TOOLS actions: PATCH A ROM, LINK PLAY, SAVE EDITOR, TRADE SAVES,
  PAL PARK, POKé TRANSFER and COLLECTION need their Switch backends; SPRITE
  PACK is omitted as an Android asset tool. The cards are present but do
  nothing until a backend is wired.
- [x] SETTINGS page for the real rows (DARK MODE, THEME, ASPECT, LCD FILTER,
  FF SPEED, REWIND, DS ENGINE, SAVES FOLDER, CONTINUE ON OPEN, PAUSE IN
  BACKGROUND, A/B BUTTONS, KEYBOARD, HOTKEYS, CONTROLLER, BUTTON COLORS,
  HIDDEN GAMES, VERSION row).
- [ ] SETTINGS subpages with an Android-only backend: SPEED, DISPLAY, SHADERS,
  FIELD_HUD, QUICK_MENU, TOUCH, OVERLAYS, FOLDERS, ROMS_FOLDERS, SAVE_SEARCH,
  STATES_FOLDER, BACKUPS, COVER_ART, SCREENSCRAPER, ACHIEVEMENTS, CHEATS,
  CHEAT_ADD, LICENSES, HELP, COOP_*. Hidden until the backend exists.
- [ ] Media page with `X`: fanart/screenshot, logo, box art, capture/video,
  facts, story with auto-scroll Â· L
- [ ] Crossfade, list â†” media swap, media loading Â· M
- [ ] Local media first; ScreenScraper later, optional Â· L
- [ ] Android two-column game menu with icons and all real actions Â· M
- [ ] Drag scrolling with momentum Â· M
- [ ] Click sounds / haptics where Horizon supports them Â· S Â· optional

### SET COVER and the rest of the launcher

- [ ] **SET COVER** Â· M Â· depends on P0
  - Dedicated folder: `sdmc:/switch/pokedaisy/covers/`.
  - Custom visual picker; there is no system file dialog on Horizon.
  - Read PNG and JPG. Today `linux/cover_png.c` only handles PNG; add
    `stb_image` or a JPEG decoder.
  - New backend in `linux/library.c/.h`: `library_native_cover_count`,
    `library_native_cover_name`, `library_native_set_cover`,
    `library_native_reset_cover`.
  - Persist the choice per ROM (pair file, like `fulldex-art.txt`).
  - Logic reference: `fulldex/frontend/launcher.h` (`LoadArt`,
    `LoadSquareArt`, `ImportArt`, `ApplyArt`) and `switch_platform.cpp`
    (`artwork/` list).
  - UI: `switch/ui/` with TTF/Glass; do not copy Fulldex's UI.

- [ ] **RESET COVER** Â· S Â· depends on SET COVER
  - Return to the automatic cover or the category card.
  - Confirmation and list refresh.

- [ ] **CHEATS in the launcher** Â· M
  - Engine already exists: `app/src/main/cpp/pk_cheats.c`.
  - Missing: load the game's `.cheats` file (by CRC), master switch, list,
    toggle, persistence.
  - Reuse from Fulldex: `frontend/cheats.h` (loader, folders, search,
    `OnFile`) and `frontend/gba_cheats.h` (15 built-in GBA cheats and notes).
  - PokeDaisy UI; do not show CHEATS until the backend is connected.

- [ ] **Gen 3 SAVE EDITOR in the launcher** Â· L
  - Engine: `3ds/core/pd_save.c` and `pd_save.h`.
  - Flow: `3ds/core/pd_library_saves.c` (pages, pickers, confirmations,
    trade).
  - Native UI: POKÃ©MON / BAG / TRAINER, boxes, summary, stats, moves.
  - File backend in `linux/library.c`; backup before writing.

- [ ] **Gen 3 TRADE SAVES** Â· M Â· depends on SAVE EDITOR
  - Engine: `pd_trade`, `pd_trade_back`, `pd_trade_blocker`,
    `pd_trade_evolution`.
  - Two saves, game rules, evolution on arrival, backup and rollback.
  - PokeDaisy UI; reuse messages/rules from `pd_library_saves.c`.

- [ ] **Gen 4/5 TRADE SAVES and Hub** Â· XL Â· depends on PKSM-Core
  - See [`REUSE.md`](REUSE.md).
  - Fulldex `PokemonHub` + `HubLink`; PokeDaisy UI.
  - Includes save-to-save trade, offer/gift, and local Wi-Fi/relay.

- [ ] **PAL PARK / POKÃ‰ TRANSFER** Â· XL Â· depends on PKSM-Core
  - Engine: Fulldex `PokemonHub::CanMove` / `Move` / `transfer`.
  - Rules: forward only; valid species/form/move/ability/item/ball; losses
    ("FORGETS SURF (HM)").
  - A "move between games" UI, not one screen per generation.

- [ ] **Local LINK PLAY** Â· XL
  - Engine: `app/src/main/cpp/pk_link.c` (mGBA lockstep, 2â€“4 GBA games).
  - Needs several cores, game selection, separate saves, and a game-switch UI.
  - No Companion/EXPAND/HUD/save states while it runs, as on Android.
  - Do not confuse it with Fulldex `hub_link`: that is save trading, not a
    link cable.

- [ ] **LOAD SAVE / SAVE FOLDER** Â· M
  - No system file picker; use dedicated folders (`load/`, `saves/`) and a
    custom visual picker.
  - Only show it when the picker exists.

- [ ] **ADD TO HOME** Â· L Â· optional
  - On Switch these are NCA forwarders, not Android shortcuts.
  - Full reference: `fulldex/frontend/switch_forwarder.h/.cpp`
    (`SwitchForwarder::Install`).
  - Requires `romfs:/forwarder/main` and `.npdm` assets, 256x256 icons, and
    sigpatches.
  - Blocks nothing; leave for the end.

- [ ] **NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED
  badges** Â· M
  - The C backend does not expose those states yet; do not invent them.

- [ ] **Drag scrolling with momentum** Â· M
  - Today: tap + wheel/buttons. Add drag and momentum in list/grid and menus.

- [ ] **Animated DaisyBackdrop** Â· M
  - Today: cached static art. Add petals/blobs with `ui_anim` or a small tween.

- [ ] **Launcher media page** Â· L Â· optional
  - Fanart/screenshot, logo, box art, capture/video, facts, story with
    auto-scroll.
  - Depends on local data; ScreenScraper is optional and needs network.

- [ ] **Haptics / click sounds** Â· S Â· optional
- [ ] **Start/Menu quit and full controller focus traversal** Â· S
- **ADD games**: not applicable on Switch. There is no system picker; copy
  ROMs into `sdmc:/switch/pokedaisy/roms/`. No ADD button is added.
- [ ] **Online covers / ScreenScraper** Â· L Â· optional
  - The Switch build has no `curl`/`posix_spawn` today; local covers only.

---

## P1 - Native Companion (Phase 4)

Goal: keep `pd_ui` as the state machine and replace only the 320x240
presentation with TTF/Glass at 1280x720 / 1920x1080.

### 4A - `ui_kit` + bridge

- [x] `switch/ui/ui_kit.c/.h`: `mix`, `blend`, `put`, rounded shapes,
  circles/lines/triangles, TTF cache, `text_width/text_draw/text_fit`, dim and
  Glass panel.
- [x] The launcher reuses `linux/library.c`; `ui_kit` is used by pause and the
  Companion, not by a second launcher renderer.
- [ ] Optional: move shared primitive gaps into `ui_kit` only when the
  Companion genuinely needs them; do not create a parallel launcher skin.
- [x] `libretro/pd_core_ui.h`: state accessors, native overlay, quick items,
  state/FF/leave helpers.
- [x] `pd_ui_activate`, `pd_ui_set_tab`, `pd_ui_settings_changed`.
- [x] `nativeOverlay` in `pd_libretro.c`; `want_canvas()` keeps the game canvas,
  the core does not draw `pd_ui`, and Companion input is skipped.
- [x] Snapshot refresh while the host overlay is open.
- [x] `pd_core_quick_items` / `pd_core_quick_activate` implemented for the host
  (the core's inline Quick Menu builder remains for other frontends).
- [x] Acceptance: launcher unchanged, 0 undefined symbols, core behavior kept.
- [ ] Hardware validation of the refactor is still pending.

### 4B - Native pause menu (`L3`)

- [x] `switch/ui/pause_ui.c/.h`, centered Glass panel scaled at 720p/1080p.
- [x] `RESUME`, field actions from `pd_core_quick_items` (PC, FLY, TAKE OFF,
  FLASH, REPEL, BIKE, WILD), `SAVE STATE`, `LOAD STATE`, `FAST-FORWARD`,
  `COMPANION`, `SETTINGS`, `LEAVE GAME`.
- [x] Blocked rows dimmed with their `why`.
- [x] Native confirmations for LOAD and LEAVE.
- [x] Game input zeroed; core keeps running.
- [x] D-pad/stick, A/B, touch.
- [x] Acceptance: no pixel Quick Menu on L3; same actions; no dead rows.
- [ ] HEAL is not in the core quick list yet; it belongs to a later field-action
  pass.
- [ ] Hardware validation of the pause menu is still pending.

### 4C - Window + PARTY + SETTINGS (5A revision implemented)

> The 4C shell, PARTY and SETTINGS exist (commit `943d7989`), and the 5A
> standardization pass (alpha presenter, input/drag, safe swap, settings/volume
> unification, INFO/EXP/palette) is implemented in `dist/PokeDaisy-NX-companion-5a.nro`.
> Hardware validation is pending; 4C.1 follows.

- [x] `switch/ui/companion_ui.c/.h`: Android floating window over the game,
  0x8C dim, `SidePanel.kt` geometry (`879x634` at 720p, `1317x950` at
  1080p), title frame, X, PARTY/SETTINGS tab bar, L/R hints, landscape only.
- [x] `switch/ui/companion_party.c`: 2x3 slots with icon, nickname, level, HP,
  status and held item; summary MOVES/STATS/LEARN; SWITCH through
  `pd_core_party_swap`.
- [x] `switch/ui/companion_settings.c`: native groups GAME / FF-SPEED / SOUND /
  GAMEPLAY / SCREEN / COMPANION / APP; native pick-lists; changes saved and
  applied through `pd_core_settings_apply`.
- [x] SETTINGS rows with real backends: PLACE, MONEY, FF, FF SPEED, REWIND,
  GAME VOLUME, MUTE, WILD, AUTO-RUN, RUN INDOORS, VIEW, AUTO ZOOM, HUD,
  HUD LAYOUT/LOOK/SIZE/SHOW, FILTER, QUICK MENU, DARK MODE, THEME, BATTLE
  options, FLY STYLE/AREA/ON, TAB BAR, LANGUAGE, RESET.
- [x] D-pad/stick + A/B, touch, L/R; B/X/outside close.
- [x] `L3` pause's COMPANION and SETTINGS open this native window, not the
  320x240 core Companion.
- [x] Host bridge for FF SPEED, REWIND, LCD, GAME VOLUME and MUTE
  (`switch/ui/switch_host.h`, saved in `host.ini`).
- [ ] EVOLVE/TAKE and every Android row without a live backend must stay
  visible and show the Android blocked/notice state; do not hide or remove the
  control (new 100% rule).
- [ ] FF MODE, GAME SPEED, SCENE SPEEDS and the game patches (REUSABLE TMS,
  INSTANT TEXT, TRADE EVOS) are stored by `pd_settings` but not applied yet;
  their Android rows/pages still draw, gated with the blocked state.
- [ ] ACHIEVEMENTS and every tab without a native screen still draw the
  Android tab/page; only the action is blocked.
- [ ] Hardware validation of 4C is pending.
- [ ] Acceptance: PARTY and SETTINGS fully usable; settings persist; no empty
  tabs; Android structure, not the core's 320x240 layout.

### 4C.1 - Android Quick Menu (`L3`)

The 4B `PAUSED` list is an interim host menu, not Android's Quick Menu. This
block reconciles it.

- [ ] `switch/ui/quick_ui.c/.h`: RING and GRID, left stick aims on RING,
  D-pad steps on GRID.
- [ ] Actions from `QuickAction`: PC, HEAL, FLY, FLIGHT, FLASH, REPEL, BIKE,
  ROD, WILD, SAVE_STATE, LOAD_STATE, FF, TURBO, TOUCH_SCREEN (DS only),
  COMPANION.
- [ ] Persist the shown actions and order (`SETTINGS > QUICK MENU`).
- [ ] Blocked actions dimmed with their reason.
- [ ] `HEAL`, `ROD`, and `TURBO` appear only when their engines exist; no dead
  tiles.
- [ ] Acceptance: L3 opens Android's Quick Menu, not a second pause list.

### 4D - BAG, DEX, MAP, GUIDE

- [ ] `companion_bag.c`: pockets, rows, description, USE/GIVE;
  `pd_snapshot` + `field_items.c`.
- [ ] `companion_dex.c`: filters, list, card, types, evolutions, areas, moves;
  `pd_dex.c` / `pd_gb_dex.c`.
- [ ] `companion_map.c`: map, cursor, PLACES, FLY/TAKE OFF; `pd_map.c` /
  `pd_gb_map.c`, `fly.c`, `flight.c`.
- [ ] `companion_guide.c`: pages, rows, long text with Atkinson;
  `pd_guide.c`.
- [ ] Acceptance: each tab appears only with data; parity with `pd_ui`.

### 4E - BATTLE, STATES, BOXES, CARD, NUZLOCKE

- [ ] `companion_battle.c`: cards, moves, effectiveness,
  INFO/SUGGESTIONS, controls; `pd_ui_battle*` + `pd_binput`.
- [ ] `companion_states.c`: 10 slots + thumbnails; host states.
- [ ] `companion_boxes.c`: boxes + party, withdraw/deposit/swap;
  `pd_boxes.c`.
- [ ] `companion_card.c`, `companion_nuzlocke.c`.
- [ ] ACHIEVEMENTS hidden until an rcheevos backend exists.
- [ ] Acceptance: only tabs with a real backend.

### 4F - Native HUD and polish

- [ ] `switch/ui/hud_ui.c`: CORNERS/CORNERS 2/RAILS/DOCK,
  GLASS/WHITE GLASS/WINDOW **plus the missing GAME look**, party/minimap/
  balls/repel/buttons; `hud.c` for data/hits.
- [ ] Add the missing `MOVE_ADVICE` HUD part to the core and the native HUD.
- [ ] `switch/ui/ui_anim.c`: transitions, shoulder hints, toasts. MIT reference:
  `The-Oracles-Project-NX/launcher/ui/ui_anim.c`.
- [ ] Status bar: place, money, clock, battery, on the game or the Companion.
- [ ] Shaders: LCD, LCD PAPER, SCANLINES, CRT, grid strength, smoothing, GBA
  colours, on Companion.
- [ ] Overlays: Daisy, Bezel, imported RetroArch overlays.
- [ ] `HEAL` (PokÃ©mon Center) in the Quick Menu once the engine is ported.
- [ ] `ROD` (old/good/super) and `TURBO A` once their engines are ported.
- [ ] Acceptance: no pixel UI left in-game; no Android-only feature missing
  from [`ANDROID_PARITY.md`](ANDROID_PARITY.md) without a documented reason.

---

## P1 - Android gaps found by the pre-4C audit

These are real `app/` features that did not have a block yet. The full ledger
is [`ANDROID_PARITY.md`](ANDROID_PARITY.md).

- [ ] **Android manual / HELP pages** Â· M
  - `DocsScreen.kt`, `DocsStore.kt`, `docs/manual/*`.
  - Launcher HELP opens the relevant pages instead of a one-screen legend.
- [ ] **First-run setup** Â· M
  - `SetupFlow.kt`, `SetupScreen.kt`: folders, buttons, media, covers.
  - On Switch: fixed folders plus a short button/media check; no document
    picker.
- [ ] **Save import** Â· M
  - `SaveImportFlow.kt`: bring an existing `.sav`/`.srm` into `saves/`.
  - Custom visual picker; backup before replacing.
- [ ] **BPS ROM patcher** Â· L
  - `BpsPatch.kt`, `RomPatcher.kt`, `RomPatchFlow.kt`.
  - Needs a native patcher and the ToolsPage entry.
- [ ] **ROM archives (ZIP / 7z)** Â· L
  - `RomArchive.kt`; extract into `roms/` with a visual picker.
- [ ] **Launcher language** Â· M
  - Android `L10n` and `TrLibrary`; the core already has `pd_language`.
- [ ] **Click sounds / haptics** Â· S Â· optional
  - `ClickSound.kt`, `TouchHaptics.kt`; only where Horizon exposes them.
- [ ] **3DS library pill and core** Â· XL
  - `RomCategory.N3DS`, `n3ds/`; only when a 3DS core exists.

---

## P2 - Large engines

- [ ] **melonDS for `.nds`** Â· XL
  - Separate core, JIT/fastmem, deko3D/GPU, audio, DS touch.
  - Today `switch/PORT.md` says DSperate is not linked and the README does not
    advertise DS.
  - Do not start DS CHEATS until the DS core exists.

- [ ] **PKSM-Core in the Switch build** Â· XL
  - C++20, GPL-3.0, `std::filesystem`, embedded data.
  - Fulldex builds it with `SSR_POKEMON_HUB=ON`; use its CMake as reference.
  - Enables TRADE SAVES, PAL PARK, POKÃ‰ TRANSFER, and the Gen 4/5 SAVE EDITOR.

- [ ] **Online CO-OP LINK** Â· XL Â· currently out
  - C gameplay already exists (`pk_coop*.c`); the Kotlin transport does not.
  - `hub_link.cpp` is a socket/relay reference, not playable co-op.

- [ ] **Gen 4/5 SAVE EDITOR** Â· XL Â· depends on PKSM-Core
  - `pksm::Sav` has money, bag, boxes, party, dex, trainer.
  - PokeDaisy UI; do not reuse Fulldex's UI.

- [ ] **MAKEOVER: PLAYER LOOK, RIVAL LOOK, TEXT LOOK, FOLLOWER, RIDE ON, DAY AND NIGHT** Â· XL Â· optional
  - Android `PlayerLook.kt`, `RideOn.kt`, `DayNight.kt`, `TextLook.kt`,
    `pk_wide.c` follower.
  - Cross-ROM sprite patches and a palette-tint/follower engine are not ported.
  - `FLY ON`, `FLY STYLE`, and `FLIGHT AREA` already exist in the core.
- [ ] **Android game options: HM FREE, EXP SHARE, LEVEL CAP, SHINY ODDS** Â· L
  - `GameOptions.kt`, `HmFree.kt`, `ExpShare.kt`, `LevelCap.kt`,
    `ShinyOdds.kt`.
  - Missing C engines; do not show the rows until they exist.
- [ ] **WIDE look-around, TWEAKS, LIGHT COMPANION** Â· M
  - Right-stick camera (`WideCamera.kt`), companion motion tweaks
    (`Tweaks.kt`), and the reduced-animation mode (`LightCompanion.kt`).
- [ ] **Memory Link / combined PokÃ©dex** Â· M/L Â· optional
  - `fulldex/frontend/memory_link.h`, `dex_page.h`.
  - Useful for Fulldex parity, not blocking PokeDaisy.

---

## P3 - Technical debt and documentation

- [ ] Merge `switch/ANDROID_LAUNCHER_CHECKLIST.md` into this directory (avoid
  duplicates).
- [ ] Update `switch/PORT.md` when the native Companion and SET COVER land.
- [ ] Add Fulldex/PKSM-Core/stb_image/Oracles notices if their code is reused.
- [ ] Host tests for the `pd_core_ui` bridge and the cover picker.
- [ ] 720p/1080p screenshots for the docs.
- [ ] Measure NRO size before/after PKSM-Core.
- [ ] Review `switch/package.py` to include an empty `covers/` folder and
  README for the data folders.

---

## Open decisions

1. **Companion first or SET COVER/CHEATS first?**
   - Current order: finish P0 hardware validation, then 4C â†’ 4D-4F, then
     Launcher 1B and SET COVER/CHEATS. The parity rule makes the launcher rail
     a required correction, but it does not block 4C.
2. **PKSM-Core for Gen 4/5 or port the Kotlin logic?**
   - Recommended: PKSM-Core; it already builds on Switch in Fulldex and avoids
     duplicating rules.
3. **Does ADD TO HOME go in?**
   - It is possible on Switch, but needs forwarders/sigpatches. Keep optional.
4. **EMC 1600 always on or only during FF?**
   - Measure; Fulldex uses it only during fast-forward.
5. **Full screen or floating window for the Companion?**
   - Approved: floating window using the `SidePanel.kt` geometry. The Android
     side-panel option is a later alternative, not the 4C target.
6. **Launcher rail or no rail?**
   - **Resolved by the parity rule: rail.** Android landscape has
     `GAMES / TOOLS / SETTINGS`; Launcher 1B must reproduce it.
7. **Is the 4B `PAUSED` list the final Quick Menu?**
   - **No.** It is an interim host menu. 4C.1 replaces it with Android's
     RING/GRID Quick Menu.
