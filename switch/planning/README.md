# PokeDaisy NX — living plan

This directory is the entry point for the Switch port. It does not replace the
code or the area-specific documents.

## Current block: Phase 6D + 7A live bridges and CHEATS

This block closed the remaining field bridges (ITEMS USE/GIVE, PARTY
TAKE/EVOLVE, live Quick-Menu/MAP FLY and REPEL), made PixelSmall the default
font with a FONT switch, and put one owner over the native overlays. It
linked `pk_cheats` with per-CRC `.cheats` files, a master switch, ADD CODE
through `Swkbd` and the 15 built-in GBA cheats. It produced
`dist/PokeDaisy-NX-android-classic-7a.nro` (15,797,632 bytes, SHA-256
`79F82FD5AACCF6B3D53A6C356E2140D064B7A10C2AD891EC1FAEF040E380DE04`),
0 undefined symbols. `classic-6c` (`19323B72...`), `classic-6`
(`B1F0ECE5...`), `classic-5`, `classic-4`, `classic-3`, `classic-2`,
`classic-1` and every protected NRO are untouched.

- **Phase 2B:** `X` opens the one-screen `LauncherMediaPage`: cover/fanart
  backdrop with the Android gradient, box art, title window, 3:2 picture,
  `FactsWindow`, auto-scrolling story and `A PLAY / X LIST / B BACK`; touch and
  `media/<rom>/info.json` facts supported.
- **Phase 3:** Android `SORT BY` selector, `SEARCH` dialog/strip with live
  name/file filtering (all words, accents ignored) through `Swkbd`, offline
  `DocsReader` generated from the real `docs/manual/` (33 pages, 4 sections),
  exact quick-view stripes/shadows, 4 dp focus ring and clean blocked notices.
- **Phase 4:** all 28 Android SETTINGS screens; HOME with its two look rows,
  eight groups, ~60 rows, search, group tabs and AboutFooter; real FOLDERS/
  BACKUPS/HIDDEN/COVER data; HELP opens DocsReader; INFO/RENAME/COVER/RESTORE
  game dialogs.
- **Phase 5:** Android Companion window (879x634 / 1317x950), dynamic 10-tab
  bar (max 5 + MORE + gear, BATTLE in combat), PARTY native, the other tabs
  through real `pd_ui`/`pd_snapshot` content, and 15 Companion settings pages.
- **Phase 6:** native RING/GRID Quick Menu with the 15 actions and FLY/REPEL/
  HEAL submenus, window-resolution HUD (8 parts/4 layouts/4 looks/3 sizes),
  status bar with Switch battery, and a D-pad/A/B touch pad that injects keys.
- **Phase 6B:** ITEMS, DEX, MAP, GUIDE, BATTLE, BOXES, CARD, STATES and
  NUZLOCKE are native `ui_kit` views; Status Bar OFF/GAME/COMPANION and the
  FPS/frame overlay are wired.
- **Phase 6C:** DEX evolutions/level moves, real map art/player tile, battle
  and HUD MOVE ADVICE type effectiveness, TURBO A, pad size/opacity.
- **Phase 6D:** live ITEMS USE/GIVE, PARTY TAKE/EVOLVE, Quick-Menu/MAP
  FLY and REPEL, PixelSmall default, FONT selector, one overlay owner.
- **Phase 7A:** `pk_cheats` linked, per-CRC `.cheats`, master switch,
  ADD CODE via `Swkbd`, 15 built-in GBA cheats, live Companion/launcher/menu
  CHEATS pages.
- **Open:** full battle suggestions, save editor/trade/Pal Park/Transfer/
  Collection,
  achievements/TOOLS backends and hardware validation.

Read the audit first:

| Document | Contents |
|---|---|
| [`AUDIT_100.md`](AUDIT_100.md) | Scope, method, full module/class inventory, reference-surface decision, current Switch duplicates |
| [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md) | Exact layout, focus, touch, drag/fling, long-press, overlay, animation and navigation rules |
| [`PARITY_GAPS.md`](PARITY_GAPS.md) | Every Android screen/menu/dialog/feature with Switch status |
| [`PORT_PLAN_100.md`](PORT_PLAN_100.md) | Visual-first phased plan and pre-rendered texture/PNG performance design |
| [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md) | Duplicate stacks, deletion candidates and verification gates |

## Governing rule

**Maximum fidelity to Android `app/` in landscape, 100% target.** The Switch UI
must look, behave and be structured like Android's single-screen landscape UI.
The only accepted differences are Horizon OS limits and the fact that the
Switch is always one landscape screen. `app/` is the only truth; screenshots
are diagnostics, never layout specifications.

**Android's UI is always drawn.** Every control, row, menu entry and page is
present even before its engine is linked. A missing backend shows the Android
blocked/notice state or a neutral shared notice; it never removes or crops the
control. See `ANDROID_PARITY.md` rule 14.

**Nothing is hand-drawn.** Every icon, bitmap, palette and shape is generated
from `app/` by a checked-in generator or ported from the actual composable. No
hand-written matrices, no invented shapes, no custom backgrounds.

## Reference surface

**Official decision:** the Switch launcher uses the classic `LibraryScreen`
structure (`LibraryFrame`, left rail, full header, pills, `OptionListWindow` /
`LibraryCard`) **and** adapts the `LauncherScreen.kt` console experience to the
one Switch screen:

- exact A/B/X/Y `ButtonLegend` bottom-right: A opens, B opens the game menu,
  X reaches the media page, Y opens settings;
- white last-played row, console cursor/focus graph, long-press and
  B-opens-menu;
- `X` opens `LauncherMediaPage` (data card + synopsis auto-scroll) as a
  one-screen adaptation, replacing the Android second-screen Presentation.

The Android dual-screen `Presentation` is a platform difference; all other
controls stay visible, including the 16 `romMenuItems` rows, six header
actions, eight TOOLS cards and 28 SETTINGS screens. Backend-less actions show
the clean blocked/notice state. Recorded in `AUDIT_100.md` §1.

## Current status

| Item | Value |
|---|---|
| Branch | `switch/daisy-launcher` |
| Last code | `32517faf` - Phase 6D + 7A live bridges and CHEATS |
| Latest test NRO | `dist/PokeDaisy-NX-android-classic-7a.nro` |
| Latest test SHA-256 | `79F82FD5AACCF6B3D53A6C356E2140D064B7A10C2AD891EC1FAEF040E380DE04` |
| Previous NROs | `classic-6` `B1F0ECE5...`, `classic-5` `B720A43E...`, `classic-4` `AD9F2456...`, `classic-3` `1FBFA0D1...`, `classic-2` `02161206...`, `classic-1` `6156C45A...`, `launcher-classic` `448F65CE...` (protected) |
| Undefined symbols | 0 |
| Hardware | pending |
| Audit | complete in `AUDIT_100.md` / `PARITY_GAPS.md` |

What exists: classic launcher shell, rail/six-action header/pills/list/grid,
A/B/X/Y legend, SORT BY selector, search dialog/strip with live accent-
insensitive filtering, `ADD GAMES` menu, full 16-row game menu with generated
icons (unsupported rows visible/muted/notice), one-screen X media page with
facts and auto-scrolling story, offline DocsReader (real manual), all 28
SETTINGS screens with HOME search/tabs/footer, real FOLDERS/BACKUPS/HIDDEN/
COVER data, INFO/RENAME/COVER/RESTORE dialogs, cached TOOLS cards, Android
Companion window with 10 native tabs/MORE/gear/15 settings pages, native
RING/GRID Quick Menu, window-resolution HUD/status bar/touch pad, DEX/map/
battle/MOVE-ADVICE bridges, 60 fps pacing, drag/fling/long-press, animated-safe
backdrop cache, GB/GBC/GBA, saves/states/backups, FF/rewind.

What is missing: bag USE/GIVE action bridge and Companion popups, Quick
Menu/HUD/touch editor, DS, Link Play, co-op transport, cheats, save editor/
trade/Pal Park/Transfer/Collection, achievements backend, shaders/overlays,
themes/fonts/language, setup, media/network. See `PARITY_GAPS.md`.

## Next: 100% plan

The full plan is in [`PORT_PLAN_100.md`](PORT_PLAN_100.md). Summary:

1. **Phase 1 - renderer/assets/performance (landed):** RGBA tool atlas, panel
   cache, pre-rendered TOOLS cards. Open: glyph atlas and dirty-rect upload
   telemetry.
2. **Phase 2 - classic GAMES (2A/2B landed):** frame, rail, header, pills,
   cards, badges, touch/fling/long-press and the X media page. Open: exact
   screen-by-screen shadow geometry.
3. **Phase 3 - launcher secondary UI (mostly landed):** Sort, Search
   dialog/strip, Add menu, offline Help manual, blocked notices. Open: full
   game subdialogs and TOOLS backends.
4. **Phase 4 - full SETTINGS (landed):** all 28 screens, HOME search/group
   tabs/footer, real folders/backups/hidden/covers and DocsReader. Open: row
   backends.
5. **Phase 5 - Companion shell/tabs (landed):** dynamic bar, MORE, all ten
   tabs through pd_ui, 15 settings pages. Open: action bridge/popups.
6. **Phase 6 - Quick Menu/HUD/touch (landed):** RING/GRID, 15 actions, native
   HUD/status bar and D-pad/A/B pad. **6B:** native Companion tabs, zero
   320x240 rescale. Open: full dex/map/battle detail and field bridges.
7. **Phase 7 — backends:** cheats, save tools, Link Play, achievements, DS,
   co-op, ROM patch/import, shaders/overlays, themes/fonts/language, setup,
   media/network.
8. **Phase 8 — legacy removal** per `LEGACY_REMOVAL.md`.
9. **Phase 9 — hardware/performance.**

## Project rules

- `app/src/main/kotlin/` is the visual, structural and behavioural
  specification, in landscape.
- **No UI from scratch.** Port the composable/drawable/vector/pixel asset or
  reuse a C/C++ renderer that matches Android; adapt to native 720p/1080p.
- **The code is the single source of truth.** Captures/feedback are
  diagnostics. When they disagree with `app/`, find the code path and port it.
- **Nothing is hand-drawn.** Generate assets from `app/` (`gen_icons.py`,
  `gen_tool_icons.py`, `gen_library_icons.py`, ImageVector path data) or port
  the composable.
- **One architecture.** One renderer, input/focus/touch model, path/save
  service and data model. No duplicate UIs.
- **UI first, backend second.** All Android UI lands before the engine; actions
  are gated with the Android blocked/notice state.
- **At most one build per turn.** Zero when no C/C++ changed.
- **At most one successful build per turn**; failed builds may be retried.
- **HID touch** on every Android touch surface (handheld and tabletop).
- **Protected NROs:** never overwrite `PokeDaisy-NX-companion-4b`,
  `PokeDaisy-NX-pre4c-audit` or `PokeDaisy-NX-daisy-launcher-ttf`.

## Naming

- **Phase 4 / Milestone B**: native floating Companion and pause/settings.
- **Launcher 1B**: visual parity and the optional media page.
- **Milestone C**: tools (cheats, save editor, trade, Pal Park/Transfer).
- **Milestone D**: Link Play and DS.
- **Milestone E**: extras (PKSM-Core Gen 4/5, forwarders, RA/cloud/media).

## Index

| Document | Contents |
|---|---|
| [`AUDIT_100.md`](AUDIT_100.md) | 100% source/class inventory, method, reference surface, duplicate stacks |
| [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md) | Exact Android interaction/touch/focus/scroll/overlay rules |
| [`PARITY_GAPS.md`](PARITY_GAPS.md) | Exhaustive Android-to-Switch status matrix |
| [`PORT_PLAN_100.md`](PORT_PLAN_100.md) | Phased 100% plan and pre-render/PNG performance design |
| [`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md) | What to delete, when, and what to keep |
| [`APP_INVENTORY.md`](APP_INVENTORY.md) | Every Kotlin/C++ source file, line count, classes and composables |
| [`ANDROID_PARITY.md`](ANDROID_PARITY.md) | Governing rule, Android ledger, approved differences |
| [`STANDARDIZATION.md`](STANDARDIZATION.md) | One renderer/input/path/data standard |
| [`SCHEDULE.md`](SCHEDULE.md) | Work order and dependencies |
| [`DONE.md`](DONE.md) | Completed work, commits, artifacts |
| [`PENDING.md`](PENDING.md) | Everything pending |
| [`HARDWARE_TEST.md`](HARDWARE_TEST.md) | On-console checklist |
| [`LAUNCHER_UI.md`](LAUNCHER_UI.md) | Launcher visual reference and history |
| [`LAUNCHER_AUDIT.md`](LAUNCHER_AUDIT.md) | Earlier launcher audit (superseded by `AUDIT_100.md`/`PARITY_GAPS.md` where they disagree) |
| [`RESEARCH.md`](RESEARCH.md) | Research still open |
| [`NATIVE_SWITCH.md`](NATIVE_SWITCH.md) | Switch native calls audit |
| [`REUSE.md`](REUSE.md) | Cross-project reuse ledger |
