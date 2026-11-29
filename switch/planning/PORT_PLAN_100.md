# 100% Android parity plan

Target: the Switch UI is visually, behaviourally and functionally identical to
the single-screen Android `app/` path, with the approved platform differences
listed in [`ANDROID_PARITY.md`](ANDROID_PARITY.md).

This plan is **visual-first**: every Android control, menu, row, icon, dialog
and page is drawn exactly before its backend is connected. A control with no
Switch engine yet shows the Android blocked/notice state or a neutral shared
notice; it is never omitted, cropped or replaced by an invented design.

## 0. Principles

1. `app/` is the only truth. No screenshot-derived layout, no guessed icon, no
   hand-written asset. Every asset comes from a checked-in generator or a
   ported composable.
2. UI first, backend second. The visual tree and interaction model land before
   the engine; the engine is gated at the action.
3. Touch and controller are equal. Every touch surface accepts HID touch,
   drag, tap, long-press and dismiss-outside; every controller surface has the
   Android focus/scroll behaviour.
4. One renderer, one input/focus/touch model, one path/save model, one data
   model. No second launcher, Companion, pause menu or settings stack.
5. Static pixels are pre-rendered. No `sqrt`/path rasterisation/pixel matrix
   loop in a per-frame path. See §10.
6. At most one build per turn; zero when no C/C++ changed. This audit has zero.

## 1. Phase 0 - this audit

Deliverables:

- [`AUDIT_100.md`](AUDIT_100.md): source inventory, method, module map.
- [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md): exact interaction rules.
- [`PARITY_GAPS.md`](PARITY_GAPS.md): every surface and status.
- [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md): deletion candidates and gates.
- Updated `README.md`, `ANDROID_PARITY.md`, `PENDING.md`, `SCHEDULE.md`,
  `REUSE.md`, `STANDARDIZATION.md`.

Acceptance: no C/C++ changes, no build, docs cross-linked and complete.

## 2. Phase 1 - renderer + asset foundation (performance first)

**Status: implemented in the Phase 1/2A block (artifact
`dist/PokeDaisy-NX-android-classic-1.nro`).** `gen_tool_icons.py` emits the
eight 32x32 TOOL tiles as raw RGBA atlases (`TOOL_*_RGBA[1024]`) and
`gen_ui_atlas.py` regenerates every UI header. `library_android.c` adds
`surface_blit`, a panel cache for `OptionTitleWindow`/`OptionListWindow` and
normal/focused pre-rendered TOOLS card surfaces (`tool_cache_build` at the
current column width). The first phase kept the existing TTF glyph cache
rather than a second glyph atlas; text inside cached surfaces is drawn once.
Dirty-rect/window-texture upload telemetry from this section is still open.

Build the renderer that every later phase uses.

- **Texture cache:** static UI assets uploaded once as SDL textures; nearest
  scaling; no per-frame software conversion.
- **Atlases:** generated RGBA atlas(es) for pixel icons, tool icons, rail
  icons, header vectors, tab icons, category art, menu icons, window 9-slices
  and backdrop art. Max 2048×2048; metadata generated from Kotlin.
- **9-slice windows:** `OptionTitleWindow`, `OptionListWindow`, cards, pills,
  buttons, focus rings and menu surfaces as 9-slice/frame textures per
  theme/scale; no per-pixel `pixel_round_fill` in the frame path.
- **Static page caches:** TOOLS cards, settings rows, menu rows and legends can
  be pre-composed per layout/theme; only selection/values redraw.
- **Text:** keep the TTF cache; add a glyph atlas or per-string texture cache
  for static labels. Dynamic values remain cached surfaces.
- **Backdrop:** pre-render the page/blobs/dots/petals for the current theme.
  Animate with texture transforms or a small pre-rendered frame set, not CPU
  pixel loops.
- **Dirty rectangles:** update only the changed region of the window texture;
  a fully idle frame uploads nothing and presents the existing texture.
- **Instrumentation:** `[ui] frame=… draw=… upload=…` log/timing; target
  ≤16.6 ms per frame and ≤2 ms for a cursor move on TOOLS.

Acceptance: the existing GAMES/TOOLS/SETTINGS screens render from cached
textures; idle CPU/GPU cost is near zero; TOOLS cursor movement is instant.

## 3. Phase 2 - classic GAMES visual parity

**Status: Phase 2A + 2B landed.** The official surface decision (classic frame
+ one-screen console adaptation) is recorded in
[`AUDIT_100.md`](AUDIT_100.md) §1. Implemented in `linux/library_android.c`:
six header actions including `ADD` with an `ADD GAMES` menu, the 16-row game
menu (`ADD TO HOME`, `DEFAULT SAVE FOLDER`, `RESET COVER` included), the
A/B/X/Y `ButtonLegend`, the white last-played row, support badges, 500 ms
long-press, drag/fling with inertia and the cached TOOLS grid. Phase 2B adds
the one-screen `LauncherMediaPage` on `X`: cover/fanart backdrop with the
Android gradient, box art, title window, 3:2 screen, `FactsWindow` (optional
`media/<rom>/info.json` facts, `LAST PLAYED`, `SAVE`), story with 3000 ms
auto-scroll and `A PLAY / X LIST / B BACK`; touch legend and synopsis drag are
live. The Switch has no ScreenScraper fetcher, so the image is the library
cover and `info.json` is read when the player supplies it.

Reference: `LibraryScreen.kt`, `LibraryRomRow/Tile`, `QuickViewPills`,
`LibraryNav`, `LibraryHeaderIcon`, `ButtonLegend`, `DaisyBackdrop`,
`GbaTextMetrics`.

Tasks:

- Exact `LibraryFrame`, header gap, title window, logo and header buttons.
- Exact rail geometry (`NAV_RAIL_ITEM=76dp`, `NAV_ICON=36`), open block, NEW dot.
- Exact pills (colours, stripes, frame, star/clock, counts, focus ring).
- Exact row/tile cards, 56dp cover, 150dp adaptive grid, badges
  (`NEW`, `PLAYING`, `BLOCKED`, `NOT SUPPORTED`, `PARTIALLY SUPPORTED`),
  favorite/save icons, path, menu dots.
- Exact empty/search/loading states; `GameLoadingCover`.
- Animated backdrop (600s loop, 30s blobs, 48-step petals).
- Touch: tap, long-press menu, drag 1:1, fling/momentum, bounds, no accidental
  launch; tap outside closes.
- Focus: header ↔ rail ↔ pills ↔ list/grid, auto-scroll, UP routing, L/R where
  Android defines it; no invisible cursor.
- All header actions present, including ADD (blocked notice on Horizon).

Acceptance: a code-derived visual checklist passes at 720p/1080p; every touch
and D-pad path matches the behaviour spec.

## 4. Phase 3 - launcher secondary UI and TOOLS

**Status: Phase 3 launcher pieces landed.** `SORT BY` is the Android
`OptionSelector` (white row, red left marker, divider, `CANCEL`, 480 dp cap,
`0xE6` scrim). `SEARCH` is the Android dialog (field, `CLEAR`, `DONE`,
`Swkbd` for typing) plus the live search strip; filtering is name/file, all
words, case and accent insensitive. `HELP` now opens the `DocsReader`: the real
`docs/manual/` pages generated into `linux/manual_docs.h` (33 pages, 4
sections, 2411 blocks), contents, sections, `PREVIOUS`/`NEXT`, back stack,
Atkinson reading text and drag/fling. Pills now use the exact stripe clipping,
category shadows and idle/open text colours; `gbaFocusRing` is 4 dp and
`GbaText` keeps its three pixel-shadow copies. Disabled game-menu rows now
show a clean notice when tapped. The full game subdialogs and the remaining
TOOLS backends are still open.

Tasks:

- SORT BY exact `OptionSelector` (NAME/LAST PLAYED/DATE ADDED).
- Search dialog + search strip; `Swkbd` IME where Android uses the keyboard.
- ADD menu with the approved blocked/picker states.
- HELP: full `DocsReader`/manual page, sections, search, scroll, back stack.
- Game menu: all `romMenuItems` rows in exact order, two columns, square
  surface, 24dp icons, danger colours, `opens` return-focus, disabled/blocked
  states, all subdialogs.
- Game INFO, rename, delete, backup picker, load-save, cover picker,
  patch flow, sprite pack, setup, What's New, support, seasonal overlays.
- TOOLS: exact `ToolsPage` cards, icons, labels, blurbs, adaptive columns,
  fixed height, focus/touch; every card opens its page or blocked state.
- Launcher SETTINGS: all real rows and pages (Phase 4 owns the full Settings).
- The old `library.c` menu/legend/header/tools/settings drawing and old
  `main.c` `pd_menu` host pages are replaced here.

Acceptance: every launcher menu/dialog in `PARITY_GAPS.md` §2-4 is present and
interactive; blocked actions show a clean Android/neutral notice.

## 5. Phase 4 - full SETTINGS visual parity

**Status: Phase 4 launcher settings landed.** `library_android.c` now has the
28 Android `Screen` values and the explicit Android return path: HOME, SPEED,
DISPLAY, HOTKEYS, CONTROLS, SHADERS, FIELD_HUD, QUICK_MENU, TOUCH, OVERLAYS,
FOLDERS, ROMS_FOLDERS, SAVES_FOLDER, SAVE_SEARCH, STATES_FOLDER, BACKUPS,
COVER_ART, SCREENSCRAPER, HIDDEN, ACHIEVEMENTS, CHEATS, CHEAT_ADD, LICENSES,
HELP, COOP_PAIR, COOP_JOIN, COOP_PARTNERS and COOP_RELAY. HOME has the two
look rows, the eight Android groups, ~60 labelled rows, its own search field
(the group tabs hide while filtering), group tabs and the AboutFooter.
BACKUPS lists real files and restores, HIDDEN lists/unhides, COVER ART reads
`covers/*.png` and applies/reset covers, FOLDERS shows the real paths, and HELP
opens the DocsReader. SPEED, DISPLAY, HOTKEYS, CONTROLS, SHADERS, HUD, QUICK
MENU, TOUCH, OVERLAYS, ScreenScraper, RetroAchievements, CHEATS and CO-OP draw
their Android rows; values whose engine is not linked show the clean blocked
notice. The game menu now also opens INFO, RENAME (`Swkbd`), SET/REPLACE COVER
and RESTORE BACKUP.

Tasks:

- HOME: look rows, FF/SPEED, SOUND, SCREEN, LIBRARY, ONLINE, CONTROLS, APP,
  AboutFooter; exact order, groups, values, subtitles, badges and conditions.
- Every `Screen` page from `SPEED` through `COOP_RELAY`:
  SPEED, DISPLAY, HOTKEYS, CONTROLS, SHADERS, FIELD_HUD, QUICK_MENU, TOUCH,
  OVERLAYS, FOLDERS, ROMS_FOLDERS, SAVES_FOLDER, SAVE_SEARCH, STATES_FOLDER,
  BACKUPS, COVER_ART, SCREENSCRAPER, HIDDEN, ACHIEVEMENTS, CHEATS, CHEAT_ADD,
  LICENSES, HELP, COOP_PAIR/JOIN/PARTNERS/RELAY.
- `GroupedRows`, `GroupTitleLine`, `OptionLine`, `OptionSelector`,
  `OptionSliderPopup`, group tabs, search/filter, chevrons, subtitles,
  dividers, enabled/disabled states.
- Selectors/confirmations and their exact labels/order; back stack;
  touch, D-pad, LEFT/RIGHT, sliders.
- Pages whose backend is Android-only: draw the page and its rows, with the
  approved blocked state.

Acceptance: every Settings page/row is present; no host `pd_menu` remains in
the launcher/settings path.

## 6. Phase 5 - Companion shell and tabs

**Status: Phase 5 shell/tab structure landed.** `switch/ui/companion_ui.c` now
draws the Android SidePanel window (879x634 at 720p, 1317x950 at 1080p), the
dynamic bar (configured tabs, max 5, MORE, gear SETTINGS, L/R and HID), and
BATTLE in a slot while a battle runs. PARTY and SETTINGS are native; the other
tabs render the already-ported `pd_ui`/`pd_snapshot` content (DEX, MAP, BAG,
BOXES, GUIDE, NUZLOCKE, CARD, STATES, BATTLE) inside the shell; ACHIEVEMENTS
shows its clean blocked state. `companion_settings.c` now has the 15 Android
pages (HOME, TAB BAR, GAME BUTTONS, HOTKEYS, SHADERS, HUD, QUICK MENU, TOUCH
CONTROLS, SPEED, DISPLAY, CHEATS, ADD CODE, TWEAKS, PARTNERS, HELP), with real
`pd_settings` rows and N/A for unconnected backends.

Tasks:

- Dynamic tab bar: base order, default bar, max 5, MORE, SETTINGS, BATTLE
  substitution; labels by game; blocked tabs; L/R hints; 220ms transitions.
- Shell: backdrop, margins, status bar area, error banner, loading/waiting
  states, side panel/floating window, open/close animations, back stack.
- PARTY: 6 slots, game-specific slot art, summary pages, move/learn, swap.
- DEX, MAP, ITEMS/BAG, BOXES, GUIDE, CARD, STATES, ACHIEVEMENTS, NUZLOCKE.
- MORE tile grid and tab configuration.
- Companion SETTINGS: 15 pages, groups, pickers, sliders, cheats, tweaks,
  partners, help.
- All popups: item pickers, party picker, move learn, trade, save bag,
  collection, pal park/transfer, item toast, tips, intros, achievement popups.

Acceptance: every Companion tab and popup in `PARITY_GAPS.md` §6 exists; L/R,
D-pad, touch, drag, long-press and back match Android.

## 7. Phase 6 - Quick Menu, HUD and touch

**Status: Phase 6 native layer landed.** `pause_ui.c` is now the Android
Quick Menu geometry: RING and GRID from `settings.quickGrid`, the 15
`QuickMenu.kt` actions in order (core-backed actions run through
`pd_core_quick_activate`; HEAL/ROD/TURBO/TOUCH and the FLY/REPEL submenus show
clean blocked states), touch tiles/outside-close and D-pad/A/B. `hud_ui.c`
draws a native window-resolution overlay (no 256x192/320x240 upscale) with the
8 parts, 4 layouts, 4 looks and 3 sizes, touch targets/popups and the status
bar (game/place/money/clock and the Switch battery). The touch pad overlays a
D-pad/A/B and injects those keys into the core input. The full Android
MOVE_ADVICE/battle panels and the touch-controls editor remain open.

**Phase 6B status:** the remaining Companion tabs no longer use the
320x240 `pd_ui` canvas. `companion_tabs.c` draws ITEMS, DEX, MAP, GUIDE,
BATTLE, BOXES, CARD, STATES and NUZLOCKE natively through `ui_kit` at the
window's resolution, using `pd_snapshot`/`pd_ui`/`pd_guide`/`pd_card` data.
ITEMS shows pockets/list/description and USE/GIVE buttons; DEX filters/list/
types; MAP place/cursor/PLACES/FLY/TAKE OFF; GUIDE entry pages; BATTLE cards/
moves; BOXES/CARD/STATES/NUZLOCKE their save data. Status Bar now cycles
OFF/GAME/COMPANION and the performance overlay reads `showPerf`. Actions whose
field/engine bridge is not linked yet show a clean notice.

**Phase 6D + 7A status:** ITEMS USE/GIVE and PARTY TAKE now call
`pd_items.c` with a native party picker; PARTY EVOLVE runs the configured
trade-evolution functions; Quick Menu FLY/REPEL and MAP FLY use the live
destination/bag lists; `TURBO A` stays latched; PixelSmall is the default
with PIXEL OPERATOR selectable in FONT; one host overlay owner now drives
`pd_core_native_overlay`. `pk_cheats.c` is linked to the mGBA core with
per-CRC `.cheats` files under `sdmc:/switch/pokedaisy/cheats/`, a master
switch, ADD CODE through `Swkbd`, and the 15 built-in GBA cheats. The
launcher CHEATS page and the 16-row game menu are live.

- QuickMenu RING/GRID, 15 actions, blocked reasons, fly/repel/heal submenus,
  open/close animation, L3 hotkey, touch.
- HUD: 8 parts, 4 layouts, 4 looks, 3 sizes, status bar, performance overlay,
  battle buttons/controls, map/bag/wild/summary panels.
- Touch controls: presets, sizes, looks, colours, opacity, fade, 4/8-way,
  haptics, editor (drag/snap/pinch/reset), skins, input windows, HUD avoidance.
- On-screen phone pad remains an approved platform difference; the editor and
  settings UI still follow Android's code.

Acceptance: 60fps with HUD+Quick Menu; every touch surface accepts HID.

## 8. Phase 7 - feature backends

Order by dependency and user value:

1. Cheats (`pk_cheats` + Android CHEATS/ADD CODE UI) - **Phase 7A landed**.
2. Save editor/trade/pal park/transfer/collection (`pd_save`/PKSM-Core).
3. Link Play (`pk_link` + Android LinkActivity UI).
4. RetroAchievements (`rcheevos` + Achievements UI).
5. DS cores (melonDS/DSperate/BananaDS) and DS touch/wide/battle.
6. Optional 3DS/Azahar (`n3ds` flag, external core) if in scope.
7. Online co-op transport/relay.
8. ROM patch/import/archives (BPS, zip/7z, dedicated folder browser).
9. Shaders/overlays/display filters.
10. Themes/fonts/language/seasonal, setup/What's New/support.
11. Media/ScreenScraper/SteamGridDB (optional/network), updater/home shortcuts.

Each backend must keep the Android UI unchanged; only the action changes from
blocked to live.

### 8.1 Backend reuse map

- **Already linked portable C:** `pk_call`, `pk_flight`, `pk_wide`,
  `pk_wide_gb`, `pk_gb_field`, `fly`, `flight`, `flash`, `field_items`, `wild`,
  `gb_field`, `polished_field`.
- **Portable C to link:** `pk_state`, `pk_savevf`, `pk_host`, `pk_rewind`,
  `pk_cheats`, `pk_link`, `pk_coop*`.
- **Kotlin-only logic to port to C:** Gen 3/4/5 save editor/trade/Pal Park/
  Poké Transfer/Collection, BPS/archives, cheat parsing/store, scenic-flight
  planning, day/night/game-option policy.
- **Android/JNI-only:** SAF/URI, `Presentation`, GLES shaders/SurfaceTexture,
  AudioTrack, Firebase, shortcuts, updater, ScreenScraper/SteamGridDB/RA HTTP.
- **DS:** melonDS/DSperate/BananaDS need a separate C++ Switch build, platform
  layer, GL/window and state paths.

### 8.2 Risks

Thread ownership (`pk_session` rwlock), rewind's threaded context, direct
ByteBuffers/ANativeWindow, co-op sockets/relay, SAF/raw paths, GLES 3.2,
AudioTrack, memory (wide buffers, DS), the disabled POSIX fault guard, and
Android-only account services. Each phase must keep the existing single
emulation-thread ownership and prove the backend on Switch before enabling the
Android UI's action.

## 9. Phase 8 - legacy removal

Follow [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md): old `library.c` UI, old
`main.c` host pages, `switch/ui/companion_*`, `pause_ui`, core `quick_menu`
drawing, 3DS `pd_ui_*`/`pd_library*` drawing and non-built leftovers. Delete in
gated steps with build/hardware checks.

## 10. Performance: procedural -> pre-rendered

### Why TOOLS is slow today

- Each tool card runs `layered_box` → `pixel_round_fill` over the full card; the
  old per-pixel `sqrt` is fixed, but the cards are still repainted every
  cursor move.
- Each 32×32 tool icon is blitted cell by cell with `ui_kit_put`.
- Each blurb wraps with TTF measurements; labels/icons are re-rasterised or
  re-blitted every frame.
- The frame is a full software canvas then a full 1280×720/1920×1080 texture
  upload.

### Target design

1. **Build-time atlas** (`gen_ui_atlas.py`):
   - pixel/tool/rail/header/menu/tab/category icons, frame 9-slices, pill
     frames, card frames, backdrop pieces.
   - output PNG(s) + generated metadata (rects, 9-slice borders, scale keys).
   - regenerate from Kotlin; never hand-paint.
2. **Atlas upload once** per resolution/theme; draw with SDL textures.
3. **9-slice** every window/card/pill; no per-size frame texture.
4. **TOOLS cache:** pre-compose the 8 cards (normal + focused) at the current
   width/theme into two textures; on cursor move only blit the two affected
   cards and draw the focus ring. No text/frame rebuild.
5. **Backdrop cache:** one texture per theme; petals as separate textures with
   GPU transforms, or 48 pre-rendered frames; no CPU rotation/blur loop.
6. **Text:** glyph atlas or cached string surfaces; no per-character TTF
   measurement in draw.
7. **Partial updates:** upload only the dirty rect; idle = no upload.
8. **Fallback:** keep the software canvas only for unsupported/no-GPU devices,
   behind the same API.

Targets: 60fps menus, ≤2ms cursor move, ≤4ms full screen rebuild, no allocation
in the frame path, stable memory.

## 11. Acceptance per phase

- A code-derived checklist in `ANDROID_PARITY.md`/`PARITY_GAPS.md` is 100% for
  that phase (not screenshot-based).
- Every touch surface tested in handheld and tabletop; every controller path.
- No duplicate renderer/UI stack added.
- At most one build; hardware test note or "pending".
- Docs updated (`README`, `PENDING`, `SCHEDULE`, `DONE`, `HARDWARE_TEST`).
- Protected NROs untouched.

## 12. Explicit non-goals / platform decisions

- Dual-screen media/second-screen Companion: Android-only path, approved
  one-screen exception; optional single-screen media page only if requested.
- Portrait/fold/book.
- Android document pickers/intents/updater/home shortcuts/network services:
  blocked with clean notices or optional native alternatives.
- Phone on-screen gamepad: omitted as a phone affordance; touch UI still HID.
