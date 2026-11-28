# Android launcher checklist

Reference: `app/src/main/kotlin/com/pokedaisy/app/` (`LibraryActivity.kt`,
`LauncherScreen.kt`, `companion/ui/LibraryScreen.kt`, `QuickViewPills.kt`,
`LibraryTools.kt`, `GbaMenu.kt`, `DaisyBackdrop.kt`, `theme/`) and the two
reference screenshots.

> This file is the launcher-specific subset. The live status, priorities and
> schedule are in [`planning/README.md`](planning/README.md) and
> [`planning/PENDING.md`](planning/PENDING.md).

## Hito 1 (current native launcher)

- [x] Full-width rounded top bar with flower, `POKéDAISY`, five line-icon buttons
      that work on Horizon: sort, search, list/grid, refresh, help. The Android
      `+` is omitted until a real Horizon file picker exists.
- [x] Filter pills with counts: ALL, FAVORITES, RECENT, GB, GBC, GBA, DS, HACKS,
      each in its Android colour, with star/clock icons.
- [x] List view: cover thumb, large title, secondary path, three-dot menu,
      gold selected border/fill.
- [x] Grid view: large cover, title, save disk icon, gold selected border.
- [x] Light/dark palettes from `OptionColors`/`DaisyBackdrop`; theme selector in
      the launcher settings overlay.
- [x] Floating `A OPEN / B OPTIONS / Y SETTINGS` legend.
- [x] Native 1280x720 / 1920x1080 canvas, TTF PixelSmall/PixelOperator, cached
      glass panels, HID touch and controller input.
- [x] Sort selector (NAME / LAST PLAYED), matching Android's sort picker.
- [x] Search through the Switch `Swkbd`, wired to `library_native_set_search`
      and the real filtered game list.
- [x] Game options menu with only actions that have a real backend:
      FAVORITE/UNFAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE, DELETE.
      Opens with B, the `⋮` button, or a ~400 ms touch hold; closes with B or
      outside; D-pad/stick + A and touch selection.
- [x] RENAME and SEARCH use the native Switch `Swkbd`.
- [x] DELETE asks for confirmation and removes the ROM file.
- [x] RESTORE BACKUP lists the real `pokedaisy-backups` files and restores one.
- [x] HIDE removes the game from the list; HIDDEN GAMES > SHOW ALL in the
      launcher settings restores them.
- [x] SETTINGS overlay exposes THEME/DARK MODE and HIDDEN GAMES (when any).
- [ ] The other Android game-menu entries are not shown because their backend
      is Android-only or not implemented on Switch: REPLACE/SET/RESET COVER,
      LINK PLAY, LOAD SAVE, SAVE EDITOR, SAVE FOLDER, CHEATS, ADD TO HOME.
- [ ] TOOLS (PATCH A ROM, LINK PLAY, SAVE EDITOR, TRADE SAVES, PAL PARK,
      POKÉ TRANSFER, COLLECTION, SPRITE PACK) is not shown: none is wired in
      Switch yet. Fulldex has reusable engines for CHEATS, SET COVER, TRADE
      SAVES and PAL PARK/POKÉ TRANSFER; see `planning/REUSE.md`.
- [ ] The full Android Settings pages (emulator/Companion, shaders, HUD, touch,
      controls, achievements, coop) belong to the in-game Companion on Switch;
      they are not duplicated in the launcher.
- [ ] NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED badges.
- [ ] Touch drag scrolling and momentum; current: tap + wheel/buttons.
- [ ] Animated DaisyBackdrop petals/blobs; current: cached static art.
- [ ] Launcher media page from the dual-screen launcher: fanart/screenshot
      background, logo, box art, screenshot/video, facts, story auto-scroll.
- [ ] ScreenScraper media/sign-in (optional on Switch; local covers first).
- [ ] Haptics/click sounds.
- [ ] Add games / file picker on Switch (the Android document picker has no
      direct Horizon equivalent).
- [ ] Start/Menu quit and full controller focus traversal.
- [ ] SET COVER / RESET COVER: next launcher feature. It uses a dedicated
      `covers/` folder and a visual picker; the backend is not connected yet.
      Fulldex has a reusable PNG/JPG loader (`ImportArt`, `stb_image`).

## Rules

- Android `app/` is the visual and behavioural specification.
- The current TTF launcher is the **classic subset**, not full parity. Launcher 1B
  (PixelSmall default, three-copy shadow, exact pixel frames, animated backdrop,
  badges, full ToolsPage and the `X` media page) is pending; see
  [`planning/LAUNCHER_UI.md`](planning/LAUNCHER_UI.md).
- `linux/library.c` is the data/actions backend (`library_native_*`); its old
  `library_draw`/`library_draw_top` is not the Switch UI.
- Keep `M_CORE_GB`, `M_CORE_GBA`, mGBA performance, `clkrst` and HID intact.
- TTF: PixelSmall/PixelOperator for the UI; Atkinson only for long reading
  (story/docs) or the optional smooth font.
- Panels are glass over a cached blurred DaisyBackdrop; no dot grid.
