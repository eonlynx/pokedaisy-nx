# Android UI behaviour specification

Source of truth: `app/src/main/kotlin/`. This page records the behaviour that
the native renderer must reproduce exactly. Layouts, dimensions and line
references are in [`AUDIT_100.md`](AUDIT_100.md) and
[`PARITY_GAPS.md`](PARITY_GAPS.md).

## 1. Global drawing rules

- **Design grid:** `GbaTextMetrics` `u`; a GBA pixel. Main text is
  `m.u * 1.25`/`lineHeight` (`GbaText.kt`), secondary text is `small.u * 1.0`.
  Rows use `m.rowHeight` (about `lineHeight + 2u`), `OptionLine` adds
  `u * ONE_LINE_ROW_EXTRA` on one-line rows.
- **Text shadow:** `GbaText` draws the shadow three times (right, down,
  diagonal) then the glyphs; `shadow = Color.Transparent` disables it.
- **Pixel corners:** `PixelRoundedShape(u * 3)`/`drawPixelRoundRect` step in
  whole GBA pixels. No smooth Compose corners.
- **OptionColors (classic, light/dark):**
  - page `#F7F6FB` / `#12141C`
  - title fill `#FFFFFF` / `#262B34`
  - list fill `#E0DFDF` / `#1D2128`
  - row selected `#FFFFFF` / `#353C49`
  - label `#575656` / `#CDD1D9`; label shadow `#BCBBB4` / `#3A404B`
  - value `#CB0707` / `#FF6A5C`; value shadow `#E0A564` / `#6E2A22`
  - muted `#8C8C94` / `#8F95A3`; muted shadow `#D6D6D6` / `#2C313A`
  - new badge `#2F9E44` / `#3FAF57`; favorite `#E0A010` / `#F2C24A`
  - image well `#20242C` / `#0C0E12`
  - title layers: light `#63737B` + `#CED6D6` (2u,1u), dark `#0B0D11` +
    `#465061` (2u,1u)
  - list layers light: `#293131` 1u, `#8C8CCE` 1u, `#736B84` 2u,
    `#DED6DE` 1u, `#FFFFFF` 2u; dark: `#050608` 1u, `#6F6FB8` 1u,
    `#3B3653` 2u, `#242932` 1u, `#2D333E` 2u.
  - `GbaMenu.kt:99-274` holds the complete palette and theme/skin overrides.
- **Shadows/frames:**
  - `OptionTitleWindow`/`OptionListWindow`: multi-layer pixel frames, radius
    2u; the title window has 2 layers, the list window 5.
  - `LibraryCard` uses `OptionListWindow` plus `gbaFocusRing`; selected/focused
    fill is `rowSelected`.
  - `ButtonLegend`: 4-step glow at 7% black, 2u drop shadow at 25%, 94% title
    fill, layered frame, radius 3u (`LauncherScreen.kt:675-717`).
  - `DaisyBackdrop`: page + 3 radial blobs (55%/50% colour, 0 at edge), 1dp
    dots every 12dp at 9%, six logo petals at 16% light / 11% dark
    (`DaisyBackdrop.kt:38-118`).
- **Overlays:** `OptionOverlay` is a full-screen `#E6000000` scrim, 16dp
  padding, the window swallows taps, tapping the scrim dismisses, B/BACK
  dismisses the newest, focus is trapped and returns to the opener
  (`GbaMenu.kt:859-947`).

## 2. Classic launcher (`LibraryScreen.kt`)

### 2.1 Frame

- `BoxWithConstraints`, `wide = maxWidth >= maxHeight`.
- Wide: `LibraryNav(vertical = true)` on the left; tall: bottom bar. Switch is
  always wide.
- Header `OptionTitleWindow`: padding start/end/top 16dp; logo `m.lineHeight`;
  title `POKéDAISY` (or empty on compact). Header gap `m.u * 8` when the
  section is TOOLS/SETTINGS or a catalog exists, otherwise `m.u * 4`.
- Content is the section page; overlays are drawn over the frame.

### 2.2 Header actions

Order, left to right (`LibraryScreen.kt:441-452`):

1. SORT (`LibraryIcons.Sort`), opens SORT BY.
2. SEARCH (`Icons.Filled.Search`), opens search.
3. VIEW (`LibraryIcons.ViewList`/`GridView`), toggles list/grid.
4. ADD (`Icons.Filled.Add`), opens the add menu.
5. REFRESH (`Icons.Filled.Refresh`), refreshes.
6. HELP (`LibraryIcons.HelpOutline`), opens the manual.

Each is an `OptionButton`-style pixel button (`LibraryHeaderIcon`); a tap
calls its action; focus draws the focus ring. On Switch, ADD has no system
picker: keep the control and show the Android-equivalent notice/blocked state
instead of removing it.

SETTINGS has **no header** in the classic frame (`LibraryScreen.kt:438`,
`showHeader = section != SETTINGS`); the rail item opens `SettingsActivity`.
Compact (`<600.dp`) hides the title text, keeping the logo. The classic
`LibraryScreen` has **no ButtonLegend**; the legend is a `LauncherList`
(dual-screen) element.

> Current Switch mismatch: it draws the dual-screen legend and opens the game
> menu on B while otherwise using the classic frame. The reference must be
> chosen explicitly (classic single-screen or LauncherList) and the extra
> removed or completed.

### 2.3 Rail (`LibraryNav`)

- GAMES / TOOLS / SETTINGS; 32/36px generated icons over labels; open item is
  a white block with a red label; the rail frame is on the page-facing side;
  first item top 16dp; NEW dot when a tool is new.
- Tap selects; D-pad up/down moves; right enters the page; A selects; B leaves
  the page (or the library).
- `NAV_RAIL_ITEM=76.dp`, `NAV_ICON=36` (`LibraryTools.kt:196-205`).

### 2.4 Pills

- `QuickViewPills`/`LibraryView` order: ALL, FAVORITES, RECENT, GB, GBC, GBA,
  DS, **N3DS**, HACKS. ALL/FAVORITES/RECENT always; console/kind pills only
  when their count is non-zero, so N3DS is hidden until a 3DS backend exists.
- Colours: `#4A5670`, `#E0A010`, `#2F7FD8`, `#8A8A94`, `#F5C524`, `#6A35A8`,
  `#1FB8AA`, `#D9302E`; stripe colours one step darker.
- Active pill gets a diagonal stripe tile, a 1u white-ish frame and a focus
  ring; label colour white on the active colour; star (FAVORITES) and clock
  (RECENT) icons.
- `LibraryProjection.shown`: ALL/FAVORITES/RECENT always, console/HACKS only
  when count > 0. Counts are drawn after the label.
- Touch tap selects; D-pad left/right moves visible pills; down enters the
  list; up goes to header.

### 2.5 Cards, list and grid

- `LibraryCollection`: `LazyVerticalGrid(GridCells.Adaptive(150.dp))` or
  `LazyColumn`, padding start/end/bottom 16dp, `m.u*4` gaps.
- `LibraryRomRow`: cover height 56dp, 6u gap, title, favorite star, save icon,
  PLAYING text, NEW/BLOCKED/NOT SUPPORTED/PARTIALLY SUPPORTED badges, path in
  muted; menu dots at the right.
- `LibraryRomTile`: square cover, badges on the cover's top-left, title +
  favorite/save below.
- Tap plays; long press opens the game menu; the cursor is a focus ring and a
  white fill. Classic also fills the **last-played** row (`selected =
  game.playing`); the launcher list uses only its custom cursor and sets
  `selected=false`.
- Classic **B does not open the menu**; the menu is opened by the dots or a
  long press. The dual-screen `LauncherList` maps B to the menu.
- `LibraryCard` (`LibraryScreen.kt:69-93`) uses `combinedClickable`: long
  press and click.

### 2.6 Classic focus

- No custom key graph: Compose focus traversal.
- Sort owns `focus.header`; the selected pill owns `focus.views`; a card's
  `upTo()` returns those requesters so UP from the first row reaches the
  header/pills (`LibraryScreen.kt:397-405,420-424,89`).
- The rail has no explicit focus requesters; it follows composition/geometric
  focus. This is why the dual `launcherKey` graph must not be mixed with it.

### 2.7 Scroll and fling

- The grid/list is a Compose lazy list: finger drag scrolls 1:1, release
  flings with momentum, stops at the end, no scrollbar.
- Focused items auto-scroll into view; UP from the first row routes to the
  header/pills; focus order follows layout.
- Long press then move is a scroll, not a tap; touch slop applies.

### 2.8 Dual-screen `LauncherList` key graph (Android-only path)

This is the explicit graph in `launcherKey` (`LibraryActivity.kt:1591-1721`);
it is **not** the classic `LibraryScreen` Compose traversal.

| Key | List | Header | Pills | TOOLS | Rail |
|---|---|---|---|---|---|
| UP | previous row | no-op | to header | previous row / header at first | previous place |
| DOWN | next row | to pills else games | to games | next row / bar at last | next place |
| LEFT | grid previous column; list page −6 | previous button (clamp) | previous view | previous column; first → rail in landscape | previous/no-op |
| RIGHT | grid next column; list page +6 | next button (clamp) | next view | next column | content/next |
| A/Enter/Start | play | press | to games | open tool | open place |
| B | menu | back to list | to games | close TOOLS | leave rail |
| X | swap (ScreenScraper) | swap | swap | swallowed | swallowed |
| Y | Settings | Settings | Settings | Settings | Settings |
| L1/R1 | page ±6 | no-op | no-op | swallowed | swallowed |
| SELECT | sort | sort | — | swallowed | swallowed |
| BACK | exits | leaves TOOLS/rail | — | exits | leaves |

Rules: short last grid row selects the last game; UP from the top row goes to
pills if present else header; LEFT leaves for the rail only from header button
0/first pill/grid column 0 (a one-column list LEFT pages instead); DOWN leaves
for the bottom bar only in portrait; BACK on TOOLS/rail clears and swallows the
key-up; menu UP/DOWN wrap, LEFT/RIGHT clamp, A picks, B closes, other keys
swallowed.

### 2.9 Empty/loading

- No catalog: `state.emptyText`; a view with no games uses
  `libraryEmptyViewText(view)`; a search with no matches uses
  `"No games match your search."` (`LibraryScreen.kt:467-473`).
- `GameLoadingCover`: dim + rocking Poké Ball while a game loads; blocks input.

## 3. Library menus and dialogs

### 3.1 Sort

`LibraryNavigationDialogs.kt:15`: `OptionSelector("SORT BY",
LibrarySort.entries, current, { it.label })`. Options/order from
`LibraryPreferences.kt:10`: `NAME`, `LAST PLAYED`, `DATE ADDED`. Current row is
white + red ◀; tapping picks and closes; CANCEL last; B/scrim closes; focus
starts on the current choice.

### 3.2 Search

`LibrarySearchDialog` (max 520dp, title SEARCH) + `SearchStrip`: field
placeholder `SEARCH GAMES`, leading magnifier, keyboard immediately; `CLEAR`
clears, `DONE` dismisses; typing filters live by label/file name, all words,
accent-insensitive. The strip appears only when the query is non-blank
(`SEARCH: query` + `CLEAR`) and is hidden on TOOLS in the classic frame; the
dual launcher list keeps it on TOOLS. On Switch the system keyboard is the IME;
the visible dialog/strip must match Android when a query is active.

### 3.3 Game menu (`romMenuItems` / `LibraryGameMenu`)

Exact order and conditions (`LibraryActivity.kt:997-1057`):

1. `UNFAVORITE`/`FAVORITE` (pixel star), toggles.
2. `INFO`, opens `GameInfoDialog`.
3. `RENAME`, opens rename dialog/IME.
4. `REPLACE COVER`, opens `CoverPicker` (online/remote).
5. `SET COVER`, opens the image picker.
6. `RESET COVER`, only after a manual cover.
7. `LINK PLAY`, only when extension is not `gb`, `gbc`, `nds`.
8. `LOAD SAVE`, opens the save import picker.
9. `RESTORE BACKUP`, opens the backup pick list.
10. `SAVE EDITOR`, for GBA or editable DS/Gen 5.
11. `SAVE FOLDER`, per-game folder picker.
12. `DEFAULT SAVE FOLDER`, only when a custom folder is set.
13. `CHEATS`, opens the CHEATS page for that ROM.
14. `ADD TO HOME`, Android shortcut.
15. `HIDE`, hides the game.
16. `DELETE`, danger red, only when not a linked folder; confirmation.

`LibraryGameMenu` (`LibraryScreen.kt:317-367`): Material `DropdownMenu`
anchored at the dots, square surface, 1u border. Two columns when upright or
when `itemHeight * items.size + 16dp > screenHeight - 32dp`; half split
`(items+1)/2`; down the first column then the second; 1u divider; DELETE is last
bottom-right. Row height `max(48dp, lineHeight+16dp)`; icon 24dp; danger rows
use the value red; `opens` rows return the cursor to the opener.

### 3.4 Add menu

`OptionSelector` title **ADD GAMES**, order (`LibraryActivity.kt:629-636`):
`ADD A ROM FILE`, `ADD A ROMS FOLDER`, `MANAGE ROMS FOLDERS`, `PATCH A ROM`,
then `CANCEL`. Scene: the first two use Android pickers; the third opens
Settings ROMS FOLDERS; the fourth opens the patch picker. On Switch the pickers
are unavailable; keep the entries and show the approved blocked/dedicated-
folder state.

### 3.5 Help

The help button opens the manual (`DocsReader` over `docs/manual`): sections,
search, links, back stack, scroll. On Switch this is the docs-reader phase; the
current controls-only page is not enough for 100%.

### 3.6 Info, backups, covers, save import, patch, sprite pack, setup,
What's New, support, seasonal

Each is an `OptionOverlay`/dialog with the exact title, rows and empty state in
`GameInfo.kt`, `LibraryActivity.kt` (`showBackups`, `readPickedSave`,
`loadSave`), `CoverPicker.kt`, `RomPatchFlow.kt`, `SpritePackFlow.kt`,
`SetupScreen.kt`, `WhatsNewWindow.kt`, `SupportWindow.kt`,
`SeasonalThemeWindow.kt`. Dismissal: scrim tap, B/BACK, CANCEL; focus returns
to the opener. Buttons that need a document picker are blocked on Horizon
until the dedicated-folder picker exists.

## 4. Settings

- `SettingsActivity` is one activity with one `screen` state and **no
  navigation back stack** (`SettingsActivity.kt:133-138`). It has 28 `Screen`
  entries; titles and content routing are explicit `when` blocks.
- In Library-tab mode, wide screens keep the `LibraryNav` rail, the content gets
  16dp padding, and HOME uses the `POKéDAISY` title; narrow screens use the
  bottom bar. Settings text is one step smaller than the Library (`LocalTextStep
  = -1`), while the rail/header keep the library step.
- `GroupedRows`: group titles (red or band), `OptionLine` rows in one column,
  selected/focused row white, label/value columns 58/42, subtitle line in small
  muted text, chevron for `opensPage`, divider when the next row is not a
  header, vertical scroll.
- Row height: `m.rowHeight * 1.2 / gameScale` plus subtitle line or 2u; icon
  rows grow to `iconPixels + 8`. Home keeps its scroll; most pages do not.
- `OptionSelector`: up to 480dp, current choice white + red ◀, CANCEL last,
  D-pad starts on current; `OptionConfirm`: cancel left/confirm right;
  `OptionSliderPopup`: value, −/+, DONE; `OptionTextField`: A/tap starts
  editing, D-pad only rings it.
- A/LEFT/RIGHT steps or opens; B goes back one page. Back targets:
  CHEAT_ADD→CHEATS; HELP docs history→contents; COOP pair/join→HOME;
  HOME tab→Library GAMES; CHEATS/ROMS_FOLDERS one-page→finish; folder
  pages→FOLDERS; SHADERS/OVERLAYS→DISPLAY; all others→HOME.
- HOME has an always-visible search box; it filters every row by all words
  (label/value/subtitle/keywords), reinserts group titles, and shows
  `NOTHING MATCHES "<query>"`. B in the search box returns focus to the first
  row.
- Group tabs: HOME-only, hidden while searching, require `SettingsLook.tabs`,
  ≥3 groups, ≥400dp landscape; they are touch-only and follow the focused row.
- First D-pad press on HOME focuses the first non-header row; popup focus is
  trapped and returns to the opener; B closes the newest popup first.
- `DESCRIPTIONS` hides subtitles globally; `GROUP TABS` controls the tabs.
- AboutFooter is inside the scroll, not fixed.
- The exact page/row inventory is in [`PARITY_GAPS.md`](PARITY_GAPS.md).

## 5. Companion

- Base order: `PARTY, DEX, MAP, ITEMS, BOXES, GUIDE, NUZLOCKE, CARD, STATES,
  ACHIEVEMENTS`; default bar: `PARTY, DEX, MAP, ITEMS, GUIDE`; max 5 chosen
  tabs beside SETTINGS (`CompanionSettings.kt:512-517`).
- Bar construction (`CompanionScreen.kt:316-351`): `BATTLE` first while a battle
  reads data; then chosen available tabs; then fillers in base order; then
  `MORE` only if tabs remain; `SETTINGS` always last. 3DS games only have
  PARTY/ITEMS/STATES; unsupported games only SETTINGS/ACHIEVEMENTS/MORE.
  Labels change by game (ITEMS → CUBE/INVENTORY/POCKETS/PACK/ITEM/BAG;
  ACHIEVEMENTS → CHEEVOS).
- Chips: text tabs weighted, MORE/SETTINGS are fixed 52dp/40dp icon chips;
  selected white fill, blocked tabs 40% alpha and disabled; L/R wraps and skips
  blocked tabs; L/R hints slide 220ms.
- BACK is a custom newest-first stack (popup → More-return → detail → settings
  parent → close); there is no AndroidX back stack (`CompanionBack.kt`).
- Tab content is `AnimatedContent`: rapid switches cut, loading/waiting
  crossfade, pages zoom, tabs slide horizontally (220ms hints).
- Party: 6 slots, 3×2 or 2×3 by aspect; tap summary, long-press drag swaps.
  DEX: 36/64 split, ALL/CAUGHT/SEEN/NOT SEEN, TYPE/NAME, regional/national.
  MAP: full tab, PLACES/FLY/ME/AREA MAP, HGSS stick/drag. ITEMS: folder tabs,
  list, description, PC/SORT. BOXES: 6×5, PKMN DATA panel, sort/swap. GUIDE:
  34/66 pages. CARD: whole card, tap flips 150ms. STATES: min 3-column grid,
  SAVE/LOAD, long-press DELETE→CONFIRM. ACHIEVEMENTS: tally/filter/list.
  NUZLOCKE: HERE/TEAM/ENCOUNTERS/GRAVEYARD/RULES. MORE: 64u square tiles, max
  4 columns, 6u gaps, TabIcons.
- Side panel/floating window, open/close animation and back behavior follow
  `SidePanel.kt`/`SidePanelState.kt` and `PokeDaisyActivity` wiring.
- Every tab's layout and sub-pages are listed in [`PARITY_GAPS.md`](PARITY_GAPS.md).

## 6. Quick Menu, HUD and touch

- Quick Menu: RING is a circular weapon wheel (stick angle picks a tile);
  GRID is balanced rows of tiles (D-pad). `QuickAction` order: `PC, HEAL, FLY,
  FLIGHT, FLASH, REPEL, BIKE, ROD, WILD, SAVE_STATE, LOAD_STATE, FF, TURBO,
  TOUCH_SCREEN, COMPANION`; unavailable actions are dimmed with a reason;
  WILD/TURBO show OFF state. A full-screen 55% scrim; tap outside closes.
  RING tiles clockwise, constant 10px edge gap, oval when tall, min radius
  1.6× tile; open 300ms staggered cubic ease-out, close 220ms. GRID tiles are
  equalized to the largest, balanced rows (e.g. 9→5+4), 5u gap. RING switches
  to GRID if it does not fit. Fly/repel sub-lists, heal confirm with YES first,
  list UP/DOWN wrap, A picks, B back. `QuickMenu.kt`,
  `QuickMenuSettings.kt`.
- HUD: parts `PARTY, MAP, BALLS, REPEL, PC, BAG, WILD, MOVE_ADVICE`; layouts
  `CORNERS, CORNERS_2, RAILS, DOCK`; looks `GAME, GLASS, WHITE_GLASS, WINDOW`;
  sizes `SMALL, NORMAL, LARGE`; per-part toggles, fades 220/120ms, panels
  MAP/BAG/WILD/SUMMARY, status bar and performance overlay
  (`FieldHud.kt`, `FieldHudSettings.kt`, `GameStatusBar.kt`).
  `GAME` resolves to the game skin or GLASS. CORNERS steps around touch-control
  rects; DOCK falls back to CORNERS when too wide; compact fallback drops
  party/minimap.
- Touch: every touch surface accepts HID touch, drag and tap; on-screen phone
  controls are an approved platform difference, but the editor/settings UI
  still has to be drawn if Android exposes it. See `TouchControls.kt`,
  `TouchGeometry.kt`, `TouchInputWindows.kt`.

## 7. Platform exceptions

These are approved by `ANDROID_PARITY.md`, not missing work:

- Dual-screen launcher/media and second-screen Companion.
- Portrait/fold/book.
- Android on-screen gamepad as a phone affordance.
- Document pickers, Android intents, updater, home shortcuts, Android
  network/ScreenScraper when no switch backend exists.
- Status/navigation bars.

The UI for each Android control still has to be present, with the blocked
state from `app/` or a neutral shared notice.
