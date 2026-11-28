# Launcher UI: what Android is and what Switch is missing

> **Current source audit:** [`AUDIT_100.md`](AUDIT_100.md),
> [`UI_BEHAVIOUR_SPEC.md`](UI_BEHAVIOUR_SPEC.md),
> [`PARITY_GAPS.md`](PARITY_GAPS.md). This page remains the visual-direction
> history; the new audit wins where they disagree. The single-screen classic
> `LibraryScreen` is the Switch baseline; `LauncherScreen.kt`/media is the
> Android dual-screen path.

Visual decision document. It comes from auditing `app/` and comparing it with
the `mac-launcher` merge. Its conclusion changes the launcher direction:

> The current Switch launcher is a **functional subset** of the classic Android
> launcher, not full visual parity. The modern Android launcher includes a
> **media page** (fanart, box art, capture, facts, story) that `mac-launcher`
> does not have. "TTF on top of the Mac layout" must not continue as the final
> solution.

The Switch UI target is Android's landscape layout: full top bar **and the
left `GAMES / TOOLS / SETTINGS` rail**, with Settings in the rail. What changes
is the level of component fidelity and the addition of the media page. The
earlier no-rail decision is revoked by the parity rule in
[`ANDROID_PARITY.md`](ANDROID_PARITY.md).

---

## 1. The two Android launcher layers

### 1.1 Classic library (pixel art)

References:

- `LibraryScreen.kt:271-298` (`LibraryFrame`): `AppBackdrop(logos = true)`;
  wide screen uses `LibraryNav(vertical = true)` on the left; tall screen uses
  a bottom bar; `OptionTitleWindow` header; content and overlays.
- `LibraryActivity.kt:1844-1994` (`LauncherList`): GAMES / TOOLS / SETTINGS
  rail, POKéDAISY header, sort/search/grid/add/refresh/help buttons,
  `SearchStrip`, `QuickViewPills`, `RomTile`/`RomRow` grid or list,
  `ButtonLegend`, and `LauncherMenuOverlay`.

It is not Material 3. It uses:

- `LibraryScreen.kt:69-93` (`LibraryCard`): `OptionListWindow` with a pixel
  frame, `gbaFocusRing`, white fill when focused.
- `GbaMenu.kt` (`OptionTitleWindow`, `OptionListWindow`): multi-layer pixel
  frames.
- `QuickViewPills.kt:45-170`: pixel pills with border, fill, diagonal stripes
  on the active one, star/clock icons, and a focus ring.
- `LibraryTools.kt:118-193` (`LibraryNav`): rail/bar with 32/36 px pixel icons,
  a small label, a white block for the open section, and a NEW badge.
- `GbaMenu.kt` (`OptionColors`): pixel window palette.
- `DaisyBackdrop.kt:38-101`: light/night page, three blobs, a dot grid every
  12 dp, and **animated petals/logo** in a 10-minute loop.
- `LibraryScreen.kt:301-306` (`LibraryHeaderIcon`): pixel button.
- `LibraryScreen.kt:317-368` (`LibraryGameMenu`): `DropdownMenu` only as a
  primitive; rows are GbaText, icons, and a pixel border.

Material 3 is infrastructure (`DropdownMenu`, `Icon`, `Text`), not the visual
language.

### 1.2 Dual-screen launcher (media page)

References:

- `LauncherScreen.kt:86-95`: two screens; `X` swaps list and media with an
  animation.
- `LauncherScreen.kt:327-421` (`LauncherMediaPane` / `MediaPage`):
  - fanart or screenshot background with `ContentScale.Crop` and a
    `0x66000000 -> 0xE6000000` vertical gradient;
  - wide layout: box art on the left (40%), logo on top, capture/video and
    facts, story below;
  - square layout: logo on top, box art + facts, capture + story.
- `LauncherScreen.kt:436-458` (`BoxArt`): box art in a frame, or a drawn
  cartridge.
- `LauncherScreen.kt:460-481` (`Screen`): 3:2 screenshot or video after 1.2 s.
- `LauncherScreen.kt:486-509` (`FactsWindow`): RELEASED, DEVELOPER, PUBLISHER,
  GENRE, PLAYERS, RATING, LAST PLAYED, SAVE.
- `LauncherScreen.kt:528-541` (`Story`): story with `AutoScroll`.
- `LauncherScreen.kt:548-576` (`AutoScroll`): slow scroll with pauses and edge
  fading.
- `LauncherScreen.kt:610-673` (`LauncherMenuOverlay`): launcher menu with icons
  and legend.
- `LauncherScreen.kt:675-760` (`ButtonLegend`, `FaceButton`): A/B/X/Y legend.

This is what feels "modern". **It does not exist in `mac-launcher`.**

---

## 2. Real typography

The default font **is not Atkinson**:

- `Prefs.kt:1004-1007`: `appFont` defaults to `4`, which is
  `AppFont.PIXEL_SMALL`.
- `AppFont.kt:16-32`: `DEFAULT = PIXEL_SMALL`; the menu is
  `PIXEL_SMALL, PIXEL, SMOOTH, SMOOTH_BOLD, SYSTEM`.
- `Theme.kt:366-374`: `pixelFontFamily()` returns `pixelSmall()` when the
  setting is `PIXEL_SMALL`; otherwise `pixel()`.
- `PixelTypeface.kt:14-43`: "The app's one font: Pixel Operator...", with
  PixelSmall as the small variant and Atkinson for `smooth`/`reading`.
- `GbaText.kt:96-116`: metrics with `textScale = 1.25` for primary text and
  `1.0` for secondary text, rounded to whole pixels.
- `GbaText.kt:132-146`: **three-copy** text shadow (right, down, diagonal), not
  a Material shadow.

Atkinson Hyperlegible appears in:

- `PixelTypeface.kt:117-134`: reading font for the manual/docs.
- `AppFont.kt`: `SMOOTH`, `SMOOTH_BOLD`, and `SYSTEM` modes.
- `CompanionSettingsScreen.kt:993-998`: the `FONT` row.

Conclusion: PixelSmall/PixelOperator for the UI; Atkinson only for stories,
manual, and long text.

---

## 3. What `mac-launcher` really is

`linux/library.h` describes it as "the app's library (LibraryActivity)": GAMES
/ TOOLS / SETTINGS rail, POKéDAISY header, pills, grid/list, game menu, and
legend. It is the **classic** launcher, not the dual-screen launcher.

What it has:

- blob + dot backdrop, but cached and static, with no animated petals;
- rail, header, pills, grid/list, settings, tools;
- search, favourites, recent, hidden, saves, local covers;
- a partial game menu.

What it **does not** have:

- `LauncherMediaPane`, `MediaPage`, `FactsWindow`, `Story`, `AutoScroll`,
  crossfade, or the `X` swap;
- ScreenScraper or media (fanart, screenshot, video, wheel, story);
- NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED badges;
- Android's eight tools (only SAVE EDITOR, TRADE SAVES, ADD GAMES);
- Android's full game menu;
- the exact `LibraryNav` composition with icons/badge;
- loading animations, screen swap, or complete seasonal themes.

In short: it is classic Android in C, flatter, and without the media layer.

---

## 4. Current Switch state

What exists:

- full top bar with flower, `POKéDAISY`, and five real actions; Android's
  ADD is not shown because Switch games go in `roms/` (no picker);
- no rail yet: this is the main Android landscape deviation; Settings is on
  `Y` as an interim;
- pills, list/grid, covers, favourites, save, game menu;
- TTF PixelSmall/PixelOperator, cached Glass, light/dark themes;
- `Swkbd` search/rename, delete, backups, hide.

What is missing for parity:

- the Android left rail `GAMES / TOOLS / SETTINGS` (required; the rail is the
  primary Settings path, while `Y` stays as Android's shortcut);
- PixelSmall as the **default** main font (the launcher uses
  PixelSmall/PixelOperator, but does not reproduce the 1.25/1.0 metrics or
  `GbaText`'s three-copy shadow);
- exact multi-layer pixel frames (`OptionTitleWindow`, `OptionListWindow`,
  `LibraryCard`, `QuickViewPills`);
- animated `DaisyBackdrop` with petals/logo and 30 s drift;
- NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED badges;
- two-column game menu with icons and all real actions;
- complete ToolsPage (only tools with a Switch backend);
- media page with `X`: fanart/screenshot, logo, box art, capture/video, facts,
  story with auto-scroll;
- crossfades, screen swap, auto-scroll, and media loading;
- optional ScreenScraper (local media first).

The current launcher is a **functional interim**, not final parity.

---

## 5. Corrected decision

1. **Do not continue "TTF on top of the Mac layout"** as the final solution.
   It only sharpens the classic list; it does not create the media page or the
   modern composition.
2. **Keep `linux/library.c` as the backend** for data/actions
   (`library_native_*`), without using its drawing for the final UI.
3. **Write the UI under `switch/ui/`** with a native ARGB canvas and TTF/Glass:
   - PixelSmall by default; PixelOperator as an option; Atkinson for reading;
   - three-copy shadow;
   - Android pixel frames and pills;
   - animated backdrop;
   - media page adapted to a single screen.
4. **Adopt the Android landscape layout**: top bar plus the left
   `GAMES / TOOLS / SETTINGS` rail, Settings in the rail, and the media page on
   `X`. The old no-rail approval is revoked.
5. **Do not copy the UI of Fulldex, Emerald NX, mkxp-z, or Oracles.** Reuse
   logic only.

The TTF-by-capture attempt is in `stash@{0}` and is obsolete; it is not the
final solution.

---

## 6. Corrected 1B plan

### 1B.1 - Headless data

- [ ] Adapter for `linux/library.c` without drawing: ROMs, titles, SHA-1,
  categories, hacks, covers, favourites, recent, hidden, saves, search, sort,
  filters.
- [ ] Add fields Android has and the Mac lacks: `playing`, `isNew`, `support`
  (`BLOCKED / UNSUPPORTED / PARTIAL`), `lastPlayed`.
- [ ] Local media: `box`, `fanart`, `screenshot`, `title`, `wheel`, `video`,
  `cart`.
- [ ] Persist the cover and media choice.

### 1B.2 - Native shell

- [ ] 1280x720 / 1920x1080 canvas without scaling a 640x360 canvas.
- [ ] Animated `DaisyBackdrop`: blobs, dots, petals/logo.
- [ ] Cached Glass per size/theme.
- [ ] Top bar, **left `GAMES / TOOLS / SETTINGS` rail**, pills, content,
  legend.
- [ ] TTF PixelSmall by default; PixelOperator optional; Atkinson reading.
- [ ] Three-copy shadow and 1.25/1.0 metrics.

### 1B.3 - Cards and navigation

- [ ] `LibraryCard` / `RomTile` / `RomRow` with layered frames, cover well,
  focus ring, white fill, favourite/save, badges.
- [ ] Grid/list, controller focus, touch, drag scrolling.
- [ ] Two-column game menu with icons and real actions.
- [ ] Search/Sort/Tools/Settings.

### 1B.4 - ToolsPage

- [ ] PATCH A ROM, LINK PLAY, SAVE EDITOR, TRADE SAVES, PAL PARK, POKÉ
  TRANSFER, COLLECTION, SPRITE PACK: only those with a Switch backend; hide
  the rest.

### 1B.5 - Media page

- [ ] `X` swaps list <-> media with a crossfade.
- [ ] Fanart/screenshot background + gradient.
- [ ] Logo, box art, capture/video, facts, story with auto-scroll.
- [ ] Local media first; ScreenScraper later, optional.

### 1B.6 - Animations and performance

- [ ] Petals/logo, crossfade, auto-scroll, media loading.
- [ ] Compose only when the UI changes; cached texture when idle.
- [ ] Keep mGBA/`clkrst`/HID intact.

### 1B.7 - Hardware

- [ ] 720p/1080p, handheld/tabletop/dock.
- [ ] Touch and controller.
- [ ] No regressions in GB/GBC/GBA/Companion.

---

## 7. Acceptance criteria

- The UI composes at real 1280x720/1920x1080, not a scaled 640x360.
- The landscape `GAMES / TOOLS / SETTINGS` rail is present; Settings is not a
  `Y`-only shortcut.
- PixelSmall is the default main font.
- The text shadow is three copies.
- The backdrop has blobs, dots, and animated petals.
- Cards and pills use Android pixel frames, not Material3.
- NEW/PLAYING/support badges only when the backend knows them.
- ToolsPage does not show tools without a backend.
- `X` opens the media page with fanart, box art, capture, facts, and story.
- The current launcher keeps working as a fallback until the new shell is
  complete.
- GB/GBC/GBA, Companion, saves, and states do not break.

---

## 8. What not to do

- Do not use `library_draw`/`library_draw_top`/`library_present` as the final
  UI.
- Do not copy `mac-launcher` drawing.
- Do not convert everything to Material3.
- Do not use Atkinson for all UI.
- Do not omit the Android landscape rail: Switch is landscape, and Android's
  wide layout has `GAMES / TOOLS / SETTINGS`.
- Do not show ScreenScraper until network and product decisions exist.
