# Hardware test

Checklist for the physical Switch. The goal is to turn "it builds" into "it
works" and to keep a record of every failure.

> Current NRO: dist/PokeDaisy-NX-android-classic-7a.nro, SHA-256
> 79F82FD5AACCF6B3D53A6C356E2140D064B7A10C2AD891EC1FAEF040E380DE04. The
> Phase 6D + 7A checks below are new; items marked pending still apply.

## NROs

| NRO | Use | SHA-256 |
|---|---|---|
| `dist/PokeDaisy-NX-android-classic-7a.nro` | Phase 6D + 7A: live items/party/fly/repel, PixelSmall, CHEATS | `79F82FD5AACCF6B3D53A6C356E2140D064B7A10C2AD891EC1FAEF040E380DE04` |
| `dist/PokeDaisy-NX-android-classic-6c.nro` | Phase 6C: dex/map/battle/move-advice/turbo/pad bridges (protected) | `19323B725BD3D0D8D5BC5452236CCD17F6890B0B30DBD36ED79A250D717059FE` |
| `dist/PokeDaisy-NX-android-classic-6.nro` | Phase 6B: native Companion tabs, no 320x240 rescale (protected) | `B1F0ECE5ECD88431955D2BCB40E88E916EC320655FDC34DC41CD8C7B7E83DCFE` |
| `dist/PokeDaisy-NX-android-classic-5.nro` | Phase 6: native Quick Menu, HUD/status bar, touch pad (protected) | `B720A43ECE8BAE56F3BC4748C6196B7D6C07DC6F4619BEC22FA37B20A142DE4E` |
| `dist/PokeDaisy-NX-android-classic-4.nro` | Phase 5: Companion shell, 10 tabs, 15 settings pages (protected) | `AD9F24567824DA44378A8FE10F6A7D15FF44AFCD645CBFEF0A556AF048F4974C` |
| `dist/PokeDaisy-NX-android-classic-3.nro` | Phase 4: 28 SETTINGS screens, HOME search/tabs/footer, game subdialogs (protected) | `1FBFA0D1C27A694C13767A2A250C6250A4A6722D8B38A48BFE7B99854620BF9C` |
| `dist/PokeDaisy-NX-android-classic-2.nro` | Phase 2B/3: media page, search, sort, DocsReader, pills/focus (protected) | `02161206952BEA0C080682123A5A332E69219279868428471129AC1D35E6818C` |
| `dist/PokeDaisy-NX-android-classic-1.nro` | Phase 1/2A: atlas, panel/tool caches, full header/menu (protected) | `6156C45A41BB680E427F7B332DFD3388FD9EDF8F47360AD7829B53ED52A93787` |
| `dist/PokeDaisy-NX-launcher-classic.nro` | Launcher literal translation: `library_android.c`, rail, TTF, HID | `448F65CE88415D19445095469781A588DB08CF3BC58D7DD48AA2B8AFEF13180B` |
| `dist/PokeDaisy-NX-companion-5a.nro` | Companion 5A: alpha presenter, touch drag, safe swap, PARTY polish | `5A4D61B604C36E4466592E16194BE68FE0383D9BAF7ECCB789A6C5A46FB9624C` |
| `dist/PokeDaisy-NX-companion-4c.nro` | Companion 4C: native floating window, PARTY, SETTINGS | `FD3FE047780F7B95DAD0738B48A00A85B035CF30FE8FD9E9D1FE065DDD834058` |
| `dist/PokeDaisy-NX-pre4c-audit.nro` | Pre-4C cleanup build (same behavior, dead code removed) | `DC3A1BC267988DFFE27457E96DFD67858D6EEEBDED11398BD974E1FBCAF80B08` |
| `dist/PokeDaisy-NX-companion-4b.nro` | Companion 4B: native pause menu + hardening (protected) | `AEE97521CE0F466F8A50D3C8455F003931E9E281173F4BCDAE1B8A5877BDAD02` |
| `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` | Previous TTF launcher + core | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` |
| `dist/PokeDaisy-NX-daisy-launcher.nro` | Previous pixel launcher | `3377B350503111E79C2D9121BB05DEC8244A6C114D8D1AFD9EDF54B3520B361A` |
| `dist/PokeDaisy-NX-mGBA-base.nro` | mGBA base without launcher/clock | `BB64E04F57CA95304D0321A6C128633A88D4DCBBD6FFF6127F59ABBCCE9B16BE` |
| `dist/PokeDaisy-NX-mGBA-lto.nro` | mGBA + LTO | `907DF694B1663BA8CBBF0018CE6127059914736161DAF0A404BC293395344865` |

Copy the NRO to:

```text
sdmc:/switch/pokedaisy/pokedaisy.nro
```

## Before starting

- [ ] Back up `sdmc:/switch/pokedaisy/saves/` and `states/`.
- [ ] Test ROMs: one `.gba`, one `.gb`, one `.gbc`. Do not commit them.
- [ ] Local covers in `sdmc:/switch/pokedaisy/covers/` (once SET COVER exists).
- [ ] Launch with **title takeover** (hold R over an installed game and choose
  the NRO) for memory and `clkrst`.
- [ ] Have `nxlink -s` or stderr access for logs.
- [ ] Note the Switch model, firmware, mode (handheld/tabletop/dock), and NRO.

## 1. Boot and launcher

- [ ] Boots without a black screen.
- [ ] `[clock] CPU ... -> 1785 MHz (boost)` on stderr.
- [ ] Launcher detects the resolution: 1280x720 handheld, 1920x1080 dock.
- [ ] Top bar shows flower, `POKÉDAISY`, and six buttons (SORT, SEARCH, VIEW, ADD, REFRESH, HELP); the left rail shows
  `GAMES / TOOLS / SETTINGS` with the generated icons.
- [ ] Sort, list/grid, refresh, and help respond.
- [ ] SORT opens NAME / LAST PLAYED / DATE ADDED and the list follows the pick.
- [ ] HELP opens the DocsReader contents; B or the back row leaves it.
- [ ] B opens the two-column game menu with icons; the live rows act, the muted rows do not (yet).
- [ ] TOOLS cursor movement is fluid.
- [ ] Pills ALL/FAV/RECENT/GB/GBC/GBA/DS/HACKS with correct counts.
- [ ] List and grid show cover/title/path/save.
- [ ] `A` opens a game; `B` opens the menu; `Y` opens SETTINGS.
- [ ] D-pad/stick and touch navigate; no double tap. A game row is white only
- [ ] Drag up/down inside GAMES: the list/grid follows 1:1; a drag on a card does not launch it.
- [ ] The DaisyBackdrop petals are visible in light and dark mode.
  while GAMES owns the cursor.
- [ ] TOOLS: eight cards (PATCH A ROM, LINK PLAY, SAVE EDITOR, TRADE SAVES,
  PAL PARK, POKé TRANSFER, COLLECTION, SPRITE PACK) with generated icons;
  one cursor, scroll, touch; cards without a backend do nothing.
- [ ] SETTINGS: grouped rows; DARK MODE/THEME redraw the backdrop; LEFT/RIGHT
  changes values; A opens SAVES FOLDER/KEYBOARD/HOTKEYS; B returns to GAMES.
- [ ] Game menu: FAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE, DELETE.
- [ ] DELETE asks for confirmation and deletes.
- [ ] RESTORE BACKUP lists real backups and restores with confirmation.
- [ ] HIDE removes the game; SHOW ALL brings it back.

## 1.1 Phase 2B/3 checks

- [ ] `X` on GAMES opens the media page: cover/fanart backdrop with the dark
  vertical gradient, box art down the left, title window, 3:2 picture, facts
  window and story window.
- [ ] Media facts: `LAST PLAYED` (YYYY-MM-DD or NEVER) and `SAVE` YES/NONE;
  optional `RELEASED`/`DEVELOPER`/`PUBLISHER`/`GENRE`/`PLAYERS`/`RATING` when
  `media/<rom file>/info.json` exists.
- [ ] Media story auto-scrolls smoothly (3 s pause at each end); a drag on the
  story scrolls it and holds that position.
- [ ] Media legend: A PLAY, X LIST, B BACK; touch each entry. LEFT/RIGHT changes
  the selected game; B or X returns to the list.
- [ ] SEARCH opens the Android dialog; the field opens `Swkbd`; typing updates
  the strip and list live; CLEAR empties it; DONE closes.
- [ ] Search matches title/file, every word, case and accents ignored, e.g.
  `pokemon` finds `Pokémon`.
- [ ] SORT BY shows NAME, LAST PLAYED, DATE ADDED, CANCEL; the current row has
  the red left marker; CANCEL/B closes; the list follows the pick.
- [ ] HELP > a page: section, title, summary, headings and body; PREVIOUS/NEXT
  move pages; B goes back through history to contents; drag/fling scrolls the
  body; reading text uses Atkinson.
- [ ] Quick-view pills: open pill has diagonal stripes and a 2 px category
  shadow frame; idle pills use the category colour; the focus ring is thick.
- [ ] Touch a muted game-menu row: a clean "<ACTION> is not available on Switch
  yet" notice appears; ADD GAMES rows show their blocked notices.

## 1.2 Phase 4 checks

- [ ] `Y` opens SETTINGS: HOME shows DESCRIPTIONS, GROUP TABS, eight group
  headers and the Android row labels; AboutFooter is at the bottom.
- [ ] The HOME search field opens `Swkbd`; filtering hides the group tabs and
  matches label/value/subtitle; CLEAR restores the full list.
- [ ] Group tabs filter HOME; `ALL` brings every row back.
- [ ] B on a sub-page returns to HOME; B on HOME returns to GAMES. Touch the
  `B BACK` row too.
- [ ] Visit every screen: SPEED, DISPLAY, HOTKEYS, CONTROLS, SHADERS, HUD,
  QUICK MENU, TOUCH, OVERLAY, FOLDERS, ROMS FOLDERS, GAME SAVES, ALSO LOOK IN,
  SAVE STATES, SAVE BACKUPS, COVER ART, ScreenScraper, HIDDEN GAMES,
  RetroAchievements, CHEATS, ADD CODE, LICENSES, HELP, PAIR, PARTNERS, RELAY.
- [ ] FOLDERS shows the real `roms`/`saves`/`states`/`backups` paths.
- [ ] BACKUPS lists real backups for the selected game; RESTORE asks/works.
- [ ] HIDDEN GAMES lists hidden titles; one unhides and SHOW ALL restores them.
- [ ] COVER ART lists `sdmc:/switch/pokedaisy/covers/*.png`; pick one and check
  the selected game's cover; RESET COVER removes it.
- [ ] HELP opens DocsReader; B returns to SETTINGS.
- [ ] A muted row shows the clean "not available on Switch yet" notice.
- [ ] D-pad/stick moves the white row; drag/fling scrolls the settings list.
- [ ] Game menu INFO shows file/format/support/last played/save/path.
- [ ] RENAME opens `Swkbd` and renames; cancel keeps the name.
- [ ] SET/REPLACE COVER opens the covers page; RESET COVER clears the manual
  cover; RESTORE BACKUP lists names and restores.

## 1.3 Phase 5 Companion checks

- [ ] Open the Companion in game. The window is 879x634 at 720p and 1317x950
  at 1080p, centered, with real transparency and the Android L/R/close chrome.
- [ ] Top bar shows the configured tabs (default PARTY, DEX, MAP, ITEMS,
  GUIDE), MORE and the gear. L/R cycle; each chip and MORE respond to touch.
- [ ] MORE lists all ten: PARTY, POKEDEX, MAP, ITEMS, BOXES, GUIDE, NUZLOCKE,
  CARD, STATES, ACHIEVEMENTS. A opens one; B closes MORE.
- [ ] BATTLE appears in the bar during a battle and leaves after it.
- [ ] PARTY: six slots, summary MOVES/STATS/LEARN/INFO, EXP bar, SWITCH asks
  and swaps safely; B closes the summary first.
- [ ] DEX/MAP/ITEMS/BOXES/GUIDE/NUZLOCKE/CARD/STATES show the real save data
  and accept D-pad, A/B and touch; ACHIEVEMENTS shows the clean blocked state.
- [ ] Gear opens Companion SETTINGS: HOME hub plus TAB BAR, GAME BUTTONS,
  HOTKEYS, SHADERS, HUD, QUICK MENU, TOUCH CONTROLS, SPEED, DISPLAY, CHEATS,
  ADD CODE, TWEAKS, PARTNERS, HELP. B returns to HOME, then closes.
- [ ] Real settings changed in those pages (DARK MODE, THEME, FILTER, HUD,
  QUICK MENU, FF, CHEATS, TWEAKS) persist and apply after closing.
- [ ] Touch drag scrolls each list; no accidental activation after a drag.

## 1.4 Phase 6 Quick Menu/HUD checks

- [ ] L3 opens the Quick Menu at the window's resolution; outside tap closes.
- [ ] `QUICK MENU > STYLE` selects RING and GRID; each layout shows the 15
  actions (PC, HEAL, FLY, TAKE OFF, FLASH, REPEL, BIKE, ROD, WILD, SAVE STATE,
  LOAD STATE, FF, TURBO A, TOUCH SCREEN, COMPANION).
- [ ] D-pad/A/B and touch work; blocked tiles are dimmed and show their reason.
- [ ] FLY/REPEL/HEAL open their submenu; B backs out; unavailable destinations
  show a clean notice.
- [ ] HUD appears over the game without a 256x192/320x240 upscale: PARTY, MAP,
  BALLS, REPEL, PC, BAG, WILD; test all four layouts and four looks and three
  sizes from Companion SETTINGS.
- [ ] Tap MAP/BAG/WILD/party slot opens the native popup; tap outside closes.
- [ ] Status bar shows game/place/money/clock and the Switch battery; unplug
  and replug the charger to see the value change.
- [ ] Touch pad D-pad/A/B over the game drives the core; no double tap and no
  stuck button.
- [ ] GB/GBC/GBA still boot and play with the native HUD on.

## 1.5 Phase 6B native Companion tabs

- [ ] ITEMS: pockets, item list/counts, description and USE/GIVE buttons; no
  320x240 miniature, text is native TTF.
- [ ] DEX: ALL/SEEN/CAUGHT filters, species list and type/status detail.
- [ ] MAP: place, native map panel/cursor and PLACES/FLY/TAKE OFF buttons.
- [ ] GUIDE: page/section/entry text with Atkinson; scroll through long entries.
- [ ] BATTLE: battler cards, HP, types, moves and INFO/SUGGESTIONS.
- [ ] BOXES/CARD/STATES/NUZLOCKE show native panels; STATES shows 10 slots and
  thumbnails when the host exposes them.
- [ ] STATUS BAR cycles OFF/GAME/COMPANION in Companion SETTINGS; performance
  overlay shows FPS/frame time when FPS/CPU is on.
- [ ] Confirm every tab is crisp at 720p and 1080p (no upscaled 320x240 pixel
  block) and that touch/drag still works.

## 1.7 Phase 6D + 7A checks

- [ ] ITEMS: `USE` a Potion and `GIVE` a held item; the party picker dims bad
  targets and the Android outcome text appears.
- [ ] PARTY: `TAKE` removes a held item; `EVOLVE` works for a trade evolution
  (with TRADE EVOS on) and returns to the field.
- [ ] Quick Menu `FLY` lists real visited places and flies there; `REPEL`
  lists the kinds in the bag and uses the pick.
- [ ] MAP `FLY` and `TAKE OFF` use the same live destinations.
- [ ] FONT shows PIXEL SMALL by default; switching to PIXEL OPERATOR changes
  menus, and DocsReader/GUIDE stay Atkinson.
- [ ] Opening/closing pause and Companion quickly never leaves the core
  overlay stuck or two overlays open.
- [ ] CHEATS: create `sdmc:/switch/pokedaisy/cheats/<crc>.cheats`, enable the
  master switch, toggle a code live, and confirm turning it off restores the
  ROM/behaviour.
- [ ] ADD CODE opens `Swkbd`, accepts `82025838 FFFF`-style code, saves it, and
  the row appears ON.
- [ ] The 15 built-ins appear only on Emerald/FireRed/LeafGreen/Ultra Violet;
  test MAX MONEY, 99 MASTER BALLS, WALK THROUGH WALLS (hold B), DOUBLE EXP and
  NO WILD ENCOUNTERS; turning each off restores the game.
- [ ] Launcher SETTINGS > CHEATS and the game menu's CHEATS row open the same
  store and persist after restart.
- [ ] Open a `.gb`, `.gbc` and `.gba` game: all three still boot.

## 1.6 Phase 6C bridge checks

- [ ] DEX detail shows evolutions and level moves for a known GBA game.
- [ ] MAP shows the real region-map page with the player's head/cursor.
- [ ] BATTLE shows `x2` / `x0.5` effectiveness per move; HUD MOVE ADVICE shows
  the best move and multiplier during a battle.
- [ ] Quick Menu `TURBO A` turns on/off and keeps A pressed in the game.
- [ ] Companion SETTINGS > TOUCH CONTROLS changes `PAD SIZE` and `PAD OPACITY`.
- [ ] STATUS BAR OFF/GAME/COMPANION and FPS/frame overlay still work.
- [ ] Verify the still-blocked buttons (ITEMS USE/GIVE, PARTY EVOLVE/TAKE,
  Quick Menu FLY/REPEL destinations) show a clean notice, never a crash.

## 2. `Swkbd`

- [ ] Search opens the keyboard.
- [ ] The "SEARCH GAMES" guide text is visible (if not, apply the change in
  `NATIVE_SWITCH.md`).
- [ ] Type with accents (`Pokémon`) and confirm.
- [ ] Cancel does not change the search.
- [ ] Submitting empty clears the filter.
- [ ] Rename opens with the current name and the cursor at the end.
- [ ] Rename with accents and cancel.
- [ ] Rename to a long name does not break the file.
- [ ] After closing the keyboard, the launcher redraws and no input is stuck.

## 3. Touch

- [ ] Handheld: tap selects, second tap opens; long-press opens the menu.
- [ ] Tabletop: **must** work; if not, apply the `!= Console` fix.
- [ ] Dock: touch disabled (no touch screen).
- [ ] Drag/scroll if implemented.
- [ ] No ghost taps or double activation.

## 4. GB / GBC / GBA

For each game:

- [ ] Loads and displays correctly.
- [ ] Audio without crackle or pitch wobble.
- [ ] 60 Hz movement, no periodic hitch.
- [ ] `POCKET_PERF=1`: ~60 fps, low `late`, stable audio queue.
- [ ] Companion opens with party/bag/dex/map.
- [ ] Quick Menu opens and its actions work.
- [ ] HUD draws at the correct scale.
- [ ] Save the game and restart: the save persists.
- [ ] Save state and load state.
- [ ] Fast-forward and rewind.
- [ ] Hot dock/undock: the picture readjusts without a restart.
- [ ] HOME and return: no save corruption or audio glitch.

## 5. Lifecycle

- [ ] HOME pauses or mutes (depending on `pauseAway`).
- [ ] Returning from HOME resumes without stuck keys.
- [ ] Console sleep and wake.
- [ ] Close from HOME with the game open.
- [ ] Exit from the launcher menu.
- [ ] **No** "The software was closed because an error occurred".
- [ ] The clock returns to its original value on exit.

If exit fails, try `__nx_applet_exit_mode = 1` and an explicit
`appletMainLoop`.

## 5b. Native pause menu (`L3`, 4B)

- [ ] `L3` opens the `PAUSED` window; `L3` closes it.
- [ ] Window is sharp at 1280x720 and 1920x1080, not a scaled 320x240 panel.
- [ ] D-pad/stick moves the selection; `A` activates; `B` closes.
- [ ] Touch selects and activates rows.
- [ ] Field actions (PC, FLY, TAKE OFF, FLASH, REPEL, BIKE, WILD) appear only
  when the game supports them; blocked rows are dimmed with a reason.
- [ ] SAVE STATE / LOAD STATE work; LOAD asks for confirmation.
- [ ] FAST-FORWARD toggles and the game speed changes.
- [ ] COMPANION and SETTINGS open the interim core Companion.
- [ ] LEAVE GAME asks for confirmation and returns to the launcher.
- [ ] The game keeps running behind the panel and receives no input.
- [ ] `[pause] native pause menu ready (1280x720)` on stderr.

## 5c. Native Companion 4C

- [ ] `L3` then COMPANION opens the native window, not the 320x240 core UI.
- [ ] `L3` then SETTINGS opens the native window on SETTINGS.
- [ ] Window is 879x634 at 720p and 1317x950 at 1080p, centered, over a 0x8C dim.
- [ ] PARTY/SETTINGS tabs, gear, L/R hints, X, B and tap outside close.
- [ ] PARTY: six slots, icons, nicknames, levels, HP bars, statuses, held items.
- [ ] Summary: MOVES / STATS / LEARN; SWITCH picks another slot and swaps.
- [ ] EVOLVE/TAKE are absent, not dead.
- [ ] SETTINGS: GAME, FF/SPEED, SOUND, GAMEPLAY, SCREEN, COMPANION, APP.
- [ ] FF SPEED/REWIND/LCD/VOLUME/MUTE change the host and survive a restart.
- [ ] DARK MODE redraws the native window; VIEW/HUD/FLY settings apply.
- [ ] Pick-lists, HUD SHOW and TAB BAR modals work with D-pad, A/B and touch.
- [ ] Game input stays masked while the window is open.

## 5d. Companion 5A: alpha, touch drag and safety

- [ ] Window and pause panel have no magenta fringes on corners, text shadows or rounded edges.
- [ ] PARTY: drag the LEARN list with a finger; it scrolls.
- [ ] SETTINGS: drag the long list with a finger; it scrolls and rows remain selectable.
- [ ] Launcher: drag the list/grid with a finger; it scrolls.
- [ ] `L3` pause: drag the row list; all rows reachable.
- [ ] Open the Companion and confirm the game is frozen behind it; close and confirm it resumes.
- [ ] PARTY SWITCH: swap two Pokémon, close, save in-game, reopen; the order persists.
- [ ] PARTY INFO: species, nature, held item, friendship, experience, status.
- [ ] GAME VOLUME/MUTE in SETTINGS change the audio immediately and survive a restart.
- [ ] `[companion] open`, `[party] swapped` and `[companion] closed` appear on stderr.

## 5e. Launcher literal translation

- [ ] The launcher has the wide `LibraryFrame` rail: GAMES / TOOLS / SETTINGS,
  with the open item as a white block.
- [ ] Quick-view pills: ALL, FAVORITES and RECENT always present, even at 0;
  GB/GBC/GBA/DS/HACKS only when non-empty.
- [ ] List rows show title, path, favourite/save and PLAYING when the game is
  the last played.
- [ ] The A/B/Y legend is centred and its entries are touch targets.
- [ ] Header SORT, SEARCH, VIEW, REFRESH, HELP; ADD absent (no picker).
- [ ] `OptionTitleWindow`, `OptionListWindow`, pills, rows/grid, CategoryArt,
  ButtonLegend and DaisyBackdrop match the Android composables.
- [ ] Text uses Pixel Operator at `GbaTextMetrics` sizes with the 3-copy
  shadow, sharp at 720p and 1080p.
- [ ] Header icons come from the ImageVector paths (Sort, Search, View,
  Refresh, Help), not custom shapes.
- [ ] SEARCH opens `Swkbd`; REFRESH rescans; HELP opens the help page.
- [ ] Touch: rail, header, pills, rows/grid, menu dots and drag all respond.
- [ ] B opens the game menu; DELETE asks for confirmation.
- [ ] SETTINGS (rail) opens the settings page; TOOLS explains the `roms/`
  path; no dead rows.

## 6. Native Companion (once it exists)

- [ ] Window 879x634 handheld and 1317x950 dock.
- [ ] 0x8C dim; game still visible.
- [ ] Tabs max 5 + gear; MORE; L/R.
- [ ] X closes; tapping outside closes.
- [ ] PARTY: slots, summary, MOVES/STATS/LEARN.
- [ ] SETTINGS: groups and rows; changes persist.
- [ ] BAG/DEX/MAP/GUIDE.
- [ ] BATTLE/STATES/BOXES/CARD/NUZLOCKE.
- [ ] Touch and controller; no empty tabs.
- [ ] The game does not receive input while the overlay is open.

## 7. SET COVER (once it exists)

- [ ] `covers/` is created automatically.
- [ ] PNG and JPG are listed.
- [ ] Thumbnail and name.
- [ ] Choosing a cover updates the list.
- [ ] RESET restores the original.
- [ ] Restart keeps the choice.
- [ ] A corrupt file does not break the launcher.

## 8. CHEATS (Phase 7A)

- [x] Master switch OFF applies nothing.
- [x] Load the game's `.cheats` file.
- [x] Toggle ON/OFF live.
- [x] The save is backed up first.
- [x] The 15 built-in GBA cheats appear only for compatible games.
- [x] An unknown cheat does not break the core.

## 9. Save editor / trade / Pal Park / Poké Transfer (once it exists)

- [ ] Detect Gen 3/4/5 saves.
- [ ] Backup before writing.
- [ ] Edit and save; the game loads the save.
- [ ] Trade between two saves.
- [ ] Pal Park GBA -> DS.
- [ ] Poké Transfer DS -> DS.
- [ ] Rules and loss messages.
- [ ] Rollback if the second save fails.

## 10. Link play / melonDS (once it exists)

- [ ] LINK PLAY 2 games.
- [ ] LINK PLAY 4 games.
- [ ] Trade in the Cable Club.
- [ ] Battle.
- [ ] Record mixing.
- [ ] melonDS: `.nds` loads, touch screen, audio, save, states.

## 11. Variables and logs

| Variable | Use |
|---|---|
| `POCKET_PERF=1` | Every 5 s: frames, core ms, work ms, late, Hz, pacing, audio |
| `POCKET_AUDIO_SAMPLES=512/1024/2048` | Buffer A/B |
| `POCKET_PACE_HZ=59.7275/60` | Pacing A/B |
| `POCKET_RENDERER=software/accelerated` | Renderer A/B |
| `POCKET_NO_VSYNC=1` | No vsync |
| `POCKET_CORE_LOG=1` | mGBA warnings |

On hardware, launch with `nxlink -s` to see stderr.

## 12. Result record

Template:

```text
Date:
Switch / firmware:
Mode: handheld / tabletop / dock
NRO / SHA-256:
Game:
Result: OK / FAIL
What failed:
Log:
```

Record failures in `switch/planning/PENDING.md` or an issue, not only in chat.
