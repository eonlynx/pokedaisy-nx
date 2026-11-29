# Android -> Switch parity matrix

Status:

- **DONE**: present and code-verified against `app/`.
- **PARTIAL**: present but differs in layout, rows, icons, animation, focus,
  touch or backend.
- **MISSING**: no Switch implementation.
- **BLOCKED**: Android control can be drawn, but its backend/picker has no
  Switch implementation yet; show the Android blocked/notice state.
- **ANDROID-ONLY**: approved platform difference, not Switch work.
- **LEGACY**: current invented/old implementation to replace and delete.

File/line ownership for Android is in [`AUDIT_100.md`](AUDIT_100.md); behaviour
rules are in [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md).

## 1. Launcher

| Android surface | Code | Switch now | Target |
|---|---|---|---|
| Classic `LibraryScreen` | `LibraryScreen.kt` | PARTIAL: rail, header, pills, list/grid, legend | Exact frames, metrics, colors, animation |
| `LibraryFrame` backdrop | `DaisyBackdrop.kt` | PARTIAL: static blobs/petals | Animated backdrop, cached textures |
| `LibraryNav` rail | `LibraryTools.kt` | PARTIAL: generated icons; widths/centering approximate | `NAV_RAIL_ITEM=76dp`, `NAV_ICON=36`, open block, NEW dot |
| Header SORT | `LibraryScreen.kt:441-452` | DONE: `SORT BY` OptionSelector, marker, CANCEL, exact scrim | Exact pixel button |
| Header SEARCH | `LibrarySearchDialog`/`SearchStrip` | DONE: dialog + strip, live name/file filter (all words, accents), `Swkbd`, clear | Exact pixel button |
| Header VIEW | `LibraryScreen.kt` | DONE | Exact pixel button |
| Header ADD | `LibraryScreen.kt` | DONE: `ADD GAMES` menu; no Horizon picker, clean notice | Keep button; Android Add menu; blocked/dedicated-folder state |
| Header REFRESH | `LibraryActivity.refreshLibrary` | PARTIAL: reload + notices | Result counts/empty/error states |
| Header HELP | `SettingsActivity.HELP` / `DocsReader` | DONE offline: real manual, sections, PREVIOUS/NEXT, history, Atkinson, touch/fling | Full manual reader |
| SETTINGS header | `LibraryScreen.kt:438` sets `showHeader=false`; the rail opens `SettingsActivity` | MISMATCH: current SETTINGS page draws a page header | Remove header on SETTINGS; title/back per `AppPageTitle` |
| Button legend | `LauncherList` + official one-screen decision (`LibraryActivity.kt:1978-1992`) | DONE: exact A/B/X/Y faces; media view uses A PLAY / X LIST / B BACK | Exact legend |
| B on a game | LauncherList: B opens menu (official decision) | DONE | Keep |
| Last-played row | classic `selected = game.playing` white fill | DONE: white last-played row, PLAYING badge | Keep |
| N3DS pill | `LibraryView` order includes N3DS; shown when count > 0 | MISSING (no 3DS backend; hidden when 0) | Add when/if N3DS games exist |
| Classic D-pad | Compose focus, UP via `upTo` | PARTIAL: custom focus graph | Match classic focus or declare LauncherList target |
| Classic search strip | only with non-blank query; hidden on TOOLS | DONE: dialog + strip, live filter | Exact |
| Classic empty texts | exact strings in `LibraryScreen.kt:467-485` | PARTIAL | Exact |
| LauncherList media | dual-screen only | DONE one-screen (approved): cover/fanart + gradient, box art, 3:2 screen, facts, story auto-scroll, touch | ScreenScraper fetcher is the remaining backend |
| QuickViewPills | `QuickViewPills.kt` | DONE: exact stripes, category shadows, open/idle text, 4 dp focus | Exact |
| Rows | `LibraryRomRow` | PARTIAL | Exact 56dp cover, badges, path, menu dots |
| Tiles | `LibraryRomTile` | PARTIAL | Exact cover frame, badges, adaptive 150dp |
| Empty states | `LibraryScreen.kt:467-473` | PARTIAL | Exact empty/search text and window |
| Loading cover | `GameLoadingCover` | MISSING | Dim + rocking ball |
| Long press | `LibraryCard` | DONE: 500 ms opens the game menu | Exact |
| Touch drag/fling | lazy grid/list | DONE: 1:1 drag + momentum on GAMES/TOOLS/SETTINGS/HELP/media story | Exact |
| D-pad focus | Compose focus | PARTIAL | Exact header/rail/pill/card order |
| L/R tabs | launcher keys/Compose | MISSING/PARTIAL | Android's tab/page behavior |
| Sort BY | `LibraryNavigationDialogs.kt` | DONE: exact OptionSelector visual | Exact |
| Search dialog/strip | `LibraryActivity` | DONE | Exact |
| Add menu | `LibraryActivity.addMenu` | DONE visual; picker blocked | Exact menu; picker exception |
| Help manual | `DocsReader` | DONE offline (generated manual) | Online refresh is backend |
| Media/dual page | `LauncherScreen.kt` | DONE one-screen media page | Optional ScreenScraper fetcher |
| Setup/first run | `SetupScreen.kt`/`SetupFlow` | MISSING | Exact flow |
| What's New/support/seasonal | `WhatsNewWindow`, `SupportWindow`, `SeasonalThemeWindow` | MISSING | Exact overlays |
| CO-OP UI | `Coop*` | MISSING/BLOCKED | Exact pages; transport later |

## 2. Game menu and its subdialogs

`romMenuItems()` `LibraryActivity.kt:997-1057`; `LibraryGameMenu`
`LibraryScreen.kt:317-367`.

| Item | Android condition | Switch now | Backend |
|---|---|---|---|
| FAVORITE/UNFAVORITE | always | DONE (two-column/muted styling partial) | favorite store |
| INFO | always | PARTIAL (`GameInfoDialog` is larger) | game facts/media |
| RENAME | always | DONE (`Swkbd`) | file rename |
| REPLACE COVER | always | BLOCKED/muted | CoverPicker/network |
| SET COVER | always | BLOCKED/muted | image picker |
| RESET COVER | manual cover only | BLOCKED/muted (row drawn, clean notice) | cover store |
| LINK PLAY | not GB/GBC/NDS | BLOCKED/muted | `pk_link.c`/UI |
| LOAD SAVE | always | BLOCKED/muted | save picker |
| RESTORE BACKUP | always | DONE/partial picker | backups |
| SAVE EDITOR | GBA/editable DS/Gen5 | BLOCKED/muted | save editor |
| SAVE FOLDER | always | BLOCKED/muted | per-game folder |
| DEFAULT SAVE FOLDER | custom folder | BLOCKED/muted (row drawn) | per-game folder |
| CHEATS | GBA / GBA hack | DONE: master, built-ins, CODES, ADD CODE | `.cheats` store |
| ADD TO HOME | always (Android) | BLOCKED/muted (row drawn; Android-only action) | NCA |
| HIDE | always | DONE | hidden store |
| DELETE | not linked | DONE with confirmation | file delete |

Dialog specifics: two-column widths/row heights (partial), square surface/border
(partial), DropdownMenu anchoring (done), icon set (generated, partial), danger
colors, `opens` return-focus, and full subdialogs remain open. Disabled rows
are drawn muted and a tap shows a clean "not available on Switch yet" notice.

## 3. Library secondary dialogs

| Dialog | Android code | Switch now |
|---|---|---|
| SORT BY | `LibraryNavigationDialogs.kt` | DONE: OptionSelector rows, red marker, CANCEL, 480 dp, 0xE6 scrim |
| Search | `LibrarySearchDialog`/`SearchStrip` | DONE: dialog + strip, live name/file filter (all words, accents), `Swkbd`, clear |
| Add games | `addMenu` | DONE visual: Add Choice rows + CANCEL; Horizon has no picker, each row shows its clean notice |
| HELP/docs | `DocsReader` | DONE offline: generated `docs/manual/` (33 pages/4 sections), contents, PREVIOUS/NEXT, history, Atkinson, touch/fling. No online refresh |
| INFO | `GameInfo.kt` | PARTIAL |
| RENAME | `RenameDialog` | PARTIAL |
| DELETE confirmation | `LibraryActivity` | DONE/partial visual |
| RESTORE BACKUP | `showBackups`/`BackupPick` | PARTIAL |
| LOAD SAVE | `readPickedSave`/`LoadSaveConfirm` | MISSING/BLOCKED |
| SET/REPLACE/RESET COVER | `CoverPicker.kt` | BLOCKED/muted with clean notice |
| PATCH A ROM | `RomPatchFlow.kt` | MISSING/BLOCKED notice |
| SPRITE PACK | `SpritePackFlow.kt` | MISSING/BLOCKED notice |
| Game loading | `GameLoadingCover` | MISSING |
| Setup | `SetupScreen.kt` | MISSING |
| What's New | `WhatsNewWindow.kt` | MISSING |
| Support | `SupportWindow.kt` | MISSING |
| Seasonal theme | `SeasonalThemeWindow.kt` | MISSING |
| Toast/notice/error | `Toast`, `LibraryDialogs` | PARTIAL (native notice, disabled game rows say what is not available) |

## 4. TOOLS

`LibraryTools.kt` `ToolsPage`/`ToolCard`; 8 cards in `LibraryActivity` order:
PATCH A ROM, LINK PLAY, SAVE EDITOR, TRADE SAVES, PAL PARK, POKé TRANSFER,
COLLECTION, SPRITE PACK.

Current Switch: DONE visual cards with generated icons/labels/blurbs, adaptive
columns and focus; all actions are no-ops/blocked. Target: exact card
geometry/shadows/blurbs; every card opens its page (or Android blocked state).
Backends: PATCH (BPS engine), LINK (`pk_link` + UI), EDIT/TRADE/PALPARK/
TRANSFER/COLLECTION (save engines/PKSM), SPRITES (asset tool, platform
exception/blocked).

## 5. SETTINGS

**Phase 4 status:** all 28 Android `Screen` values are present in
`library_android.c`. HOME uses the Android row labels/order in eight groups,
with the DESCRIPTIONS/GROUP TABS rows, live search (tabs hidden while
filtering), group tabs and AboutFooter. BACKUPS/HIDDEN/COVER_ART/FOLDERS use
the real Switch data; HELP opens DocsReader. Other pages draw their rows and
show a clean blocked notice where the Android backend is not linked. The
remaining work is wiring those row actions, not the navigation or surface.

Android `Screen` enum and current status:

| Page | Android rows (source) | Switch now |
|---|---|---|
| HOME | look rows, FF/SPEED, SOUND, SCREEN, LIBRARY, ONLINE, CONTROLS, APP, footer | DONE structure: 8 groups, ~60 rows, search, tabs, footer; backends blocked show notice |
| SPEED | FF MODE, FF MUSIC | PARTIAL: exact rows; values default, actions blocked |
| DISPLAY | STATUS BAR, SHADERS, OVERLAY, LIGHT COMPANION, upright | PARTIAL: rows + page links; backend blocked |
| HOTKEYS | host hotkey rows | PARTIAL: full action list, UNBOUND; capture backend blocked |
| CONTROLS | GAME BUTTONS | PARTIAL: button list; remap backend blocked |
| SHADERS | filters/colors/grid/smoothing | PARTIAL: rows; shader backend blocked |
| FIELD_HUD | parts/layout/look/size | PARTIAL: rows; HUD settings backend blocked |
| QUICK_MENU | style/actions | PARTIAL: style/action rows; backend blocked |
| TOUCH | touch controls layout/look/skins | PARTIAL: rows; editor/skins backend blocked |
| OVERLAYS | built-in/imported overlays | PARTIAL: built-in rows; import blocked |
| FOLDERS | ROMS/SAVES/STATES/BACKUPS | DONE paths + page links |
| ROMS_FOLDERS | folder list/add/remove | PARTIAL: current folder, RESCAN, add blocked |
| SAVES_FOLDER | save folder picker | PARTIAL: current path, picker blocked |
| SAVE_SEARCH | extra save folders | PARTIAL: rows, picker blocked |
| STATES_FOLDER | state folder | PARTIAL: current path, picker blocked |
| BACKUPS | backup folder/list | DONE: real backup names + restore |
| COVER_ART | keys/sync | PARTIAL: local covers list/apply; sync blocked |
| SCREENSCRAPER | account/setup | BLOCKED rows, clean notice |
| HIDDEN | hidden games list/show | DONE: list, SHOW, SHOW ALL |
| ACHIEVEMENTS | RA account/list | BLOCKED rows |
| CHEATS | master/list/toggle + ADD CODE | DONE: real `.cheats`, built-ins and `Swkbd` |
| CHEAT_ADD | type/code/name | DONE: TYPE/CODE/NAME/ADD CODE via `Swkbd` |
| LICENSES | license list | DONE: component/license list |
| HELP | docs reader | DONE: opens DocsReader |
| COOP_PAIR/JOIN/PARTNERS/RELAY | coop pages | BLOCKED rows, clean notice |

Every row's order, value, subtitle, badge, enabled condition, picker and
`opensPage` comes from `SettingsActivity.HomeScreen`/`SubRowsScreen` and
`CompanionSettingsScreen`.

### 5.1 HOME exact order (before the first group)

1. `DESCRIPTIONS` `SHOWN/HIDDEN` (badge SETTINGS_LOOK, subtitle).
2. `GROUP TABS` `SHOWN/HIDDEN` (badge SETTINGS_LOOK, subtitle).

### 5.2 HOME groups and rows

- `FF SPEED` picker (`INFINITE`, `1.5×`…`10×`); `REWIND`; `SPEED OPTIONS`
  (opens SPEED).
- **SOUND:** `GAME VOLUME` slider/popup; `MUTE GAME`; `AUDIO EFFECTS`.
- **SCREEN:** `ASPECT` (WIDE carries BETA); `AUTO ZOOM IN` and `LOOK AROUND`
  only WIDE; `DS CORE`, `DS RESOLUTION` (N/A without GLES3.2+melonDS),
  `DS CPU BOOST` (N/A when unsupported), `DS TOUCH SCREEN` (second screen),
  `DS LAYOUT` (single screen), `HUD`, `HIDE BATTLE MENU` (second screen),
  `BATTLE BUTTONS` (single screen), `DISPLAY OPTIONS`, `COMPANION VIEW`
  (single screen), `FOLD LAYOUT`/`TABLETOP CONTROLS` (fold seen), `COMPANION
  BUTTON` (single screen), `SWAP SCREENS` (second screen), `SINGLE SCREEN`
  (second screen), `THEME` (LIMITED badge), `COMPANION LOOK`, `DARK MODE`
  OFF/ON/AUTO, `FONT` (PIXEL SMALL/PIXEL/SMOOTH/SMOOTH BOLD/SYSTEM),
  `FPS / CPU`.
- **LIBRARY:** `RESUME GAMES`; `GAME NAMES`; `SUPPORTED ONLY`;
  `DUAL-SCREEN LAUNCHER` (second screen); `COVER ART`; `ScreenScraper`
  (feature flag); `FOLDERS`; `HIDDEN GAMES`; `CHEATS`.
- **ONLINE:** `RetroAchievements` (BETA trophy); co-op rows `PAIR`, `PARTNERS`,
  `NEARBY RANGE`, `RELAY`, `RELAY ONLY`, `PLAY TOGETHER ONLY` (shown disabled),
  only with the co-op flag.
- **CONTROLS:** `GAME BUTTONS`; `HOTKEYS`; `QUICK MENU`; `TOUCH CONTROLS`.
- **APP:** `VERSION` (tap checks updates); `BETA UPDATES`; `RUN SETUP`;
  `CRASH REPORTS` (if available); `TIPS`; `LICENSES`; `LANGUAGE`; `DISCORD`;
  `HELP`.
- Footer (inside scroll): `POKéDAISY version · by Lidor Itzhari (@lidor30)`,
  Buy Me a Coffee, Discord, pokedaisy.com.

HOME has an always-visible search box; it filters all rows by every word
(label/value/subtitle/keywords), reinserts group titles, and shows
`NOTHING MATCHES "<query>"`. Group tabs are HOME-only, hidden while searching,
and appear only with `SettingsLook.tabs`, ≥3 groups and ≥400dp landscape.

### 5.3 Page rows

- **SPEED:** `FF MODE` SMART/NORMAL; `FF MUSIC` STEADY/SPED-UP/OFF.
- **DISPLAY:** `STATUS BAR` OFF/GAME/COMPANION; `SHADERS`; `OVERLAY`;
  `LIGHT COMPANION` AUTO/ON/OFF; `COMPANION` AT BOTTOM/UNDER GAME (conditional).
- **SHADERS:** FILTER (NONE/LCD/LCD PAPER/SCANLINES/CRT), GRID
  (SOFT/MEDIUM/STRONG), SMOOTHING (OFF/xBRZ/xBR/SCALEFX, N/A without GLES3),
  GBA COLORS, UNLIT SCREEN, ON COMPANION.
- **HUD:** HUD ON/OFF; LAYOUT/LOOK/SIZE; group SHOW with one row per part
  PARTY, MAP, BALLS, REPEL, PC, BAG, WILD, MOVE_ADVICE; disabled when HUD off.
- **TOUCH:** SHOW, LAYOUT, EDIT LAYOUT, POSITION, COMPANION, SIZE, LOOK,
  COLORS, OPACITY, D-PAD 4/8-WAY, FADE WHEN IDLE, VIBRATION, STRENGTH,
  RESET LAYOUT; SKINS (GBA, GAME BOY, IMPORT, DELETE); EXTRA BUTTONS rows;
  X/Y row for GBA/GB.
- **QUICK MENU:** BUTTON (opens HOTKEYS), STYLE RING/GRID, LABELS, SHOW rows
  for all 15 QuickActions.
- **OVERLAY:** built-in list, imported list (`NONE YET: IMPORT FILE BELOW`),
  REMOVE mode, IMPORT FILE, REMOVE ALL, REMOVE/DONE; confirms.
- **HOTKEYS:** master ON/OFF, one KeyBindRow per `Hotkeys.Action`, RESET TO
  DEFAULTS, `KEY IN USE` clash confirm.
- **GAME BUTTONS:** groups ALL GAMES/DS GAMES/GBA AND GAME BOY, one row per
  `GbaControls.Btn` with subtitle/badge, RESET confirm.
- **FOLDERS:** ROMS FOLDERS, GAME SAVES, ALSO LOOK IN, SAVE BACKUPS, SAVE
  STATES.
- **ROMS FOLDERS:** folder rows with short path/count/REMOVE; CHOOSE/ADD
  FOLDER; RESCAN; scan progress; duplicate Toast.
- **GAME SAVES:** folder summary/list with COPY PATH/CHANGE FOLDER/USE
  DEFAULT; per-file delete confirm; `(EMPTY)`.
- **ALSO LOOK IN:** explanation, extra folders/REMOVE, ADD FOLDER.
- **SAVE STATES:** folder summary/list, COPY PATH, per-file delete.
- **SAVE BACKUPS:** BACKUPS, KEEP PER GAME 1/3/5/10/20/50, folder/CHANGE
  FOLDER/USE DEFAULT/COPY PATH.
- **COVER ART:** RA key/GET KEY, SteamGridDB key/GET KEY, SAVE, CLEAR,
  REPLACE ALL, CoverSyncPanel; manual covers warning.
- **SCREENSCRAPER:** account panel, sign in/out, quota, DOWNLOAD VIDEOS,
  FETCH MEDIA NOW, REPLACE ALL, CoverSyncPanel.
- **ACHIEVEMENTS:** signed-out/signed-in panel, points/offline/TRY AGAIN,
  SIGN OUT, NOTIFICATIONS ACHIEVEMENT/PROGRESS popups.
- **CHEATS:** master, GAME picker, CODES list, empty/loading/no-cheats states,
  ADD CODE, IMPORT FILE, REMOVE/DONE, remove confirm.
- **ADD CODE:** shared CheatAddForm.
- **HIDDEN:** hidden rows/SHOW, SHOW ALL, empty state.
- **LICENSES:** `assets/licenses.txt` sections, fallback GPL text.
- **HELP:** DocsReader (loading/cached/offline, contents, search, images,
  PREVIOUS/NEXT, history).
- **CO-OP PAIR/JOIN:** Emerald-only save list, room/join/nearby panes, QR,
  copy/share, open rooms, IP, status windows, accept confirm.
- **COOP_PARTNERS:** partner rows, UNPAIR confirm, empty.
- **COOP_RELAY:** URL, SAVE, USE BUILT-IN, errors.

Back targets: CHEAT_ADD→CHEATS; HELP history→contents; COOP pair/join→HOME;
HOME tab→Library GAMES; CHEATS/ROMS_FOLDERS one-page→finish; folder pages→
FOLDERS; SHADERS/OVERLAYS→DISPLAY; all others→HOME.

### 5.4 Settings secondary UI

Setup (5 steps), What's New, Support, Seasonal, Game Info, Cover Picker,
Aspect Picker, DS Layout Picker, Patch A ROM, Sprite Pack, Save Editor/Trade/
Pal Park/Transfer/Collection, Link Play, DocsReader. Their exact rows,
empty/error states and dismissal rules are in
[`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md); the Switch currently has only
the launcher-side info/rename/delete/backup/help subsets.

## 6. Companion, Quick Menu and HUD

| Surface | Android | Switch now |
|---|---|---|
| Companion shell/window | `CompanionScreen.kt`, `SidePanel.kt` | DONE: 879x634 / 1317x950 per SidePanel, real alpha, Android frame |
| Tab bar | dynamic order `PARTY, DEX, MAP, ITEMS, BOXES, GUIDE, NUZLOCKE, CARD, STATES, ACHIEVEMENTS`; default `PARTY, DEX, MAP, ITEMS, GUIDE`; max 5 + MORE + SETTINGS; BATTLE takes a slot | DONE: configured bits, max 5, MORE, gear, L/R and HID; BATTLE inserted in battle |
| MORE grid | `MoreScreen.kt` | DONE: 2-column Android-style list of the 10 long labels |
| PARTY | `PartyScreen.kt`, `GbaPartySlot.kt` (6 slots, 3x2/2x3, long-press drag swap) | DONE native: 6 slots, summary (MOVES/STATS/LEARN/INFO), EXP, safe SWITCH |
| DEX/details | `PokedexScreen.kt`, `DexDetailPages.kt` | DONE native: filters/list/types/evolutions/level moves; capture-area list still abbreviated |
| MAP | `MapScreen.kt`, `AreaMapView.kt` | DONE native: real `pd_map_art` page/player tile + PLACES/FLY/TAKE OFF UI; field destinations bridge pending |
| ITEMS/BAG | `ItemsScreen.kt`, `SaveBagScreen.kt` | PARTIAL native: pockets/list/descriptions/USE/GIVE buttons; field action bridge still pending |
| BOXES/PC | `BoxesScreen.kt`, `PcBoxesScreen.kt` | DONE native: box names/grid/species when the core provides `ui->boxes`; empty state otherwise |
| GUIDE | `GuideScreen.kt` | DONE native: page/section/entry text with ui_kit; Atkinson reading text |
| NUZLOCKE | `NuzlockeScreen.kt` | DONE native: host run/area/alive-dead/encounters; edit popups still pending |
| CARD | `TrainerCardScreen.kt` | DONE native: name/ID/time/money/badges/stars/dex/link/trades/battle points; card art optional |
| STATES | `StatesScreen.kt` | DONE native: 10 slots/when/thumbnails from the host |
| ACHIEVEMENTS | `AchievementsScreen.kt` | BLOCKED: clean empty state (no rcheevos backend) |
| Tab availability/labels | 3DS: PARTY/ITEMS/STATES only; unsupported: SETTINGS/ACHIEVEMENTS/MORE; ITEMS becomes CUBE/INVENTORY/POCKETS/PACK/ITEM/BAG, ACHIEVEMENTS becomes CHEEVOS | DONE for the Android labels; user-configurable bar |
| Companion SETTINGS pages | `CompanionSettingsScreen.kt` (HOME, TAB BAR, GAME BUTTONS, HOTKEYS, SHADERS, HUD, QUICK MENU, TOUCH CONTROLS, SPEED, DISPLAY, CHEATS, ADD CODE, TWEAKS, PARTNERS, HELP) | DONE structure: 15 pages; real `pd_settings` rows connected; CHEATS/ADD CODE live, other blocked rows show N/A |
| Quick Menu RING/GRID | `QuickMenu.kt`; RING circular wheel, GRID balanced rows; 55% scrim; 300/220 ms open/close; L3 | DONE native geometry: RING/GRID, 55% scrim, 15 tiles, touch/outside-close and D-pad/A/B |
| Quick actions | `QuickAction`: PC, HEAL, FLY, FLIGHT, FLASH, REPEL, BIKE, ROD, WILD, SAVE_STATE, LOAD_STATE, FF, TURBO, TOUCH_SCREEN, COMPANION; blocked dimmed with reason | DONE 15 rows; FLY/REPEL lists live; TURBO A latches; HEAL/ROD/TOUCH remain blocked |
| HUD parts | PARTY, MAP, BALLS, REPEL, PC, BAG, WILD, MOVE_ADVICE | DONE native with MOVE ADVICE using type effectiveness |
| HUD layouts/looks/sizes | CORNERS/CORNERS 2/RAILS/DOCK; GAME/GLASS/WHITE GLASS/WINDOW; SMALL/NORMAL/LARGE | DONE layout/look/size selection at window resolution; MOVE_ADVICE/battle panels partial |
| Status bar/performance | `GameStatusBar.kt` (OFF/GAME/COMPANION), `PerformanceOverlay.kt` | DONE native: battery bar + OFF/GAME/COMPANION selector + FPS/frame overlay |
| Battle buttons/controls | `BattleButtons.kt`, `BattleControls*.kt` | PARTIAL native battle tab: cards/HP/types/moves/effectiveness; suggestions/INFO detail open |
| Touch controls/editor | `TouchControls*.kt` | PARTIAL: native D-pad/A/B overlay injects keys, PAD SIZE/PAD OPACITY rows; presets/looks/editor blocked |

## 7. Feature/engine matrix

| Feature group | Android | Switch now | Port class |
|---|---|---|---|
| GB/GBC/GBA emulation | mGBA `pk_session`/libretro | DONE via libretro core | portable C |
| DS emulation (melonDS/DSperate/BananaDS) | yes | MISSING | C++ cores + Android host; not linked |
| 3DS emulation (Azahar, optional `n3ds` flag) | `n3ds/` Kotlin + `libpk_n3ds.so` | MISSING/ANDROID-ONLY optional | external core; N3DS pill hidden with no games |
| Save files/backups | yes | DONE/PARTIAL | portable C/Kotlin paths |
| Save states/slots/undo | yes | DONE/PARTIAL | portable C |
| Save editor/trade/Pal Park/Transfer/Collection | Gen3-5 | MISSING | mostly pure Kotlin + save readers; needs C port |
| Link Play (2-4 GBA) | `pk_link.c` | MISSING | portable C, not linked |
| Online co-op | Emerald bridge + network | MISSING/ANDROID-ONLY transport | C bridge portable; transport Kotlin/Android |
| Cheats (GBA/DS) | `pk_cheats`/AR | GBA DONE: engine linked, per-CRC store, UI, built-ins; DS open | portable C / DS-specific |
| RetroAchievements | rcheevos + HTTP | MISSING | rcheevos C portable; host HTTP/JNI missing |
| Fast-forward/rewind/slowmo/game speed/FF music | yes | PARTIAL | host logic; rewind threaded |
| Widescreen/EXPAND/wide camera | `pk_wide*` | PARTIAL (core linked) | portable C |
| Field actions (PC/heal/fly/flight/flash/repel/bike/rod/wild) | yes | PARTIAL | portable C + Kotlin policy |
| TM/HM teaching, EXP share, running shoes, level cap, HM-free, instant text, reusable TMs, quiet patches | yes | MISSING/PARTIAL | ROM patches/calls, portable |
| Day/night, makeover/player look, ride/follower | yes | MISSING/PARTIAL | C renderer + Kotlin art |
| Shaders/filters/LCD/grid/smoothing/overlays | yes | PARTIAL (LCD only) | Android GLES-specific; native renderer needed |
| Touch controls/skins/editor | yes | ANDROID-ONLY phone pad | Compose/Android overlay; UI portable |
| Media/covers/ScreenScraper/SteamGridDB | yes | LOCAL COVERS only | Android network; native HTTP needed |
| ROM import/patch/archives | BPS/SAF/zip/7z | MISSING/BLOCKED | BPS/archive logic pure; SAF replaced |
| Theme/font/language/seasonal | yes | PARTIAL (dark/theme only) | Kotlin UI + prefs |
| Setup/What's New/support | yes | MISSING | Compose UI + prefs |
| Updater/home shortcuts | yes | ANDROID-ONLY/optional | Android services |
| Status bar/battery/performance | yes | MISSING/PARTIAL | host data + Compose UI |
| Second screen/DS bottom/GLES | yes | ANDROID-ONLY/one-screen | Android display/GLES |
| Crash reports/telemetry | yes | MISSING/ANDROID-ONLY | Firebase/Android |
| Audio effects/FF music/volume/mute | yes | PARTIAL | Android audio host + portable call core |

### 7.1 Engine portability (what the Switch can reuse)

- **Already linked in the Switch libretro core:** `pk_call.c`, `pk_flight.c`,
  `pk_wide.c`, `pk_wide_gb.c`, `pk_gb_field.c`, `linux/fly.c`,
  `linux/flight.c`, `linux/flash.c`, `linux/field_items.c`, `linux/wild.c`,
  `linux/gb_field.c`, `linux/polished_field.c`.
- **Portable C but not linked:** `pk_rewind.c`, `pk_link.c`,
  `pk_coop*.c`, `pk_state.c`, `pk_savevf.c`, `pk_host.c`.
- **Portable logic that is Kotlin-only today:** Gen 3/4/5 save reads/edits,
  trade, Pal Park, Poké Transfer, Collection, BPS, archives, cheat
  parsing/store, field-item policy, scenic flight planning, day/night policy,
  game-option policy. These need a C/C++ port or a rewritten host; they cannot
  be linked from Kotlin.
- **Android/JNI-only:** `pokedaisy_jni.c`, `pk_link_jni.c`,
  `pk_coop_lock_jni.c`, `pokedaisy_ra.c`, SAF/URI, `Presentation`, GLES,
  AudioTrack, Firebase, `ShortcutManager`, updater.
- **DS:** melonDS/DSperate are C++ cores with GLES/window/helper-thread
  dependencies; BananaDS is an Android `.so`. Switch needs a separate DS build
  and its own platform layer; DS state formats do not cross cores.

## 8. Legacy

Every `LEGACY` row above maps to [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md):
old `library.c` drawing/input, old `main.c` `pd_menu` pages, invented
`switch/ui/companion_*` and `pause_ui`, core `quick_menu.c` drawing, core
`pd_ui_*`/`pd_library*` drawing, and non-built 3DS/macOS/Windows leftovers.

## 9. Audit confidence

This matrix is based on reading the handwritten UI/logic sources and the
C/C++ sources, and on the generated class/composable inventory. The generated
data tables (`*Gen.kt`, species/text/map tables) were inventoried as data; they
do not define UI behaviour. Rows marked **PARTIAL** without a detailed page
inventory are being completed from the line-by-line audits and will be expanded
in `PORT_PLAN_100.md` phase tasks.
