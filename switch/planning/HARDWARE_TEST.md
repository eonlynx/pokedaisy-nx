# Hardware test

Checklist for the physical Switch. The goal is to turn "it builds" into "it
works" and to keep a record of every failure.

## NROs

| NRO | Use | SHA-256 |
|---|---|---|
| `dist/PokeDaisy-NX-launcher-classic.nro` | Launcher literal translation: `library_android.c`, rail, TTF, HID | `673F17C551813B10217BC54CCCCEE45D892473F7044C8D9546F6AD846C250447` |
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
- [ ] Top bar shows flower, `POKéDAISY`, and five buttons. **Interim:** the
  Android `GAMES / TOOLS / SETTINGS` rail arrives in Launcher 1B.
- [ ] Sort, list/grid, add, refresh, and help respond.
- [ ] Pills ALL/FAV/RECENT/GB/GBC/GBA/DS/HACKS with correct counts.
- [ ] List and grid show cover/title/path/save.
- [ ] Light/dark theme and HIDDEN GAMES.
- [ ] `A` opens a game; `B` opens the menu; `Y` opens settings (Android's
  shortcut; the rail becomes the primary path in Launcher 1B).
- [ ] D-pad/stick and touch navigate; no double tap.
- [ ] Game menu: FAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE, DELETE.
- [ ] DELETE asks for confirmation and deletes.
- [ ] RESTORE BACKUP lists real backups and restores with confirmation.
- [ ] HIDE removes the game; SHOW ALL brings it back.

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

## 8. CHEATS (once it exists)

- [ ] Master switch OFF applies nothing.
- [ ] Load the game's `.cheats` file.
- [ ] Toggle ON/OFF live.
- [ ] The save is backed up first.
- [ ] The 15 built-in GBA cheats appear only for compatible games.
- [ ] An unknown cheat does not break the core.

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
