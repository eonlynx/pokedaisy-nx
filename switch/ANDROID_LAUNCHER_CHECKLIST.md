# Android launcher checklist

Reference: `app/src/main/kotlin/com/pokedaisy/app/` (`LibraryActivity.kt`,
`LauncherScreen.kt`, `companion/ui/LibraryScreen.kt`, `QuickViewPills.kt`,
`LibraryTools.kt`, `GbaMenu.kt`, `DaisyBackdrop.kt`, `theme/`) and the two
reference screenshots.

## Hito 1 (current native launcher)

- [x] Full-width rounded top bar with flower, `POKéDAISY`, six line-icon buttons
      in the Android order (sort, search, list/grid, add, refresh, help).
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
- [x] Game options menu in the Android `romMenuItems` order and conditions:
      FAVORITE/UNFAVORITE, INFO, RENAME, REPLACE COVER, SET COVER, RESET COVER,
      LINK PLAY, LOAD SAVE, RESTORE BACKUP, SAVE EDITOR, SAVE FOLDER, CHEATS,
      HIDE, DELETE. It opens with B, the `⋮` button, or a ~400 ms touch hold;
      closes with B/outside; D-pad/stick + A and touch selection.
- [x] FAVORITE/UNFAVORITE, INFO and HIDE are wired to the C backend.
- [ ] The remaining game-menu actions need their C implementations
      (renaming, file pickers/covers, backups, save editor, cheats, link play,
      delete): they currently say "Not available on Switch yet".
- [ ] Search dialog/strip: the header search button is present, text entry is
      not wired yet.
- [ ] Settings pages beyond the theme selector.
- [ ] NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED badges.
- [ ] Add games / file picker on Switch (the Android document picker has no
      direct Horizon equivalent).
- [ ] Touch drag scrolling and momentum; current: tap + wheel/buttons.
- [ ] Animated DaisyBackdrop petals/blobs; current: cached static art.
- [ ] Launcher media page from the dual-screen launcher: fanart/screenshot
      background, logo, box art, screenshot/video, facts, story auto-scroll.
- [ ] ScreenScraper media/sign-in (optional on Switch; local covers first).
- [ ] Haptics/click sounds.
- [ ] Start/Menu quit and full controller focus traversal.

## Rules

- Android `app/` is the visual and behavioural specification.
- `linux/library.c` is the data/actions backend (`library_native_*`); its old
  `library_draw`/`library_draw_top` is not the Switch UI.
- Keep `M_CORE_GB`, `M_CORE_GBA`, mGBA performance, `clkrst` and HID intact.
- TTF: PixelSmall/PixelOperator for the UI; Atkinson only for long reading
  (story/docs) or the optional smooth font.
- Panels are glass over a cached blurred DaisyBackdrop; no dot grid.
