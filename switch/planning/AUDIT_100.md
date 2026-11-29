# Android 100% audit: inventory, behaviour and gaps

This document is the source-level audit requested before the next code block.
It does **not** describe screenshots. The only specification is
`app/src/main/kotlin/` + `app/src/main/cpp/` of this repository.

It is paired with:

- [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md): exact interaction, focus,
  touch, scroll, animation and overlay rules.
- [`PARITY_GAPS.md`](PARITY_GAPS.md): every Android screen, menu, action and
  engine, with the current Switch status.
- [`PORT_PLAN_100.md`](PORT_PLAN_100.md): the phased, visual-first plan and the
  pre-rendered-texture performance design.
- [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md): files and paths to delete once their
  replacement lands.
- [`APP_INVENTORY.md`](APP_INVENTORY.md): every Kotlin and C/C++ source file
  with its line count, classes/objects/interfaces and `@Composable` count
  (956 Kotlin files, 88 C/C++ files).

## 0. Scope and method

- Kotlin: **956 files**, **410,513 lines**, **862 `@Composable` declarations**.
  Of those, about **205,327 lines are generated/data tables** (`*Gen.kt`,
  tables, species/text/map data). They are inventoried as data sources, not
  manually re-derived. The handwritten UI/logic is concentrated in
  `companion/ui/` (**117 files, 40,800 lines**) and the root app files.
- C/C++: **88 files**, **28,517 lines** under `app/src/main/cpp/`.
- Switch/native: **71 C/H files**, **18,854 lines** under `linux/`, `switch/`
  and the linked `3ds/core/` sources.
- The audit reads the handwritten UI, logic and C/C++ sources line by line and
  uses the generated data files as tables. Every row in
  [`PARITY_GAPS.md`](PARITY_GAPS.md) names the Android file/function that owns
  the behaviour.
- No C/C++ was changed and no build was run in this audit turn.

## 1. Which Android surface is the reference

Android has two launcher presentations:

| Android path | When | Switch reference |
|---|---|---|
| `LibraryActivity.LibraryScreen()` → `LibraryScreen.kt` (`LibraryFrame`, classic rail) | No second display, `dualScreenLauncher` off, setup done | **The Switch target.** One landscape screen. |
| `LibraryActivity.LauncherMainWindow()` + `LauncherSecondWindow()` → `LauncherScreen.kt` (`LauncherMediaPane`, media page) | `prefs.dualScreenLauncher && Screens.hasSecond() && isOnMainDisplay()` | **Android-only dual-screen path.** The Switch is one screen; approved platform difference. The single-screen media content can be offered as an optional page later, but it is not the baseline launcher. |

The current Switch launcher (`linux/library_android.c`) is a **hybrid**: it
uses the classic `LibraryScreen` frame (rail, header, pills, rows/tiles) but
also copies the dual-screen `LauncherList`'s custom cursor, `ButtonLegend`, and
B-opens-menu behaviour. Those are not part of the classic single-screen
`LibraryScreen` path:

- Classic `LibraryScreen` has **no `ButtonLegend`**; the legend belongs to the
  dual-screen `LauncherList`.
- Classic has **no custom D-pad graph**; it uses Compose focus. The explicit
  `launcherKey` graph and the white cursor belong to `LauncherList`.
- Classic gamepad **B does not open the game menu**; the menu opens from the
  dots or a long press. B-on-game opens the menu only in `LauncherList`.
- Classic SETTINGS has **no header** and routes to `SettingsActivity`; the
  launcher list's SETTINGS is a rail section.

**Official decision (approved):** the Switch launcher uses the classic
`LibraryScreen` structure (`LibraryFrame`, left rail, full header, pills,
`OptionListWindow`/`LibraryCard`) **and** adapts the console/dual-screen
`LauncherScreen.kt` interaction to the single Switch screen:

- the exact `ButtonLegend` faces (A/B/X/Y) sit bottom-right; A opens, B opens
  the game menu, X reaches the media page, Y opens settings;
- the white last-played row, console cursor/focus graph, long-press and
  B-opens-menu behaviour are part of the target;
- `X` opens `LauncherMediaPage` (data card + synopsis with auto-scroll)
  adapted to one screen, not a second display.

This is one screen with the console controls, not the Android two-display
presentation: the media page replaces the second-screen `Presentation`. Every
Android control stays visible, including the 16 `romMenuItems` rows, the six
header actions (`SORT`, `SEARCH`, `VIEW`, `ADD`, `REFRESH`, `HELP`), the eight
TOOLS cards and all 28 SETTINGS screens; backend-less actions keep a clean
blocked/notice state. The classic-only rules above are superseded by this
decision. Phase 1 (atlas/caches) and Phase 2A (GAMES + TOOLS) implement it;
Phase 2B/3 add the one-screen media page, Search dialog/strip, SORT selector
and the offline DocsReader; see [`PORT_PLAN_100.md`](PORT_PLAN_100.md) §§2-4.
Phase 5/6 add the Companion shell and the native Quick Menu/HUD/status bar
(§§6-7); Phase 6B removes the 320x240 tab canvas in favour of native
`ui_kit` tab bodies.

## 2. Android module map

### 2.1 Launcher and library

| Area | Android files | Main declarations |
|---|---|---|
| Host and dialogs | `LibraryActivity.kt` (125,841 B) | `LibraryScreen`, `LauncherList`, `LauncherMedia`, `libraryTools`, `romMenuItems`, `RomOptionsMenu`, `LauncherMenuOverlay`, `launcherHeader`, `launcherKey`, `LibraryDialogs`, `showInfo`, `showBackups`, `loadSave`, `refreshLibrary`, `setup` |
| Library composables | `companion/ui/LibraryScreen.kt` (25,133 B) | `LibraryFrame`, `LibraryNav` is in `LibraryTools.kt`, `LibraryCard`, `LibraryRomRow`, `LibraryRomTile`, `LibraryCover`, `LibraryCollection`, `LibraryGameMenu`, `LibraryMenuDots`, `ButtonLegend` |
| Rail, tools, nav | `companion/ui/LibraryTools.kt` (32,418 B) | `LibraryNav`, `ToolsPage`, `ToolCard`, `ToolIcons`, `NAV_RAIL_ITEM=76.dp`, `NAV_ICON=36`, `TOOL_CARD_MIN=300.dp` |
| Header/pills/icons | `LibraryIcons.kt` (22,056 B), `QuickViewPills.kt` (8,899 B), `PixelIcons.kt`, `TabIcons.kt`, `CategoryArt.kt`, `PixelShapes.kt`, `GbaText.kt`, `GbaMenu.kt` | every vector/pixel icon, pills, text metrics, `OptionTitleWindow`, `OptionListWindow`, `OptionLine`, `OptionSelector`, `OptionOverlay`, `OptionButton`, `OptionBadge`, `GbaSlider` |
| Secondary dialogs | `LibraryNavigationDialogs.kt`, `CoverPicker.kt`, `GameInfo.kt`, `RomPatchFlow.kt`, `SpritePackFlow.kt`, `SetupScreen.kt`, `WhatsNewWindow.kt`, `SupportWindow.kt`, `SeasonalThemeWindow.kt`, `Docs*` | sort/search, cover picker, game facts, patch flow, sprite pack, setup, what's new, support, seasonal theme, docs reader |
| Dual-screen media | `LauncherScreen.kt` (35,145 B) | `LauncherMediaPane`, `MediaPage`, `BoxArt`, `Screen`, `FactsWindow`, `Story`, `AutoScroll`, `ButtonLegend` |
| Optional 3DS | `n3ds/` (`N3dsSession`, `N3dsNative`, `Gen6Reader`, saves, battle taps, icons) | Azahar via `libpk_n3ds.so` behind `FeatureFlags.n3ds`; N3DS pill only when such games exist |

### 2.2 Settings

`SettingsActivity.kt` (134,075 B) owns the `Screen` enum:
`HOME, SPEED, DISPLAY, HOTKEYS, CONTROLS, SHADERS, FIELD_HUD, QUICK_MENU,
TOUCH, OVERLAYS, FOLDERS, ROMS_FOLDERS, SAVES_FOLDER, SAVE_SEARCH,
STATES_FOLDER, BACKUPS, COVER_ART, SCREENSCRAPER, HIDDEN, ACHIEVEMENTS,
CHEATS, CHEAT_ADD, LICENSES, HELP, COOP_PAIR, COOP_JOIN, COOP_PARTNERS,
COOP_RELAY`.

Shared row visuals are in `SettingRows.kt` (46,794 B), `SettingIcons.kt`,
`AppPages.kt`, `GbaMenu.kt` (`OptionLine`, `GroupedRows`,
`GroupTitleLine`, `OptionSelector`, `OptionSliderPopup`).

### 2.3 Companion, Quick Menu and HUD

`companion/CompanionSettings.kt` defines
`COMPANION_TABS = PARTY, DEX, MAP, ITEMS, BOXES, GUIDE, NUZLOCKE, CARD,
STATES, ACHIEVEMENTS`, `DEFAULT_COMPANION_TABS = PARTY, DEX, MAP, ITEMS,
GUIDE`, `MAX_BAR_TABS = 5`. The bar is chosen tabs + fillers + `MORE` (when
hidden tabs exist) + `SETTINGS`; during a battle `BATTLE` takes the last chosen
tab's place.

| Area | Android files | Main declarations |
|---|---|---|
| Shell/tabs | `CompanionScreen.kt` (91,861 B) | `CompanionScreen`, tab bar, animated tab content, battle/overlays, `MoreScreen` |
| Settings | `CompanionSettingsScreen.kt` (89,512 B) | `Page` enum: HOME, TABS, BUTTONS, HOTKEYS, SHADERS, FIELD_HUD, QUICK_MENU, TOUCH, SPEED, DISPLAY, CHEATS, CHEAT_ADD, TWEAKS, COOP_PARTNERS, HELP |
| Tabs | `PartyScreen.kt`, `PokedexScreen.kt`, `DexDetailPages.kt`, `MapScreen.kt`/`AreaMapView.kt`, `ItemsScreen.kt`, `BoxesScreen.kt`/`PcBoxesScreen.kt`, `GuideScreen.kt`, `StatesScreen.kt`, `AchievementsScreen.kt`, `TrainerCardScreen.kt`, `NuzlockeScreen.kt`, `MoreScreen.kt` | tab content and sub-pages |
| Quick Menu | `QuickMenu.kt` (55,262 B), `QuickMenuSettings.kt` | `QuickAction` (`PC, HEAL, FLY, FLIGHT, FLASH, REPEL, BIKE, ROD, WILD, SAVE_STATE, LOAD_STATE, FF, TURBO, TOUCH_SCREEN, COMPANION`), `QuickMenuStyle` (`RING`, `GRID`) |
| HUD | `FieldHud.kt` (105,505 B), `GameFieldHud.kt`, `XyFieldHud.kt`, `GameStatusBar.kt`, `PerformanceOverlay.kt`, `BattleButtons.kt` | `FieldHudPart`, `FieldHudLayout`, `FieldHudLook`, `FieldHudSize`; status bar; battle buttons |
| Touch | `TouchControls.kt`, `TouchControlsPage.kt`, `TouchGeometry.kt`, `TouchSkins.kt`, `TouchInputWindows.kt`, `TouchEditorState.kt`, `TouchInputRegions.kt`, `DeltaSkin*` | on-screen controls, editor, skins, input windows |
| Panels/overlays | `SidePanel.kt`, `GameQuickActions.kt`, `ItemToast.kt`, `FeatureTip.kt`, `BattleStyleIntro.kt`, `ExpandIntro.kt`, `GamePicker.kt`, `ItemPartyPicker.kt`, `GbaSlider.kt`, `MonDetailScreen.kt`, `MoveDetailPage.kt`, `MoveLearnUi.kt`, `TradeScreen.kt`, `SaveBagScreen.kt`, etc. | every popup and summary page |

### 2.4 Logic and engines

The handwritten Kotlin logic is inventoried in [`PARITY_GAPS.md`](PARITY_GAPS.md):
`EmulatorEngine`, `PokeDaisyActivity`, `BattleInputController`, `NdsBattleTaps`,
`NdsBottomScreen`, the Gen 1/2/3/4/5 readers, `SaveStates`, `SaveBackups`,
`SaveFileEdits`, `RomPatcher`/`BpsPatch`/`RomArchive`, `Cheats`, `RetroAchievements`,
`Fly`/`Flight`/`FlightArea`/`FieldItems`/`Flash`/`TmTeach`/`ExpShare`/
`GameOptionPatches`, `PlayerLook`/`Makeover`, `ScreenShaders`, `AudioEffects`,
`FfMusic*`, `CoverArtSync`/`ScreenScraperClient`/`SteamGridDbClient`, `Coop*`,
`HomeShortcut`, `AppUpdate`.

`app/src/main/cpp` has the portable engines:

| Engine | Files | Switch today |
|---|---|---|
| mGBA / portable API | `pk_api.cmake`, `pk_host.c`, `pk_session.c`, `pk_state.c`, `pk_rewind.c`, `pk_savevf.c`, `pk_call.c`, `pk_perf.h` | linked (GB/GBC/GBA) |
| Wide/EXPAND | `pk_wide.c/.h`, `pk_wide_gb.c`, `pk_wide_games.h` | linked |
| Field actions | `pk_flight.c/.h`, `pk_flight_vehicles.h`, `pk_gb_field.c`, `linux/fly.c`, `linux/flight.c`, `linux/flash.c`, `linux/field_items.c`, `linux/wild.c`, `linux/gb_field.c` | partly linked |
| Cheats | `pk_cheats.c/.h` | not built in the Switch NRO |
| Link / co-op | `pk_link.c/.h`, `pk_link_jni.c`, `pk_coop*.c/.h` | not built in the Switch NRO |
| DS | `nds/*`, melonDS/DSperate/BananaDS | not built (mGBA only) |
| Achievements | `pokedaisy_ra.c`, `third_party/rcheevos` | not built |
| JNI/session | `pokedaisy_jni.c`, `pk_session.c` | Android host only; not portable as-is |

Portable C already linked through the Switch libretro core:
`pk_call.c`, `pk_flight.c`, `pk_wide.c`, `pk_wide_gb.c`, `pk_gb_field.c`,
`linux/fly.c`, `linux/flight.c`, `linux/flash.c`, `linux/field_items.c`,
`linux/wild.c`, `linux/gb_field.c`, `linux/polished_field.c`.

Portable C not linked yet: `pk_state.c`, `pk_savevf.c`, `pk_host.c`,
`pk_rewind.c`, `pk_cheats.c`, `pk_link.c`, `pk_coop*.c`.

Kotlin-only logic that needs a C port: Gen 3/4/5 save editors/trade/Pal Park/
Transfer/Collection, BPS/archives, cheat parsing/store, scenic-flight planning,
day/night and game-option policy. Android/JNI-only: SAF/URI, `Presentation`,
GLES, AudioTrack, Firebase, shortcuts, updater, network/accounts. DS is a
separate C++ stack (melonDS/DSperate/BananaDS) not linked on Switch.

## 3. Android-only paths

These are code paths, not guesses:

- Document pickers / SAF: `registerForActivityResult(OpenDocument())`,
  `CreateDocument`, `OpenDocumentTree` in `LibraryActivity`, `SettingsActivity`,
  `SaveEditorActivity`, `CoverPicker`.
- Second screen / presentation: `SecondScreenHolder`, `Screens`,
  `DualScreenPresentation`, `LauncherSecondWindow`, `LauncherMediaPane`.
- Android intents/network: browser, Discord, updater, ScreenScraper,
  SteamGridDB, RetroAchievements' HTTP client, co-op sockets/relay.
- Android home shortcuts: `HomeShortcut`.
- Phone on-screen gamepad: `TouchControls`, `TouchInputWindows`, `DeltaSkin`.
- Android services: `AudioEffects`, `GameClickSound`, `TouchHaptics`,
  `CrashReports`, `TelemetryStore`, `AppUpdate`.

They remain Android behaviour; the Switch plan marks each as an approved
platform difference, an optional native backend, or a blocked state with a
clean notice.

## 4. The current Switch surface (short)

- Launcher: `linux/library_android.c` is a partial classic translation:
  rail/header/pills/list/grid/legend, Sort, Search via `Swkbd`, two-column game
  menu, help page, ToolsPage cards, one grouped Settings page, host sub-pages.
- Companion: `switch/ui/companion_ui.c`, `companion_party.c`,
  `companion_settings.c` draw a Switch-authored shell; `pd_ui` state is linked
  but its Android presentation is not.
- Quick Menu: `switch/ui/pause_ui.c` is an interim list, not Android RING/GRID.
- HUD: `linux/hud.c` is the 320x240 pixel HUD, not Android `FieldHud`; it is
  still the live HUD.
- DS, Link Play, Co-op, Cheats, Save Editor/Trade/Pal Park/Transfer/
  Collection, Achievements and ScreenScraper are not Switch features yet.

### 4.1 Duplicate stacks found

1. **Two launchers:** `library.c` (old 640x360 UI + data backend) and
   `library_android.c` (native). The old fallback removes the rail and uses
   different layouts; the backend cannot be deleted wholesale.
2. **Two Companions:** `switch/ui/companion_*` and the core `pd_ui*` drawing;
   both share `struct pd_ui` state.
3. **Two pause menus:** `pause_ui.c` and core `quick_menu.c` (disabled on
   Switch, still linked for labels/fallback).
4. **Three settings implementations:** `companion_settings.c`, launcher
   `library.c` rows + host rows in `main.c`, and the old in-game `pd_menu`.
5. **Two game menus/legends:** native `library_android.c` and old
   `library.c`.

### 4.2 Current launcher interaction notes

- Header: SORT, SEARCH, VIEW, REFRESH, HELP (no ADD). `Swkbd` search.
- GAMES: A play, B menu, Y SETTINGS; X/L/R/START/SELECT/MENU are currently
  no-ops; no in-app quit path.
- TOOLS cards all draw; `library_native_tool_run()` always returns false.
- SETTINGS is one grouped page; VERSION not focusable; CONTROLLER not
  steppable; SAVES FOLDER/KEYBOARD/HOTKEYS open legacy 320x240 `pd_menu` pages.
- HELP is a static controls list, not the manual.
- Game menu shows all rows; seven are muted no-ops (REPLACE/SET COVER, LINK,
  LOAD SAVE, SAVE EDITOR, SAVE FOLDER, CHEATS).
- Touch: 1:1 drag without fling; tap action deferred to release; long-press
  context menu not implemented in native launcher; right-click ignored.
- Present: cached clean frame; full texture upload only on redraw; host pages
  compose over a dimmed cached frame.

The exhaustive row-by-row status is [`PARITY_GAPS.md`](PARITY_GAPS.md);
deletion candidates are [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md).
