# Upstream branches: `macos-support` and `mac-launcher`

Reviewed on 2026-11-27 against the Switch port in this repository (`main` at
`54f964ee`). Both branches live on `origin` (`https://github.com/eonlynx/pokedaisy`).

## What each branch is

| Branch | Head | Base | Contents |
| --- | --- | --- | --- |
| `origin/macos-support` | `d8c2e632` | `717f4f49` (1.6.2.1) | macOS (Apple Silicon) build of the SDL2 frontend, macOS controller handling, `macos/` packaging scripts, the DSperate macOS patch. 4 commits. |
| `origin/mac-launcher` | `070bb8eb` | `717f4f49` (1.6.2.1) | Everything in `macos-support` plus the Daisy Launcher UI, 1.6.2.2, a DS ENGINE setting and macOS release automation. 27 commits. `origin/HEAD` points here. |

`mac-launcher` contains `macos-support` (23 commits ahead, 0 behind), so reviewing
`mac-launcher` covers both. `macos-support` alone is only the macOS bring-up.

The local `main` is `717f4f49` plus the three Switch commits
(`dbb3e47e`, `0d0c9b34`, `54f964ee`). The merge base with both branches is
`717f4f49`.

## What the macOS launcher actually looks like

It is not a different visual language. `linux/library.c` is the app's
`LibraryActivity` layout drawn with the project's `pd_canvas` and PixelOperator
font: the light/dark PokeDaisy page with soft blobs and a dot grid, a left rail
(GAMES / TOOLS / SETTINGS), the POKéDAISY header, the coloured ALL / FAVORITES /
RECENT / console / HACKS pills, a cover grid or list, the game menu and the
settings pages. The Android screenshots in `docs/manual/shots/library-grid.png`,
`library-list.png` and `library-menu.png` show the same design; the Mac branch is
a C port of it, not a new launcher.

The difference is rendering: the Mac branch uses the pixel font at an integer
scale, not TTF, and has no Glass/blur. At 1280x720 `library_viewport` picks
scale 1 (a 1024x720 canvas), which makes the 16-pixel font too small on the
Switch's handheld screen. At 1920x1080 it picks scale 2 and looks like the
screenshots. A Switch port must either force a 2x/640x360 canvas on handheld or,
better, draw the same layout with the Spike 1 TTF/Glass renderer at native
resolution.

## Recommendation

Use the macOS launcher as a **logic and back-end reference**, not as the
structural or visual specification. Android `app/` is the structural and visual
specification, in its landscape form (see
[`planning/ANDROID_PARITY.md`](planning/ANDROID_PARITY.md)):

- merge `mac-launcher` for its launcher logic, features, covers, settings,
  controller navigation, pointer/touch hooks and DS ENGINE row;
- keep the Switch performance changes and the static-core build;
- build the visible shell under `switch/ui/` from the Android landscape
  structure: top bar, left `GAMES / TOOLS / SETTINGS` rail, pills, cards, and
  media page, at 1280x720/1920x1080;
- keep the Android/Spike 1 work for the in-game Companion, which the Mac branch
  does not replace.

This reuses proven logic without freezing the Mac layout as the Switch UI.


## What is useful for the Switch port

### 1. Daisy Launcher (`linux/library.c`, `linux/library.h`)

`mac-launcher` replaces the older game list with the app's library layout:

- left rail with GAMES / TOOLS / SETTINGS;
- POKéDAISY header, coloured ALL / FAVORITES / RECENT / console / HACKS pills;
- grid and list views, covers at the screen's resolution, search (`Cmd+F`),
  sort, hide, add games, cover size, hover names;
- per-game menu (play, favourite, game settings, restore save), cover finder
  and `libretro-thumbnails` download;
- SETTINGS pages with scroll bar, controller page, HOTKEYS page, saves folder,
  continue-on-open, pause-in-background, screenshots;
- pointer input (`library_pointer`, `library_hold`, `library_context`) and
  controller navigation.

This is the closest thing to the requested modern launcher, and it is already
Canvas/ARGB based (`pd_canvas`), so it fits the Switch renderer. It uses the
project's pixel fonts, not TTF. The Spike 1 TTF/Glass work is the way to get
crisp text, and its **logic, navigation patterns, and features** are directly
reusable; the visible layout and structure come from Android's landscape UI,
not from the Mac drawing.

`linux/library.c` auto-merges cleanly with the Switch port (only `README.md`,
`libretro/CMakeLists.txt` and `linux/main.c` conflict in a trial merge with
`git merge-tree`).

### 2. DS ENGINE setting (`dc03d98e`)

Adds `hostSet.dsSafe`, persisted as `ds_safe` in `host.ini`, and answers
`dsperate_jit=disabled` when SAFE is selected. On the Mac, FAST runs DSperate's
recompiler and SAFE its interpreter. The UI pattern is useful for the Switch
port if DSperate stays as the fallback engine. The actual macOS JIT patch
(`MAP_JIT`, no x18, Darwin `ucontext`) is Apple-only and does not apply to
Horizon; the Switch DS path remains melonDS with libnx JIT/fastmem.

### 3. Upstream 1.6.2.2 and launcher fixes

The branch includes 1.6.2.2 (release metadata, docs, app strings) and small
launcher fixes (empty-list message, update test switch). Most are not
Switch-specific but keep the shared tree current.

## What is not useful / not safe to merge directly

- **`macos-support` deletes the whole `switch/` tree in a diff against `main`.**
  It was branched before the Switch port, so that is history, not an intention.
  Do not merge `macos-support` into `main`; merge `mac-launcher` (which still
  does not contain `switch/`, so the directory is preserved) or cherry-pick the
  four macOS commits.
- **macOS-only code**: `macos/`, `mac_menu.m`, Developer ID signing, notarizing,
  the updater, GameController/Xbox handling, `MAP_JIT` and the DSperate macOS
  patch. These must stay behind `__APPLE__` and out of the Switch build.
- **No TTF / Glass**: the Daisy Launcher is a pixel-art Canvas UI. It does not
  replace the approved native TTF + Glass design; it supplies the launcher
  structure and interaction model.
- **No mGBA performance tuning**: the Mac branch still uses 512-sample audio,
  native 59.7275 Hz and the old per-frame host work. The Switch performance
  changes in `linux/main.c` and `libretro/pd_libretro.c` must be kept.

## Suggested follow-up

1. Create a branch from `main` (for example `switch/daisy-launcher`).
2. `git merge origin/mac-launcher` (not `macos-support`).
3. Resolve the three conflicts:
   - `README.md`: keep the Switch README and add the launcher/DS notes that apply.
   - `libretro/CMakeLists.txt`: keep `POCKET_STATIC_CORE`, `PD_VFS_SRC`,
     `PK_WIDE_NO_GUARD`, `-O3`/`POCKET_LTO`; add the `APPLE` exported-symbol
     branch.
   - `linux/main.c`: keep the Switch changes (`__SWITCH__` audio 2048, 60 Hz
     pacing, renderer override, idle optimization) and take the launcher host
     and DS ENGINE code; guard macOS-only sections with `__APPLE__`.
4. Build the NRO (`build-switch`) and verify:
   - no undefined symbols;
   - `.gb`, `.gbc`, `.gba` still load and the Companion works;
   - launcher grid/list, search, settings, covers and touch/clicks;
   - the macOS files are not compiled on Switch.
5. Only then consider replacing the old library UI in the release.

This merge is a feature port, not a performance fix. The production mGBA
changes already applied on `main` are independent and should be tested first.
