# Android horizontal parity: rule and feature ledger

This is the governing document for the Switch port. When another plan disagrees
with it, this page wins.

## 1. The rule

1. **Maximum fidelity to `app/` in landscape, 100% target.** The Switch UI must
   look, behave, and be structured like Android's single-screen landscape UI.
   The only accepted differences are Horizon OS limits and the fact that the
   Switch is always one landscape screen.
2. **No features outside Android.** Do not invent screens, buttons, modes, or
   settings that `app/` does not have. If a feature is not in Android, it is not
   a Switch requirement.
3. **Reuse technique, not appearance.** `libnx`, Fulldex, Emerald NX, and
   mkxp-z are references for calls, loaders, lifecycle, and performance. The
   visible UI is Android's. **When a C/C++ menu from `linux/`,
   `windows-support`, `macos-support` or `mac-launcher` matches Android in a
   large percentage, reuse it and adapt it to native 720p/1080p.**
4. **No UI from scratch.** Port the Android composable, drawable, vector or
   pixel asset, or reuse the existing C/C++ renderer. If a branch already has
   it, merge/copy/cherry-pick it; if this branch has an invented version,
   unmerge/revert it. Reuse the named icons (`PD_LOGO`, `PD_ICON_*`,
   `LIB_ICON_*`, `CategoryArt`, `PixelIcons`, `TabIcons`) and Android's `m.u` /
   `lineHeight` geometry. Do not substitute custom shapes or proportions.
5. **The code is the single source of truth.** Screenshots and user feedback
   are diagnostics: they may reveal a translation error, but they never
   override `app/`. When an image and `app/` disagree, find the actual code
   path (`LibraryScreen.kt`, `LibraryFrame`, `LibraryProjection.shown`,
   `launcherHeader`, `GbaTextMetrics`, ...), port that behavior, and document
   the source. Never hand-tune positions, icons or visibility from a picture.
6. **Nothing is hand-drawn.** Every icon, bitmap, palette and shape must be
   generated from `app/` by a checked-in generator (`3ds/tools/gen_icons.py`,
   `3ds/tools/gen_tool_icons.py`, the ImageVector path data) or ported from
   the actual composable. No hand-written pixel matrices, no invented
   `stroke_circle`/`fill_tri` icons, no custom backgrounds. If Android uses
   `PixelIcons`, `TabIcons`, `ToolIcons`, `LibraryIcons` or `CategoryArt`,
   regenerate it from the Kotlin source; do not redraw it.
7. **Native resolution, whole-number grid.** 1280x720 handheld and 1920x1080
   dock are rendered at their real size. The classic launcher's 640x360 page is
   the Android design grid and is scaled whole (2x at 720p, 3x at 1080p); never
   upscale the 320x240 in-game UI. Resolution is not a design target by itself.
8. **Landscape only.** No portrait, fold, book, or bottom-phone navigation
   paths. Android's landscape layout is the reference; its portrait layout is
   irrelevant on Switch.
9. **One screen.** Android's single-screen behavior is the reference. Its
   dual-screen launcher and second-screen companion are not Switch targets.
10. **Physical controls replace phone touch controls.** The Switch always has
    its own buttons and sticks. Android's on-screen gamepad is a phone
    affordance, not a Switch feature. Touch remains for UI (launcher, menus,
    companion) in handheld and tabletop.
11. **Touch parity.** Every button, tab, list, modal, pick-list, summary page and
    scroll that is touch in Android must accept HID touch on Switch (handheld
    and tabletop). Controller-only interaction is a bug.
12. **One architecture.** One `ui_kit` renderer, one input/focus/touch model,
    one path/save service and one data model. No duplicate libraries or
    conflicting state. See [`STANDARDIZATION.md`](STANDARDIZATION.md).
13. **At most one build per turn.** Make all C/C++ changes and checks first,
    then build once at the end. If no C/C++ changed, do not build.
14. **No dead buttons.** An action appears only when its backend is real. Never
    show "not available on Switch yet".
15. **Protected artifacts.** Never overwrite `dist/PokeDaisy-NX-companion-4b.nro`
    (`AEE97521...`), `dist/PokeDaisy-NX-pre4c-audit.nro` (`DC3A1BC2...`) or
    `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` (`F4142344...`).
16. **Living documentation.** After every block, update this file and the rest
    of `switch/planning/` with status, commits, and artifacts.

## 2. Approved platform differences

| Android | Switch | Why |
|---|---|---|
| Document picker for ROMs and folders | Fixed `sdmc:/switch/pokedaisy/roms`, `saves`, `states`; ROMs are copied into `roms/` | Horizon has no system file picker, and Switch does not add an ADD button |
| Google Play updates, crash upload, ScreenScraper/SteamGridDB network calls | Not in the build; local media only | No network stack or store services in the current NRO |
| Dual-screen launcher, second-screen companion, screen swap | Single-screen landscape UI only | Switch has one screen |
| Portrait companion, fold posture, book mode | Not applicable | Switch is always landscape |
| On-screen gamepad (touch controls) | Physical controller; touch used for UI | Switch always has controls |
| Android `ADD TO HOME` shortcut | Optional NCA forwarder, later | Different OS mechanism |
| Haptics/click sounds | Optional; controller rumble exists but is not required for parity | Hardware difference |

## 3. Launcher ledger

Android reference: `LibraryScreen.kt`, `LibraryActivity.kt`, `LibraryTools.kt`,
`LibraryNavigationDialogs.kt`, `LauncherScreen.kt`, `DaisyBackdrop.kt`,
`QuickViewPills.kt`, `GbaMenu.kt`.

| Android feature | Source | Switch now | Target |
|---|---|---|---|
| Landscape left rail **GAMES / TOOLS / SETTINGS** | `LibraryScreen.kt:281-293`, `LibraryTools.kt:118-193` | **Done in the correction:** the classic `library.c` renderer already has the rail, and it is the live Switch launcher again | Keep the rail; media page remains Launcher 1B |
| POKéDAISY layered title window | `LibraryFrame`, `OptionTitleWindow` | Partial: flower + TTF text | 1B |
| Sort: NAME / LAST PLAYED / DATE ADDED | `LibrarySort` | Partial: NAME / LAST PLAYED only | 1B |
| Search strip / `Swkbd` | `SearchStrip`, `Swkbd` | Not in the provided screenshot's header; the search strip/media pass remains 1B | 1B |
| Grid/list toggle | `LibraryHeaderIcon` | Done | Keep |
| Add games | Document picker | **Not on Switch:** games go in `sdmc:/switch/pokedaisy/roms/`; no ADD button | Directory workflow, no picker |
| Refresh | `LibraryHeaderIcon` | Done | Keep |
| Help | `LibraryHeaderIcon` | Done as control help | 1B with Android help page |
| Settings in the rail | `LibraryNav` | Currently `Y` only | Rail becomes primary in 1B; `Y` stays as Android's shortcut |
| Quick-view pills | `QuickViewPills.kt` | Done: ALL/FAV/RECENT/GB/GBC/GBA/DS/HACKS | Add 3DS pill only when the 3DS core exists |
| Pills with stripes, star/clock icons, focus ring | `QuickViewPills.kt` | Partial: colours and counts, not exact | 1B |
| Library cards / rows / grid tiles | `LibraryCard`, `RomTile`, `RomRow` | Partial: native cards, not exact layered frames | 1B |
| Favourite and save markers | `LibraryCard` | Done | Keep |
| NEW / PLAYING badges | `LibraryCard` | Missing: backend has no state | 1B after backend fields |
| BLOCKED / NOT SUPPORTED / PARTIAL badges | `LibrarySupport` | Missing: backend has no state | 1B after backend fields |
| Animated DaisyBackdrop (blobs, dot grid, petals/logo) | `DaisyBackdrop.kt` | Partial: cached blobs/dots, no animation | 1B |
| PixelSmall default, three-copy shadow, 1.25/1.0 metrics | `AppFont.kt`, `GbaText.kt` | Partial: TTF, not exact metrics | 1B |
| Exact pixel frames and colours | `OptionColors`, `GbaMenu.kt` | Partial: Glass approximation | 1B |
| Game menu: two columns, icons, real actions | `LibraryGameMenu` | Partial: one-column list, subset | 1B |
| Game menu: FAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE, DELETE | `romMenuItems()` | Done | Keep |
| Game menu: SET / REPLACE / RESET COVER | `CoverPicker.kt` | Missing | SET COVER block |
| Game menu: LOAD SAVE, SAVE FOLDER | `SaveImportFlow`, `SavesLocation` | Missing | Custom picker block |
| Game menu: SAVE EDITOR, LINK PLAY, CHEATS | `SaveEditorActivity`, `LinkActivity` | Missing | Engines block |
| Game menu: ADD TO HOME | `HomeShortcut.kt` | Optional, forwarder | Last |
| TOOLS: PATCH A ROM | `RomPatcher.kt` | Missing: no C engine | Later |
| TOOLS: LINK PLAY | `pk_link.c` | Missing | LINK PLAY block |
| TOOLS: SAVE EDITOR | `SaveEditorActivity` | Missing | SAVE EDITOR block |
| TOOLS: TRADE SAVES | `pd_trade*` | Missing | TRADE block |
| TOOLS: PAL PARK | `PokemonHub` | Missing | PKSM-Core block |
| TOOLS: POKé TRANSFER | `PokemonHub` | Missing | PKSM-Core block |
| TOOLS: COLLECTION | `SaveCollection` | Missing | Optional |
| TOOLS: SPRITE PACK | `SpritePack` | Not planned: Android asset tool | Omit |
| SETTINGS hub and pages | `SettingsActivity.kt` | Only theme/hidden games in launcher | The full list belongs to the native Companion SETTINGS tab, not a duplicate launcher page |
| Media page `X`: fanart/screenshot, logo, box art, capture/video, facts, story, auto-scroll, crossfade | `LauncherScreen.kt` | Missing | 1B |
| Local cover/media choice per ROM | `CoverPicker`, `GameMedia` | Partial: covers only | 1B / SET COVER |
| ScreenScraper / SteamGridDB | `ScreenScraperClient`, `SteamGridDbClient` | Not in build | Optional, network blocked |
| Drag scrolling with momentum | Lazy grid/list | Missing | 1B |
| Haptics / click sounds | `TouchHaptics`, `ClickSound` | Missing | Optional |
| Theme: light/dark, seasonal/limited | `theme/` | Light/dark done | 1B for the rest |
| Language | `L10n` | Core language exists; launcher not localized | 1B / 4C |
| First-run setup | `SetupFlow` | Missing; fixed folders | Optional |

### Verified Android header order

`LibraryScreen.kt` (GAMES section) puts these buttons in the header, left to
right:

1. **SORT** (`LibraryIcons.Sort`)
2. **SEARCH** (`Icons.Filled.Search`)
3. **VIEW** (list/grid toggle)
4. **ADD** (`Icons.Filled.Add`, opens the add menu)
5. **REFRESH** (`Icons.Filled.Refresh`)
6. **HELP** (`LibraryIcons.HelpOutline`, always present)

**Settings is not a header button.** It is a section in the left
`GAMES / TOOLS / SETTINGS` rail (or the bottom bar on a tall screen). The
classic Android library also maps `Y` to Settings as a shortcut; that shortcut
is not a header button and may stay on Switch alongside the rail.

**ADD on Switch.** Android opens a document picker; Horizon has no system
picker, so Switch games are copied into `sdmc:/switch/pokedaisy/roms/`. The
Android screenshot still shows ADD, so the translated header keeps it and it
explains the `roms/` path instead of opening a picker. This is an approved
platform difference: the button is not dead, it tells the player where the
games go.

### Launcher decision change

`LAUNCHER_UI.md` and `LAUNCHER_AUDIT.md` previously approved a **no-rail**
Switch layout with Settings on `Y`. That approval is **revoked**. Android's
landscape launcher has a left `GAMES / TOOLS / SETTINGS` rail, so Launcher 1B
must build that rail. The top bar keeps the Android header actions; Settings
moves into the rail as the primary path, and `Y` remains as Android's own
shortcut (it is not a header button in Android).

## 4. In-game and Companion ledger

Android reference: `CompanionScreen.kt`, `SidePanel.kt`, `QuickMenu.kt`,
`FieldHud.kt`, `FieldHudSettings.kt`, `BattleControlsScreen.kt`,
`CompanionSettingsScreen.kt`, `SettingsActivity.kt`.

### 4.1 Window and navigation

| Android feature | Switch now | Target |
|---|---|---|
| Floating Companion window over the game, dimmed backdrop, X/close | **Done in 4C**: `switch/ui/companion_ui.c` at 720p/1080p | Keep |
| Side panel alternative (`companionWindow = false`) | Not implemented | Optional later; floating window is the 4C target |
| Tabs: PARTY, BAG, MAP, GUIDE, DEX, BATTLE, SETTINGS, CARD, STATES, BOXES, NUZLOCKE, ACHIEVEMENTS | **PARTY and SETTINGS native in 4C**; other tabs still core-only | 4D-4E |
| Max 5 tabs + gear, MORE, L/R | 4C shows PARTY + SETTINGS and L/R; MORE hidden until more native tabs exist | 4D-4E |
| Transitions, shoulder hints, toasts | L/R hints in 4C; transitions pending | 4F |
| Touch and controller | Done in 4C: D-pad/stick, A/B, L/R, HID touch, B/X/outside close | Keep |

### 4.2 Quick Menu

Android reference: `QuickMenu.kt`, `QuickMenuSettings.kt`.

| Android feature | Switch now | Target |
|---|---|---|
| QUICK MENU on a held button (L3 default) | Native `L3` pause list, not Android's Quick Menu | 4C.1: replace with Android RING/GRID |
| RING layout, left stick aims | Missing; native list uses D-pad | 4C.1 |
| GRID layout, D-pad steps | Native list is grid-like but not Android's tile grid | 4C.1 |
| Style choice persisted (`quickGrid`) | Exposed in 4C SETTINGS; the native Quick Menu still uses the list | 4C.1 |
| Configurable action list and order | Core order fixed; Android persists choices | 4C.1 |
| PC | Done in native pause | Keep |
| HEAL (Pokémon Center, whole party, jingle) | Missing; only item-based `PD_FIELD_HEAL` exists | Field-actions pass |
| FLY (classic) | Done in native pause | Keep |
| TAKE OFF / LAND (free flight) | Done in native pause | Keep |
| FLASH | Done in native pause | Keep |
| REPEL (kind picker, steps left) | Native pause uses first available kind; core has kinds | Field-actions pass |
| BIKE | Done in native pause | Keep |
| ROD (old/good/super) | Missing: no portable C | Field-actions pass |
| WILD ENCOUNTERS toggle | Done in native pause | Keep |
| SAVE STATE / LOAD STATE | Done in native pause | Move to STATES/Android placement in 4C |
| FF | Done in native pause | Keep |
| TURBO A (hold A mashes) | Missing | Field-actions/input pass |
| TOUCH SCREEN (DS/3DS) | Not applicable until a DS/3DS core | DS block |
| COMPANION | Native pause opens the core Companion bridge | 4C |

### 4.3 Field HUD

| Android feature | Switch now | Target |
|---|---|---|
| HUD on/off | Core setting | 4F |
| Layouts CORNERS / CORNERS 2 / RAILS / DOCK | Core has all four | 4F |
| Looks GAME / GLASS / WHITE GLASS / WINDOW | Core has GLASS / WHITE GLASS / WINDOW; **GAME missing** | 4F engine + UI |
| Sizes SMALL / NORMAL / LARGE | Core has all three | 4F |
| Parts PARTY / MINIMAP / BALLS / REPEL STEPS / PC / BAG / WILD / MOVE ADVICE | Core has all but **MOVE ADVICE** | 4F engine + UI |
| HUD cursor / touch buttons | Core has HUD focus | 4F |
| Status bar: place, money, clock, battery, on game or companion | Missing; library has battery only | 4F/Companion pass |
| HUD hides in menus and battles | Core behavior | Keep |

### 4.4 Battle

| Android feature | Switch now | Target |
|---|---|---|
| BATTLE tab: cards, moves, effectiveness, INFO/SUGGESTIONS | Core has `pd_ui_battle*` | 4E |
| Battle controls FIGHT / POKéMON / RUN beside the battle | Core has `pd_ui_battle_controls*`; native UI pending | 4E |
| Battle buttons window MOVES / PARTY | Core has pieces | 4E |
| GEN 4 / GEN 5 battle style | Core setting `battleGen5` | 4C/4E |
| Move learning advice / MOVE ADVICE card | Core has move learning; HUD part missing | 4E/4F |
| Battle speed, text speed, menu speed | Core `sceneSpeed`; native UI pending | 4C |
| BATTLE INFO / HINTS / VIEW / ONE-TAP MOVES | Core settings | 4C/4E |
| Hide battle menu (second screen) | Not applicable (one screen) | Omit |

### 4.5 Party, boxes, dex, map, guide, states, card, nuzlocke

| Android feature | Switch now | Target |
|---|---|---|
| PARTY 2x3 slots, icon, nickname, level, HP, status, item | **Done in 4C** (`companion_party.c`) | Keep |
| Summary MOVES / STATS / LEARN / INFO | **MOVES/STATS/LEARN done in 4C**; INFO follows the dex pass | 4C/4D |
| SWITCH / EVOLVE / TAKE item | **SWITCH done in 4C** (live party record swap); EVOLVE and TAKE hidden until their libretro backends exist | Later |
| BAG pockets, rows, description, USE/GIVE, favourites | Core `pd_ui_bag*` | 4D |
| DEX filters, list, card, types, evolutions, areas, moves | Core `pd_ui_dex*` | 4D |
| MAP, cursor, PLACES, FLY / TAKE OFF | Core `pd_ui_map*` | 4D |
| GUIDE pages, rows, long text | Core `pd_ui_guide*` | 4D |
| STATES 10 slots + thumbnails, undo save/load, slot next/prev | Core `pd_ui_states*`; host states | 4E |
| BOXES withdraw/deposit/swap, box sort | Core `pd_ui_boxes*` | 4E |
| TRAINER CARD | Core `pd_ui_card*` | 4E |
| NUZLOCKE | Core `pd_ui_nuzlocke*` | 4E |
| ACHIEVEMENTS | Tab exists; no rcheevos backend on Switch | Hide until backend |
| CHEATS | Engine `pk_cheats.c`; native UI missing | CHEATS block |
| SAVE EDITOR / TRADE / PAL PARK / POKé TRANSFER | Engines partly in core/Android; no Switch UI | Later blocks |
| CO-OP / LINK PLAY | C gameplay exists; transport/UI missing | Later block |

### 4.6 Settings pages

Android `SettingsActivity.Screen`:
`HOME, SPEED, DISPLAY, HOTKEYS, CONTROLS, SHADERS, FIELD_HUD, QUICK_MENU,
TOUCH, OVERLAYS, FOLDERS, ROMS_FOLDERS, SAVES_FOLDER, SAVE_SEARCH, STATES_FOLDER,
BACKUPS, COVER_ART, SCREENSCRAPER, HIDDEN, ACHIEVEMENTS, CHEATS, CHEAT_ADD,
LICENSES, HELP, COOP_PAIR, COOP_JOIN, COOP_PARTNERS, COOP_RELAY`.

Switch target: the native Companion `SETTINGS` tab, with Android's groups and
rows. Do not duplicate Android settings in the launcher.

**4C status:** the native SETTINGS page is implemented for the groups and rows
with a working Switch backend: GAME (PLACE/MONEY), FF/SPEED (FF, FF SPEED,
REWIND), SOUND (GAME VOLUME, MUTE), GAMEPLAY (WILD, AUTO-RUN, RUN INDOORS),
SCREEN (VIEW, AUTO ZOOM, HUD + layout/look/size/show, FILTER, QUICK MENU, DARK
MODE, THEME), COMPANION (BATTLE INFO/HINTS/VIEW/ONE-TAP/STYLE, FLY
STYLE/AREA/ON), APP (TAB BAR, LANGUAGE, RESET). Rows whose libretro backend is
not yet applied are hidden, not dead: FF MODE, GAME SPEED, SCENE SPEEDS, game
patches, NUZLOCKE and CHEATS.

| Android setting | Switch backend | Target |
|---|---|---|
| FF SPEED, FF MODE, FF MUSIC, SCENE SPEEDS | Core `ffSpeed`, `ffNormal`, `ffAudio` | 4C |
| REWIND | Core `rewind`, host rewind | 4C |
| GAME SPEED | Core `gameSpeed` | 4C |
| GAME VOLUME, MUTE GAME | Core `gameVolume`, `gameMuted` | 4C |
| AUDIO EFFECTS | Host/Android only; no Switch backend | Omit until backend |
| ASPECT, AUTO ZOOM IN, LOOK AROUND, VIEW / ZOOM | Core `aspect`, `autoZoom`, `zoom`, host expand | 4C |
| STATUS BAR | Missing | 4F |
| SHADERS: filter LCD/LCD PAPER/SCANLINES/CRT, grid strength, smoothing, GBA colors, on companion | Core has LCD filter only | 4F |
| OVERLAYS: Daisy, Bezel, imported | Missing | 4F |
| HUD page | Core settings | 4C/4F |
| QUICK MENU page | Core `quickGrid`; action list missing | 4C |
| TOUCH CONTROLS | Not applicable (physical controls); keep UI touch | Omit |
| GAME BUTTONS / HOTKEYS | Host hotkeys; native page pending | 4C |
| THEME / DARK MODE / FONT | Core theme/dark; font limited to TTF pair | 4C/1B |
| FPS / CPU | Core `showPerf` | 4C |
| COMPANION VIEW / COMPANION BUTTON | Floating window; button mapping host-side | 4C |
| LANGUAGE | Core `language` | 4C |
| FOLDERS / SAVE FOLDERS / STATES / BACKUPS | Fixed folders; backups exist | Custom picker later |
| COVER ART / SCREENSCRAPER | Local covers only | SET COVER / optional |
| HIDDEN GAMES | Launcher setting | Keep |
| CHEATS | Core `cheats` flag; loader/UI missing | CHEATS block |
| ACHIEVEMENTS | Missing backend | Hide |
| LICENSES / HELP | Minimal | 1B/4F |
| CO-OP pages | Missing | Later block |
| DS CORE / DS RESOLUTION / DS CPU BOOST / DS LAYOUT / DS TOUCH | DS core pending | DS block |
| FOLD / PORTRAIT / DUAL-SCREEN / SINGLE-SCREEN / SWAP SCREENS | Not applicable | Omit |

### 4.6b Game options and MAKEOVER

Android reference: `GameOptions.kt`, `CompanionSettingsScreen.kt` (MAKEOVER),
`PlayerLook.kt`, `RideOn.kt`, `DayNight.kt`, `Tweaks.kt`,
`LightCompanion.kt`, `WideCamera.kt`.

| Android feature | Switch now | Target |
|---|---|---|
| GAME SPEED, AUTO-RUN, RUN INDOORS, REUSABLE TMS, INSTANT TEXT, TRADE EVOS | Core settings | 4C |
| FLY STYLE, FLIGHT AREA, FLY ON | Core settings | 4C |
| HM FREE | Missing engine | Later (optional) |
| EXP SHARE | Missing engine | Later (optional) |
| LEVEL CAP | Missing engine | Later (optional) |
| SHINY ODDS | Missing engine | Later (optional) |
| RANDOMIZER support | Missing engine | Not planned; ROM data tables only |
| PLAYER LOOK / RIVAL LOOK / TEXT LOOK | Missing engine and cross-ROM art patches | MAKEOVER block (XL, optional) |
| FOLLOWER | Missing `pk_wide.c` follower port | MAKEOVER block |
| RIDE ON | Missing vehicle art/engine | MAKEOVER block |
| DAY AND NIGHT | Missing palette-tint engine | MAKEOVER block |
| WIDE right-stick look-around | EXPAND/ZOOM exist; look-around missing | 4F |
| TWEAKS: party icon bounce, map cursor blink, tab animations, jump to battle | UI-level; native UI pending | 4F |
| LIGHT COMPANION | Missing; optional performance mode | 4F |

### 4.7 Input, hotkeys, and touch

Android `Hotkeys.Action`: SAVE_STATE, LOAD_STATE, UNDO_SAVE, UNDO_LOAD,
SLOT_NEXT, SLOT_PREV, FF_HOLD, FF_TOGGLE, SPEED_CYCLE, SLOWMO_HOLD,
REWIND_HOLD, ZOOM, SOFT_RESET, EXIT_GAME, RESTART_GAME, CLOSE_APP,
QUICK_MENU, COMPANION, MUTE, FREE_FLIGHT, TOUCH_SCREEN, DS_LAYOUT.

Switch now: `linux/main.c` and `host.ini` have FF, rewind, save, load, menu,
keyboard, LCD, swap, quit, speed. The native settings/hotkeys page is pending.
Target: the Android list, minus DS-only actions until a DS core exists, and
minus phone-only touch controls.

## 5. What the core already provides

The following are already implemented in `3ds/core/` and only need native
presentation. This is why Phase 4 is mostly UI work:

- tabs: PARTY, BAG, MAP, GUIDE, DEX, BATTLE, SETTINGS, CARD, STATES, BOXES,
  NUZLOCKE, ACHIEVEMENTS;
- party summary, moves, stats, learn, item use, switch, evolve;
- bag pockets and item actions;
- dex filters/details/areas/moves;
- map, places, fly, free flight;
- guide;
- battle info, suggestions, controls, Gen 4/Gen 5;
- boxes, trainer card, nuzlocke;
- states;
- settings: FF, scene speeds, game speed, volume, mute, aspect, zoom, HUD,
  quick grid, battle options, auto-run, run indoors, reusable TMs, instant
  text, trade evos, nuzlocke, cheats, theme, language, tab bar, dark mode;
- HUD layouts/looks/sizes/parts (except GAME look and MOVE ADVICE).

## 6. Engine gaps to close

These are real feature gaps, not presentation gaps:

1. **HEAL** (Pokémon Center whole-party heal with jingle).
2. **ROD** (old/good/super, encounter tables).
3. **TURBO A** (held A mashes).
4. **HUD look GAME** (the running game's own window skin).
5. **HUD part MOVE ADVICE**.
6. **Status bar** (place, money, clock, battery).
7. **Shaders** beyond LCD on/off: LCD Paper, Scanlines, CRT, grid strength,
   smoothing, GBA colours.
8. **Overlays** (Daisy, Bezel, imported RetroArch overlays).
9. **Android Quick Menu action list/order** persisted and the RING/GRID
   presentation.
10. **Cheats** loader/UI (the execution engine exists).
11. **Achievements** backend (rcheevos) if it is kept.
12. **Save editor, trade, Pal Park, Poké Transfer, link play, co-op**.
13. **MAKEOVER**: PLAYER LOOK, RIVAL LOOK, TEXT LOOK, FOLLOWER, RIDE ON, DAY
    AND NIGHT (cross-ROM art patches and a follower/tint engine).
14. **Android game options**: HM FREE, EXP SHARE, LEVEL CAP, SHINY ODDS.
15. **WIDE look-around** (right stick), TWEAKS, and LIGHT COMPANION.

## 7. Legacy and duplicate paths to retire

Found in the audit; none is being deleted blindly because each still has a
user-visible function until its replacement lands.

| Path | Why it conflicts | Plan |
|---|---|---|
| `linux/main.c` in-game host menu (320x240 `pd_menu`), opened with `MENU` / START+SELECT | It is not Android's UI; it duplicates the native pause | Keep until native SETTINGS/STATES/HOTKEYS cover every row, then remove on Switch (`POCKET_NATIVE_UI`) |
| Core `pd_ui` 320x240 Companion on Switch | It is the interim bridge used by 4B COMPANION/SETTINGS | Replace tab by tab in 4C-4E; remove the bridge when the last tab is native |
| Core inline Quick Menu builder and `pd_core_quick_items` | Two implementations of the same list | Extract one shared builder during 4C.1, or keep core-only for other frontends and document the split |
| `ui_kit` 24-bit canvas + `pause_ui`/`companion_ui` key-color layers | Three color/alpha conventions; magenta fringes | **5A:** one alpha-aware `ui_kit` surface/presenter for pause and Companion; the launcher keeps the legacy overlay until Launcher 1B |
| `pointerPulse` / `libraryClick` / screen-local focus globals | The same tap can be consumed by different screens | **5A:** one `ui_event` router in `switch/ui/input.c` with a consumed flag; controller focus is still per-screen |
| `host.ini` + core `settings.ini` + `library.txt` + ad-hoc paths | Two settings/path models | One path service and one settings owner per kind |
| `PD_ACTION_SETTINGS_CHANGED` and `pd_core_settings_apply` | Two apply paths | One mutate/persist/apply path |
| `nativePause` / `nativeOverlay` / pause/companion flags | Overlay ownership split across modules | One overlay manager |
| `linux/library.c` legacy drawing (`library_draw`, `library_draw_top`) | Not the Switch UI | Keep as the non-native fallback and the host menu page renderer; never the final Switch UI |
| `switch/spikes/ui_kit` | Obsolete prototype, duplicated fonts and code | **Removed in this audit** |
| `switch/ANDROID_LAUNCHER_CHECKLIST.md` duplicate checklist | Duplicates `planning/PENDING.md` and mixes Spanish headings | Replaced by a pointer to the planning directory |

## 8. Forgotten requirements check

| Requirement | Status |
|---|---|
| Android horizontal fidelity | **New rule; docs reconciled, launcher rail correction queued** |
| No Android-only omissions passed as "not available" | Audited; inventory above |
| Native 720p/1080p, no 320x240 scaling | Launcher, native pause and 4C Companion window use real output size; the remaining Companion tabs are still core 320x240 until 4D-4E |
| Touch in handheld and tabletop, including GBA/GB/GBC | Implemented in `switch_touch_poll`; hardware test pending |
| `.gb`, `.gbc`, `.gba` supported | Intact; `.gb/.gbc/.gba` filters and mGBA core |
| `M_CORE_GB` and `M_CORE_GBA` enabled | Verified in `build.ninja` and symbols |
| `clkrst` 1785 MHz, restore on focus/exit | Implemented; hardware test pending |
| `appletMainLoop`, exit mode, focus pause | Implemented; hardware test pending |
| `Swkbd` guide/cancel/log | Implemented; hardware test pending |
| L3 native pause | Implemented; hardware test pending |
| No ROMs/saves/copyrighted data | No data added |
| No dead buttons / "not available on Switch yet" | String removed; some planned rows are hidden until backend |
| Protected NROs | `AEE97521...` and `F4142344...` untouched |
| Docs updated after every block | This audit updates all planning docs |
| English `switch/` docs | `ANDROID_LAUNCHER_CHECKLIST.md` Spanish heading removed |
| Android MAKEOVER and game options | Inventoried: PLAYER LOOK, RIVAL LOOK, TEXT LOOK, FOLLOWER, RIDE ON, DAY AND NIGHT, HM FREE, EXP SHARE, LEVEL CAP, SHINY ODDS; engines missing |

## 9. Implementation result

- **Launcher literal translation:** `switch/ui/launcher_ui.c/.h` is gone.
  `linux/library_android.c` translates `LibraryFrame`, `LibraryNav`,
  `OptionTitleWindow`, `OptionListWindow`, `QuickViewPills`,
  `LibraryRomRow/Tile`, `CategoryArt`, `ButtonLegend`, `DaisyBackdrop`,
  `GbaText` and `GbaTextMetrics`. Header: SORT, SEARCH, VIEW, REFRESH, HELP;
  ADD omitted (no Horizon picker). Rail: GAMES / TOOLS / SETTINGS. The data
  backend remains `linux/library.c`; touch uses HID and `ui_event`.
- **5A implemented** (`dist/PokeDaisy-NX-companion-5a.nro`): one alpha-aware
  `ui_kit` surface/presenter, `ui_event` pointer/drag router, safe party swap
  with frozen emulation, unified GAME VOLUME/MUTE in `pd_settings`, PARTY
  INFO/EXP/types/gender plus the `pd_party_source` palette hook. Hardware
  validation is pending; 4C.1 is next.
- **4C base:** native floating Companion (879x634 / 1317x950), PARTY with 2x3
  slots and MOVES/STATS/LEARN/INFO summary, SWITCH, native SETTINGS with
  pick-lists, and `L3` integration. EVOLVE/TAKE and rows without a libretro
  backend stay hidden.
- **Code removed:** `switch/spikes/ui_kit` (10 tracked files, obsolete
  prototype), `draw_divider`, `lastSelected`, `ui_kit_dim`, `ui_kit_panel`.
- **Comments fixed:** the Switch header shows five real actions (SORT, SEARCH,
  VIEW, REFRESH, HELP) because ADD is omitted (ROMs go in `roms/`); Android's
  header has six. `headerSel` records the verified Android order and why
  Settings is not a header button (it is the rail section and Android's `Y`
  shortcut).
- **Docs reconciled:** no-rail approval revoked; Android rail required;
  Android-only features inventoried; all planning docs point here.
- **Next code block is 4C.1:** replace the native pause list with Android's
  RING/GRID Quick Menu, reusing `linux/quick_menu.c` geometry and actions.
