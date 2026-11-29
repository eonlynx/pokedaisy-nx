# Done

History of what is already in the tree and in the NROs. "Done" means built and
audited on the host; **it does not** mean tested on hardware.

## Launcher 100% - Phase 1 + Phase 2A

Official surface: classic `LibraryScreen` frame plus the `LauncherScreen.kt`
console experience on one Switch screen (A/B/X/Y legend, B menu, X media page,
white last-played row). Recorded in [`AUDIT_100.md`](AUDIT_100.md) S1.

- [x] Generated RGBA tool atlas: `TOOL_*_RGBA[1024]` in
  `linux/tool_icons.h`, emitted by `3ds/tools/gen_tool_icons.py`; Material
  Home added to `gen_library_icons.py`; `gen_ui_atlas.py` regenerates both.
- [x] `panel_get`/`surface_blit` panel cache for `OptionTitleWindow` and
  `OptionListWindow` (theme, size and fill keyed).
- [x] `tool_cache_build`: all 8 TOOLS cards pre-rendered normal/focused at the
  live column width; cursor moves blit and never redraw text/frames.
- [x] Header is the full Android six: SORT, SEARCH, VIEW, ADD, REFRESH, HELP.
- [x] `ADD GAMES` menu with ROM file/folder, manage folders, patch and cancel;
  backend-less rows show a clean notice.
- [x] Full 16-row game menu including `RESET COVER`, `DEFAULT SAVE FOLDER` and
  `ADD TO HOME`; unsupported rows stay visible, muted and skipped.
- [x] A/B/X/Y `ButtonLegend`; B opens the game menu, Y opens settings, X shows
  the pending media-page notice.
- [x] White last-played row, NEW/support badges, `isNew`/`support` in the
  native game view.
- [x] Touch: tap, 500 ms long-press menu, drag and fling inertia on GAMES,
  TOOLS, SETTINGS and HELP.
- [x] Build: `dist/PokeDaisy-NX-android-classic-1.nro`, 15,236,480 bytes,
  SHA-256 `6156C45A41BB680E427F7B332DFD3388FD9EDF8F47360AD7829B53ED52A93787`,
  0 undefined symbols; GB/GBC/GBA core untouched.
  The first Phase 1 artifact (`81F8...`) was rejected before delivery because
  the cached surfaces left uninitialized rounded corners; the cache now zeroes
  its buffer and the blit preserves the background at transparent corners.
- [x] Commit `7abfc2e3`: launcher surface, RGBA atlas, panel/tool caches,
  Phase 2A controls and the planning docs.
- [ ] Phase 2B: media page, Search dialog/strip, exact window/shadow/pill
  geometry, full blocked-state copy and hardware validation.

## Launcher 100% - Phase 2B + Phase 3

- [x] One-screen `LauncherMediaPage` on `X`: cover/fanart backdrop cropped to
  fill with the Android `0x66 -> 0xB3 -> 0xE6` black gradient, box art, title
  window, 3:2 framed screen, `FactsWindow`, story with the 3000 ms / 40 ms per
  pixel auto-scroll, and `A PLAY / X LIST / B BACK`. Optional
  `media/<rom>/info.json` facts are read when present; the library cover is the
  image source because this NRO has no ScreenScraper fetcher.
- [x] Touch on the media page: legend buttons, story drag/fling, D-pad/stick
  left/right changes game, A plays, X/B returns.
- [x] `SORT BY` OptionSelector: NAME / LAST PLAYED / DATE ADDED / CANCEL, white
  row, red marker, dividers, 480 dp cap, `0xE6` scrim.
- [x] `SEARCH` dialog (field, CLEAR, DONE) and strip; `Swkbd` opens from the
  field; live filter over title/file, all words, case and accents ignored.
- [x] `DocsReader` in HELP: `3ds/tools/gen_manual.py` turns the real
  `docs/manual/` into `linux/manual_docs.h` (33 pages, 4 sections, 2411
  blocks); contents, PREVIOUS/NEXT, history stack, Atkinson reading text,
  scaled body text and touch/inertia scroll.
- [x] Quick view pills: exact 2u diagonal stripe pattern clipped to the pill,
  category shadow frame, open/idle text colours and 4 dp focus ring.
- [x] `GbaText` verified as three offset shadow copies at the whole font
  pixel; `gbaFocusRing` now 4 dp.
- [x] Disabled game-menu rows show a clean "not available on Switch yet"
  notice on tap; `ADD GAMES` rows show their real labels and blocked notices.
- [x] Build: `dist/PokeDaisy-NX-android-classic-2.nro`, 15,682,944 bytes,
  SHA-256 `02161206952BEA0C080682123A5A332E69219279868428471129AC1D35E6818C`,
  0 undefined symbols. `PokeDaisy-NX-android-classic-1.nro` (`6156C45A...`)
  and every protected NRO are untouched.
- [x] Commit `678b606e`: media page, live search, SORT selector, offline
  DocsReader, pill/focus polish and the planning docs.
- [ ] Hardware validation of this NRO; full game subdialogs, ScreenScraper
  fetcher/online docs refresh and the remaining TOOLS/SETTINGS backends.

## Launcher 100% - Phase 4 (SETTINGS + game subdialogs)

- [x] All 28 Android `Screen` values in `library_android.c`: HOME, SPEED,
  DISPLAY, HOTKEYS, CONTROLS, SHADERS, FIELD_HUD, QUICK_MENU, TOUCH, OVERLAYS,
  FOLDERS, ROMS_FOLDERS, SAVES_FOLDER, SAVE_SEARCH, STATES_FOLDER, BACKUPS,
  COVER_ART, SCREENSCRAPER, HIDDEN, ACHIEVEMENTS, CHEATS, CHEAT_ADD, LICENSES,
  HELP, COOP_PAIR, COOP_JOIN, COOP_PARTNERS, COOP_RELAY.
- [x] HOME: DESCRIPTIONS and GROUP TABS rows, the eight Android groups and
  ~60 rows, own search field (group tabs hidden while filtering), group tabs,
  AboutFooter, D-pad/touch, drag/fling.
- [x] Real Switch data: FOLDERS paths, BACKUPS list/restore, HIDDEN list/
  unhide/SHOW ALL, COVER ART `covers/*.png` apply/reset; HELP opens DocsReader.
- [x] Blocked rows keep their Android structure/labels and show a clean notice.
- [x] Game menu subdialogs: INFO (file/format/support/last played/save/path and
  optional media facts), RENAME with `Swkbd`, SET/REPLACE COVER opens the
  covers selector, RESET COVER, RESTORE BACKUP.
- [x] Fast rendering kept: settings rows, windows and footer use the existing
  panel cache/atlas; no per-frame text layout for the static chrome.
- [x] Build: `dist/PokeDaisy-NX-android-classic-3.nro`, 15,707,520 bytes,
  SHA-256 `1FBFA0D1C27A694C13767A2A250C6250A4A6722D8B38A48BFE7B99854620BF9C`,
  0 undefined symbols. Protected NROs untouched (`classic-2` stays `02161206...`).
- [x] Commit `dea9c1fe`: Phase 4 settings screens, game subdialogs and UTF-8
  planning docs.
- [ ] Backends for SPEED/DISPLAY/HOTKEYS/CONTROLS/SHADERS/HUD/QUICK_MENU/TOUCH/
  OVERLAYS/ScreenScraper/RA/CHEATS/CO-OP and hardware validation.



## Companion - Phase 5 (shell, 10 tabs, 15 settings pages)

- [x] Android SidePanel window geometry: 879x634 at 720p, 1317x950 at 1080p,
  real alpha, dim 0x8C, L/R chips, close, gear and dynamic bar.
- [x] Dynamic tabs: PARTY, DEX, MAP, ITEMS, BOXES, GUIDE, NUZLOCKE, CARD,
  STATES, ACHIEVEMENTS; max 5 configured tabs + MORE + gear; BATTLE takes a
  slot while `snapshot->inBattle`; L/R and HID touch; MORE lists all 10.
- [x] PARTY native: 6 slots, MOVES/STATS/LEARN/INFO summary, EXP bar and safe
  SWITCH; SETTINGS native with the 15 Android pages.
- [x] Other tabs render real `pd_ui`/`pd_snapshot` content (DEX, MAP, BAG,
  BOXES, GUIDE, NUZLOCKE, CARD, STATES, BATTLE) inside the Android shell;
  ACHIEVEMENTS shows the clean blocked state.
- [x] Companion SETTINGS: HOME hub + TAB BAR, GAME BUTTONS, HOTKEYS, SHADERS,
  HUD, QUICK MENU, TOUCH CONTROLS, SPEED, DISPLAY, CHEATS, ADD CODE, TWEAKS,
  PARTNERS, HELP; real `pd_settings` toggles/steps, N/A for unconnected rows.
- [x] Build: `dist/PokeDaisy-NX-android-classic-4.nro`, 15,715,712 bytes,
  SHA-256 `AD9F24567824DA44378A8FE10F6A7D15FF44AFCD645CBFEF0A556AF048F4974C`,
  0 undefined symbols. Protected NROs untouched (`classic-3` stays `1FBFA0D1...`).
- [x] Commit `86963d09`: Phase 5 Companion shell, tabs and settings pages.
- [ ] Host action bridge for bag USE/GIVE, item toasts/tips/popups, Quick Menu
  RING/GRID, HUD/status bar/touch editor and hardware validation.

## In-game - Phase 6 (Quick Menu, HUD, status bar, touch pad)

- [x] Quick Menu replaces the provisional pause list: RING/GRID, 55% dim,
  the 15 Android actions in `QuickMenu.kt` order, blocked reasons, FLY/REPEL/
  HEAL submenus, touch tiles/outside-close, D-pad/A/B.
- [x] Native HUD overlay at window resolution (`hud_ui.c`, no 256x192
  upscale): 8 parts, 4 layouts, 4 looks, 3 sizes, map/bag/wild/summary popups
  and touch targets.
- [x] Native status bar: game/place/money/clock and real Switch battery via
  `psmGetBatteryChargePercentage`.
- [x] Native touch pad (D-pad/A/B) over the game, injecting RETRO joypad bits
  into the core input; no more duplicate core HUD while the native HUD is on.
- [x] Build: `dist/PokeDaisy-NX-android-classic-5.nro`, 15,728,000 bytes,
  SHA-256 `B720A43ECE8BAE56F3BC4748C6196B7D6C07DC6F4619BEC22FA37B20A142DE4E`,
  0 undefined symbols. Protected NROs untouched (`classic-4` stays `AD9F2456...`).
- [x] Commit `36b9e44d`: Phase 6 Quick Menu/HUD/status bar/touch pad.
- [ ] Full MOVE_ADVICE/battle HUD panels, status-bar OFF/GAME/COMPANION,
  performance overlay and touch-controls preset/editor; hardware validation.

## Companion - Phase 6B (native tabs, zero 320x240 rescale)

- [x] `companion_tabs.c` draws ITEMS, DEX, MAP, GUIDE, BATTLE, BOXES, CARD,
  STATES and NUZLOCKE natively with `ui_kit` at the window's resolution.
- [x] ITEMS: pockets, item list/counts, description and USE/GIVE buttons.
- [x] DEX: ALL/SEEN/CAUGHT filters, species list and type/status detail.
- [x] MAP: place, native map panel/cursor, PLACES/FLY/TAKE OFF.
- [x] GUIDE: native page/section/entry text (Atkinson reading font).
- [x] BATTLE: battler cards, HP, types and moves; INFO/SUGGESTIONS buttons.
- [x] BOXES, CARD, STATES (10 slots/thumbs) and NUZLOCKE native views.
- [x] Status Bar selector OFF/GAME/COMPANION and FPS/frame overlay.
- [x] Build: `dist/PokeDaisy-NX-android-classic-6.nro`, 15,744,384 bytes,
  SHA-256 `B1F0ECE5ECD88431955D2BCB40E88E916EC320655FDC34DC41CD8C7B7E83DCFE`,
  0 undefined symbols. Protected NROs untouched (`classic-5` stays `B720A43E...`).
- [x] Commit `89e5a633`: Phase 6B native Companion tabs.
- [ ] Full evolution/area/move dex detail, native map art/places, GUIDE
  scrolling, battle effectivity/suggestions, USE/GIVE field bridge, NUZ edit
  popups and hardware validation.

## In-game - Phase 6C (live bridges and S/M polish)

- [x] DEX native detail now shows evolutions and level moves from
  `pd_dex.c`; species/type/seen-caught remain.
- [x] MAP draws the real `pd_map_art` page and player tile natively, with
  PLACES/FLY/TAKE OFF buttons.
- [x] BATTLE native tab shows type effectiveness per move; the native HUD has
  a MOVE ADVICE panel using the same chart.
- [x] TURBO A latches A into the core input from the Quick Menu.
- [x] Touch pad rows `PAD SIZE` and `PAD OPACITY` added to Companion SETTINGS.
- [x] Status Bar OFF/GAME/COMPANION and FPS/frame overlay retained.
- [x] Build: `dist/PokeDaisy-NX-android-classic-6c.nro`, 15,744,384 bytes,
  SHA-256 `19323B725BD3D0D8D5BC5452236CCD17F6890B0B30DBD36ED79A250D717059FE`,
  0 undefined symbols. Protected NROs untouched (`classic-6` stays `B1F0ECE5...`).
- [x] Commit `b3157ca9`: Phase 6C live bridges and S/M polish.
- [ ] ITEMS USE/GIVE field action, PARTY EVOLVE/TAKE memory bridge, real
  Quick-Menu FLY/REPEL lists, capture-area lists, full battle suggestions and
  the unified overlay manager remain open.

## In-game - Phase 6D + 7A (live bridges and CHEATS)

- [x] ITEMS `USE` / `GIVE` call `pd_items.c` through a native party picker;
  verdicts, move picks and Android outcome text are shown.
- [x] PARTY `TAKE` removes the held item; `EVOLVE` runs the configured trade
  evolution (`tradeEvoTarget`/`Scene`/`Return`/`Lock`, CRC-checked).
- [x] Quick Menu `FLY` lists real destinations and flies there; `REPEL` lists
  the bag's kinds and uses the chosen one. MAP `FLY`/`TAKE OFF` use the same
  core bridges.
- [x] PixelSmall is the default UI font; launcher and Companion `FONT` rows
  switch to PixelOperator; Atkinson stays for DocsReader/GUIDE.
- [x] One host overlay owner (`SYNC_OVERLAY`) replaces competing
  `nativePause`/`nativeOverlay` writes.
- [x] `pk_cheats.c` is linked. Per-CRC files live at
  `sdmc:/switch/pokedaisy/cheats/<crc>.cheats`; the master switch is persisted
  in `master.ini` and mirrored to settings.
- [x] Companion SETTINGS > CHEATS/ADD CODE, launcher SETTINGS > CHEATS/ADD CODE
  and the game menu's CHEATS row are live; ADD CODE uses `Swkbd`.
- [x] The 15 built-in GBA cheats (walls, money, candies, balls, shiny, catch,
  HP, PP, EXP, no wild, eggs, badges, TMs, dex, fly) are ported to C and keyed
  to Emerald/FireRed/LeafGreen/Ultra Violet code revisions; code patches are
  restored when switched off.
- [x] Build: `dist/PokeDaisy-NX-android-classic-7a.nro`, 15,797,632 bytes,
  SHA-256 `B454D50ECFD72B7210B4AA30B39225C72513E572E4EC1118FEB49DC12D6C5250`,
  0 undefined symbols. Protected NROs untouched, including `classic-6c`
  `19323B72...`.
- [x] Commits `32517faf` (Phase 6D + 7A) and `84374840` (FLY list viewport).
- [ ] Hardware validation and the remaining save-editor/PKSM back ends.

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

## Launcher literal translation (`linux/library_android.c`)

> `switch/ui/launcher_ui.c/.h` is gone. The launcher is now a C translation of
> the real Android composables, not a second skin: `LibraryFrame`,
> `LibraryNav`, `OptionTitleWindow`, `OptionListWindow`, `QuickViewPills`,
> `LibraryRomRow/Tile`, `CategoryArt`, `ButtonLegend`, `DaisyBackdrop`,
> `GbaText` and `GbaTextMetrics`. Data/actions stay in `linux/library.c`.

- [x] `LibraryFrame` + `LibraryNav`: vertical `GAMES / TOOLS / SETTINGS` rail,
  `NAV_RAIL_ITEM=76.dp`, `NAV_ICON=36`, docked frame (only the side facing the
  page), open white block, icons and labels centred.
- [x] `OptionTitleWindow` / `OptionListWindow`: exact `titleLayers` /
  `listLayers`, fills, radius, padding and 3-shadow `GbaText`.
- [x] `launcherHeader()`: SORT, SEARCH, VIEW, REFRESH, HELP; ADD omitted
  because Horizon has no picker.
- [x] `QuickViewPills`: exact colours, `PILL_RADIUS=5`, `7u/5u` padding,
  `star`/`clock`, counts. `LibraryProjection.shown`: ALL, FAVORITES and RECENT
  always show (even at 0); consoles/HACKS only when their count is non-zero.
- [x] `LibraryRomRow/Tile`: 56.dp cover, `OptionListWindow` card, title + path,
  favourite/save icons, PLAYING in the value colour, menu dots; grid `150.dp`
  adaptive columns.
- [x] Rail icons are generated from `LibraryTools.kt` `ToolIcons` by
  `3ds/tools/gen_tool_icons.py` into `linux/tool_icons.h` (32x32 games,
  toolbox and settings; no hand-painted matrices).
- [x] Performance: the backdrop is built once per theme (no 10 fps full-screen
  redraw), header ImageVector icons are rasterised once and cached, and the
  rail/menu no longer rebuild the background on every dirty frame.
- [x] `LibrarySearchStrip`: when a search is active, SEARCH: query + CLEAR
  appear under the header; CLEAR calls `library_native_set_search("")`.
- [x] `ButtonLegend`: exact face colours (`A D83A3A`, `B E8B020`, `Y 30A050`),
  face size, 5u/3u padding, 6u gap, centred letters and clickable entries.
- [x] `CategoryArt.kt`: 18-cell grid, diagonal stripes and 3x5 glyphs.
- [x] `DaisyBackdrop.kt`: page, three radial blobs (30 s drift), dot grid and
  six rotating logo petals; no custom `blur_h`.
- [x] Header icons rasterised from `LibraryIcons.kt` / Material path data, not
  drawn with circles/`?`.
- [x] Native TTF: Pixel Operator at `GbaTextMetrics` sizes (1.25 / 1.0,
  3-copy shadow), 1280x720 and 1920x1080.
- [x] HID touch: rail, header, pills, rows/grid, menu, drag; `Swkbd` search.
- [x] `ToolsPage`: the eight `LibraryTool` cards (PATCH A ROM, LINK PLAY,
  SAVE EDITOR, TRADE SAVES, PAL PARK, POKé TRANSFER, COLLECTION, SPRITE PACK)
  with the app's adaptive columns (`TOOL_CARD_MIN=300.dp`, 8u gaps), fixed
  card height, generated 32x32 `ToolIcons` (`patch`, `link`, `trade`, `edit`,
  `sprites`, `palPark`, `collection`, `transfer`), title/blurb and a
  focus/touch/scroll cursor. The card labels, blurbs and icons are generated
  from `LibraryActivity.kt`/`LibraryTools.kt` by
  `3ds/tools/gen_tool_icons.py`.
- [x] `SETTINGS`: a grouped `GroupedRows` page beside the rail with the app's
  look, one white cursor row and values at the right. Real rows: DARK MODE,
  THEME, ASPECT, LCD FILTER, FF SPEED, REWIND, DS ENGINE, SAVES FOLDER,
  CONTINUE ON OPEN, PAUSE IN BACKGROUND, A/B BUTTONS, KEYBOARD, HOTKEYS,
  CONTROLLER, BUTTON COLORS, HIDDEN GAMES; VERSION is a display row. The
  same backend as `settingsLookRows`/`HomeScreen` where it exists; Android-only
  rows are hidden, not dead.
- [x] Focus: the rail owns its cursor; the page cursor is drawn only while the
  page owns focus; a game is marked only while GAMES owns focus; B returns to
  GAMES; rail click opens the page and gives it the cursor.
- [x] `DaisyBackdrop` is rebuilt when THEME or DARK MODE changes.
- [x] TOOLS lag: `pixel_round_fill` now computes one inset per row and fills the span in one go (it was doing a `sqrt` per pixel for every card); `gba_text_wrap` measures once per word, not once per character.
- [x] SORT: the header opens `SORT BY` (NAME, LAST PLAYED, DATE ADDED) like `LibraryNavigationDialogs.kt`; `DATE ADDED` is backed by `added` in `DATA/library.txt`, stamped the first time the library sees a game.
- [x] Game menu: `LibraryGameMenu`'s two columns (down the first, then the second) with `romMenuItems()`'s rows and generated `LibraryIcons.kt`/Material core icons. FAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE and DELETE were live; the backend-less rows were muted/skipped in this build. The current 100% rule supersedes that: all rows stay visible and gated with the Android blocked/notice state (see `PARITY_GAPS.md`).
- [x] HELP: a full page in the library (title, back row, sections and scrolling), replacing the old three-line window. The full manual reader is still pending.
- [x] Refresh says `Refreshing library.` and then `Library refreshed: N games`, as `LibraryActivity.refreshLibrary()`/`refreshResult()` do (not `Rescanning games...`); the native notice reads the library backend's notice too.
- [x] Launcher pacing: the old `SDL_Delay(16)` after a vsync present made the menu run at half the panel rate. The loop now sleeps only the rest of a 16 ms frame, so vsync paces it at 60 Hz.
- [x] Overlay: the ARGB texture is reused while the launcher is idle; only a redrawn frame is uploaded, and the opaque launcher skips the per-pixel alpha pass. Text width is only measured when alignment/truncation needs it.
- [x] Host pages (SAVES FOLDER, HOTKEYS, KEYBOARD) draw over the launcher again: the shortest path showed only the launcher because the native branch ignored the page. A clean launcher frame is cached apart from the dimmed one, so page taps work and closing restores the page.
- [x] GAMES drag: pixel scrolling (`scroll` is now a pixel offset), 1:1 finger drag from the content area, and a touch-slop cancel so a drag on a card does not launch it. Android backs this with `LazyVerticalGrid`/`LazyColumn`.
- [x] TOOLS: the first card no longer loses its top border; the page clip started 4u below the card. The list starts at `headerGap=8u`, matching `LibraryScreen.kt` and `ToolsPage` (no top content padding).
- [x] Daisy backdrop petals: `logo_rotated` tested the alpha lane of `ui_art_at` pixels (always 0), so no petal was ever blended. It now tests the RGB pixel and keeps Android's top-left petal placement (`DaisyBackdrop.kt`).
- [x] Build: `dist/PokeDaisy-NX-launcher-classic.nro`, 15,195,520 bytes,
  `448F65CE88415D19445095469781A588DB08CF3BC58D7DD48AA2B8AFEF13180B`,
  0 undefined symbols.
- [ ] Hardware validation is pending (`[launcher] key=...` / `[launcher]
  pointer=...` logs).
- [ ] Settings/Tools are still the minimal native pages, not full
  `SettingsActivity`/`ToolsPage`; the media page belongs to the dual-screen
  launcher (`LauncherMediaPane`, ScreenScraper), which is not a Switch target.
- [ ] The game menu is functional but not yet the Android two-column menu with
  every icon.
- [ ] The Companion still has Switch-authored drawing (`companion_ui`,
  `companion_party`, `companion_settings`, `pause_ui`); it must be replaced by
  `pd_ui`/`pd_ui_party`/`pd_ui_settings` and `QuickMenu.kt` before 4C.1.

## Launcher views still to port

- **GAMES**: ported (`LibraryFrame`, rail, header, search strip, pills,
  list/grid, legend, game menu base).
- **TOOLS**: the `ToolsPage` view is ported with all eight generated cards.
  Their actions still need their Switch backends: PATCH A ROM (no C BPS
  engine), LINK PLAY (`pk_link.c` has no Switch page), SAVE EDITOR/TRADE SAVES
  (the 3DS save UI is not wired), PAL PARK/POKé TRANSFER/COLLECTION (no switch
  backend) and SPRITE PACK (Android asset tool, omitted).
- **SETTINGS**: the launcher page is ported for the real rows above. The
  Android-only pages remain hidden until their backend exists: SPEED, DISPLAY,
  HOTKEYS, CONTROLS, SHADERS, FIELD_HUD, QUICK_MENU, TOUCH, OVERLAYS, FOLDERS,
  ROMS_FOLDERS, SAVES_FOLDER, SAVE_SEARCH, STATES_FOLDER, BACKUPS, COVER_ART,
  SCREENSCRAPER, HIDDEN, ACHIEVEMENTS, CHEATS, CHEAT_ADD, LICENSES, HELP,
  COOP_PAIR, COOP_JOIN, COOP_PARTNERS and COOP_RELAY.
- **Game menu**: FAVORITE, INFO, RENAME, HIDE, DELETE and RESTORE BACKUP have a
  Switch backend; REPLACE/SET/RESET COVER, LINK PLAY, SAVE EDITOR, LOAD SAVE,
  SAVE FOLDER, CHEATS and ADD TO HOME are still without one.
- **Dialogs/overlays**: INFO is partial; RENAME uses `Swkbd`; SORT is partial
  (NAME/LAST PLAYED; DATE ADDED needs backend); DELETE and RESTORE BACKUP are
  basic; ADD, COVER picker, SETUP, support, What's New and seasonal theme are
  not ported.
- **Dual-screen launcher/media**: `LauncherMediaPane` and ScreenScraper are not
  a Switch target; the console has one screen and no ScreenScraper.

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
| `30df397e` | Launcher: refresh result in the native notice. |
| `257fdd3c` | Launcher: game menu anchored at the row dots. |
| `83b836f6` | Launcher: faster TOOLS, SORT BY/DATE ADDED, two-column menu, HELP. |
| `c7b662b5` | Launcher: 60 fps pacing, petals, GAMES drag, host pages. |
| `6f96ad12` | Launcher: page taps stay inside TOOLS/SETTINGS. |
| `6652d5ae` | Launcher: ToolsPage + grouped SETTINGS page. |
| `69c8f077` | Launcher: generated ToolIcons + Android focus state on touch/keys. |
| `f138841f` | Launcher: generated `ToolIcons`, static backdrop, cached icons, no-hand-drawn rule. |
| `53d36880` | Launcher: `LibraryNav` rail frame/centring fix. |
| `10244475` | Launcher: `LibrarySearchStrip` translation. |
| `54b2b8e8` | Launcher: code-backed rail/pills/PLAYING/legend, input logs. |
| `82e6adf5` | Launcher: literal C translation of `LibraryFrame`/`LibraryNav`/`OptionTitleWindow`/`OptionListWindow`/`QuickViewPills`/`LibraryRomRow/Tile`/`CategoryArt`/`ButtonLegend`/`DaisyBackdrop`/`GbaTextMetrics` in `linux/library_android.c`. |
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
| `PokeDaisy-NX-launcher-classic.nro` | 15,195,520 | `448F65CE88415D19445095469781A588DB08CF3BC58D7DD48AA2B8AFEF13180B` | Launcher literal translation; hardware pending |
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
