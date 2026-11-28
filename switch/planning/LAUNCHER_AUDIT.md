# Android launcher 1:1 audit

> **Superseded in part.** The exhaustive current audit is
> [`AUDIT_100.md`](AUDIT_100.md), [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md)
> and [`PARITY_GAPS.md`](PARITY_GAPS.md). This page remains as the earlier
> launcher-specific history; where it disagrees with the new audit, the new
> audit wins. In particular: TOOLS is now shown visually, ADD stays in the UI
> with a blocked state, and the classic `LibraryScreen` has no ButtonLegend
> (the legend belongs to the dual-screen `LauncherList`).

Scope: `app/src/main/kotlin/com/pokedaisy/app/` and the current Switch native
launcher. This is the launcher-specific audit; the Companion audit is separate.

Status values:

- **Done**: implemented in the current NRO.
- **Partial**: present but not at Android parity.
- **Pending**: has a backend or a planned reusable engine, but no Switch UI yet.
- **Omitted**: impossible on Horizon, or not applicable to a one-screen
  landscape console (portrait, fold, dual-screen, phone touch pad).
- **Optional**: possible, but not required for parity.

## Sections

Android has three library sections:

| Section | Android | Switch now |
|---|---|---|
| GAMES | Library, pills, grid/list, game menu | Done, with classic subset |
| TOOLS | LibraryTools (8 tools) | Not shown yet |
| SETTINGS | Settings pages | **Rail section pending**; the full pages belong to the Companion on Switch |

The parity rule requires Android's landscape layout: a **left
`GAMES / TOOLS / SETTINGS` rail**. The current launcher's no-rail layout and
`Y`-only Settings are an interim deviation, corrected in Launcher 1B. See
[`ANDROID_PARITY.md`](ANDROID_PARITY.md).

## Header and library chrome

| Android item | Source | Switch status |
|---|---|---|
| Sort | `launcherHeader()` / `LibraryHeaderIcon` | **Done**: NAME / LAST PLAYED picker |
| Search | `launcherHeader()` / `SearchStrip` | **Pending 1B**: not in the provided screenshot's header | 
| Grid/list | `launcherHeader()` | **Done** |
| Add games | `launcherHeader()` / document picker | **Done as an instruction**: the + explains the `roms/` path; no picker on Horizon |
| Refresh | `launcherHeader()` | **Done** |
| Help | `launcherHeader()` | **Done** as control help |
| Settings | Rail / `launcherKey` | **Done**: header gear opens SETTINGS; desktop keeps the rail |
| POKéDAISY logo/title | `OptionTitleWindow` | **Partial**: flower + text, not the exact layered window |
| Filter pills | `QuickViewPills.kt` | **Done**: ALL/FAV/RECENT/GB/GBC/GBA/DS/HACKS with counts and colours |
| Button legend | `ButtonLegend` / `FaceButton` | **Partial**: text legend, not A/B/X/Y face buttons |
| Animated backdrop | `DaisyBackdrop.kt` | **Partial**: cached blobs/dots; petals/logo animation pending |
| Library card frames | `LibraryCard`, `OptionListWindow` | **Partial**: native cards, not exact layered frames |
| Grid/list covers | `RomTile` / `RomRow` | **Done** |
| Favourite/save markers | `RomTile` / `RomRow` | **Done** |
| NEW / PLAYING badges | `LibraryCard` / `LibraryGame` | **Pending**: backend has no state yet |
| BLOCKED / NOT SUPPORTED / PARTIAL | `LibrarySupport` | **Pending**: backend has no support state yet |
| Touch drag + momentum | Lazy grid/list | **Pending** |
| Media page (`X`) | `LauncherScreen.kt` | **Pending** (Launcher 1B) |

## Game menu

Reference: `romMenuItems()` in `app/`.

| Item | Android | Switch status |
|---|---|---|
| FAVORITE / UNFAVORITE | Yes | **Done** |
| INFO | Yes | **Done** |
| RENAME | Yes | **Done** with `Swkbd` |
| REPLACE COVER | Yes | **Pending**: SET COVER + local cover picker |
| SET COVER | Yes | **Pending**: dedicated `covers/` picker |
| RESET COVER | Yes | **Pending** |
| LINK PLAY | Yes | **Pending**: `pk_link.c` |
| LOAD SAVE | Yes | **Pending**: custom save picker |
| RESTORE BACKUP | Yes | **Done** with two-step confirmation |
| SAVE EDITOR | Yes | **Pending**: Gen 3 C engine; Gen 4/5 PKSM-Core |
| SAVE FOLDER | Yes | **Pending**: fixed Horizon folder today; custom picker later |
| CHEATS | Yes | **Pending**: `pk_cheats.c` + loader/UI |
| HIDE | Yes | **Done** |
| DELETE | Yes | **Done** with confirmation |
| ADD TO HOME | Yes (Android) | **Optional** on Switch via NCA forwarders |

## TOOLS

Reference: `libraryTools()` in `app/`.

| Tool | Android | Switch status |
|---|---|---|
| PATCH A ROM | Yes | **Pending / not planned**: no Switch C engine yet |
| LINK PLAY | Yes | **Pending**: `pk_link.c`, 2–4 GBA cores |
| SAVE EDITOR | Yes | **Pending**: Gen 3 C; Gen 4/5 PKSM-Core |
| TRADE SAVES | Yes | **Pending**: Gen 3 `pd_trade`; Gen 4/5 `PokemonHub` |
| PAL PARK | Yes | **Pending**: `PokemonHub` + PKSM-Core |
| POKÉ TRANSFER | Yes | **Pending**: `PokemonHub` + PKSM-Core |
| COLLECTION | Yes | **Optional**: combined dex/save collection (PKSM-Core) |
| SPRITE PACK | Yes | **Omitted / not planned**: Android asset tool |

ToolsPage itself is **not shown** yet: no tool is wired in Switch. It should
show only the tools that actually have a backend.

## SETTINGS

Reference: `SettingsActivity.kt`, `SettingsScreen.kt`,
`CompanionSettingsScreen.kt`.

| Setting | Android | Switch status |
|---|---|---|
| THEME / DARK MODE | Yes | **Done** in launcher settings |
| HIDDEN GAMES | Yes | **Done** |
| FONT | Yes | **Pending**: PixelSmall default, PixelOperator option, Atkinson reading |
| GAME NAMES | Yes | **Pending**: no display-name backend on Switch |
| SUPPORTED ONLY | Yes | **Pending**: no support flag yet |
| COVER ART | Yes | **Pending**: SET COVER |
| ScreenScraper | Yes | **Omitted for now**: no network/keys in the Switch build |
| FOLDERS | Yes | **Omitted**: no system file picker |
| CHEATS | Yes | **Pending**: engine exists, UI/loader missing |
| VERSION | Yes | **Pending**: NACP version can be shown |
| LANGUAGE | Yes | **Pending**: core/Companion language support |
| Emulator/Companion settings | Yes | **Companion tab**, not launcher |
| HUD / shaders / touch / controls | Yes | **Companion tab**, not launcher |
| Achievements / co-op | Yes | **Companion tab**, but backend missing on Switch |
| ADD TO HOME | Yes | **Optional** forwarders |

The launcher currently exposes only THEME and HIDDEN GAMES; the full settings
belong to the native Companion, not a duplicate launcher page.

## Removed dead code and strings

The strict audit removed:

- `"Not available on Switch yet"` everywhere.
- Menu entries without a backend were hidden until their engine exists:
  `SAVE FOLDER`, `ADD TO HOME`, `LINK PLAY`, `CHEATS`,
  `REPLACE/SET/RESET COVER`, `LOAD SAVE`, `SAVE EDITOR`. They remain in the
  Android parity ledger, not deleted from the plan.
- Dead icons and menu enums (`icon_plus`, `icon_gear`, old action IDs).
- The earlier invented header `+` and gear were removed, then the Android
  screenshot proved they are real actions; the current header follows that
  screenshot: SORT, VIEW, ADD, REFRESH, HELP, SETTINGS. ADD explains the
  `roms/` path on Switch.

## Landscape verification

Reference: `LibraryScreen.kt:281-293`.

- Android computes `wide = maxWidth >= maxHeight`.
- Wide: `LibraryNav(vertical = true)` — a left rail.
- Tall: `LibraryNav(vertical = false)` — a bottom bar.
- The Switch is always wide/landscape, so the **left rail** is the correct
  Android layout to reproduce.
- The current Switch launcher uses `linux/library.c`, which already has the
  left rail, pills, list/grid and Settings page. `switch/ui/launcher_ui.c` was
  removed; it had no rail and was an interim deviation.
- The native Companion is planned as a landscape floating window with top
  tabs; no `PortraitGrip`, no portrait panel, no bottom phone navigation.

Conclusion: the Switch UI is horizontal-only. It follows Android's
**landscape rail**, not its tall bottom bar.

## Open audit gaps

- The Android landscape rail is not implemented yet; it is required in
  Launcher 1B.
- The exact Android `LibraryCard` layered frames and `QuickViewPills` stripes
  are not reproduced yet (Launcher 1B).
- `LibraryGameMenu` is not yet the two-column icon menu of Android.
- The Android media page and ScreenScraper flow are not implemented.
- Support/status badges need backend fields before they can be shown.
- The full Settings pages live in the native Companion, not a duplicated
  launcher page.
