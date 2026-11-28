# Daisy Launcher on Switch

Status: **classic launcher reused from `linux/library.c`; hardware validation
pending.** The launcher is not a second Switch-only UI: it is the existing
Android-style classic library renderer (`PD_LOGO`, `PD_ICON_*`, `LIB_ICON_*`,
`CategoryArt`, pills, rows, rail and legend) on its 640x360 design grid, scaled
whole to 720p/1080p. The Switch port follows the Android screenshot's classic
library: full-width header, no left rail, actions SORT, VIEW, ADD, REFRESH,
HELP and SETTINGS (ADD explains the `roms/` path), and touch drag through the
shared `ui_event` router.
Native hardening is in: `Swkbd` preset/guide/clean cancel, tabletop touch,
explicit `appletMainLoop`, exit mode, and focus pause. Companion 4A (shared
`ui_kit` + `pd_core_ui`), 4B (native `L3` pause menu), 4C (native floating
window, PARTY, SETTINGS) and 5A are also built. The pre-4C audit added the
governing Android-horizontal rule and the no-from-scratch rule in
[`planning/ANDROID_PARITY.md`](planning/ANDROID_PARITY.md), and the launcher
correction removed `launcher_ui.c`. melonDS remains pending. Live plan:
[`planning/README.md`](planning/README.md).

## Commits

| Commit | What |
| --- | --- |
| `c0918e11` | mGBA performance parity with FullDex (`main`) |
| `9d38d328` | Phase 0 UI kit spike (TTF, touch, clocks, glass) |
| `9bba2f04` | Merge `origin/mac-launcher` into `switch/daisy-launcher` |
| `0b0aec2f` | Switch integration: `clkrst` 1785 MHz, HID touch, POSIX guards, 2x launcher viewport |

## What the merge brings

- Daisy Launcher: rail, POKéDAISY header, filter pills, cover grid/list,
  search, per-game menu, game settings, restore backup, saves folder,
  controller navigation and pointer/touch hooks.
- Upstream 1.6.2.2 and the DS ENGINE (`FAST`/`SAFE`, `ds_safe` in `host.ini`).
- The Switch build keeps `M_CORE_GB` and `M_CORE_GBA`, the static core, the
  mGBA performance changes and the `-O3`/optional LTO core build.

## Switch adaptations

- `clkrst` boosts the CPU to 1785 MHz after SDL starts, restores the stock
  clock on focus loss and exit, and is re-applied by an `appletHook`.
- Native touch comes from `hidInitializeTouchScreen` /
  `hidGetTouchScreenStates`, mapped from the 1280x720 panel to the renderer's
  output. SDL's synthetic touch-mouse events are disabled so a tap arrives once.
- The launcher canvas is forced to at least 2x on the 1280x720 handheld panel
  (640x360 page scaled whole). Dock already picks 2x.
- POSIX-only launcher paths are guarded: no `posix_spawn`, `glob`, Finder,
  browser opening, online cover download or saves-folder move on Horizon.
  Local covers, local game files and the rest of the launcher work. The
  unavailable actions say so instead of crashing.
- macOS-only files (`mac_menu.m`, updater, signing, GameController, DSperate
  `MAP_JIT` patch) stay behind `__APPLE__` and out of the Switch build.

## Build

From devkitPro MSYS2:

```bash
export DEVKITPRO=/opt/devkitpro
export DEVKITARM=/opt/devkitpro/devkitARM
export DEVKITA64=/opt/devkitpro/devkitA64
export PATH=/opt/devkitpro/msys2/mingw64/bin:/opt/devkitpro/msys2/usr/bin:/opt/devkitpro/tools/bin:/opt/devkitpro/devkitA64/bin:/opt/devkitpro/devkitARM/bin:/opt/devkitpro/portlibs/switch/bin:$PATH

cd /c/Users/Felipe/Downloads/emerald-3ds/pokedaisy
cmake -S switch -B build-switch -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE=/c/devkitPro/cmake/Switch.cmake \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build-switch -j8
```

Output: `build-switch/pokedaisy-switch.nro`.

## Artifacts to test

All three are in `dist/` (git-ignored; they are build outputs, not sources).

| File | Size | SHA-256 | Clock/touch |
| --- | ---: | --- | --- |
| `dist/PokeDaisy-NX-mGBA-base.nro` | 13,277,368 | `BB64E04F57CA95304D0321A6C128633A88D4DCBBD6FFF6127F59ABBCCE9B16BE` | no (mGBA build only) |
| `dist/PokeDaisy-NX-mGBA-lto.nro` | 13,445,304 | `907DF694B1663BA8CBBF0018CE6127059914736161DAF0A404BC293395344865` | no (mGBA + LTO) |
| `dist/PokeDaisy-NX-daisy-launcher.nro` | 13,322,424 | `3377B350503111E79C2D9121BB05DEC8244A6C114D8D1AFD9EDF54B3520B361A` | yes (`clkrst` + HID) |
| `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` | 15,109,504 | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` | yes (`clkrst` + HID) |
| `dist/PokeDaisy-NX-companion-4b.nro` | 15,125,888 | `AEE97521CE0F466F8A50D3C8455F003931E9E281173F4BCDAE1B8A5877BDAD02` | yes (`clkrst` + HID, native pause) |
| `dist/PokeDaisy-NX-pre4c-audit.nro` | 15,125,888 | `DC3A1BC267988DFFE27457E96DFD67858D6EEEBDED11398BD974E1FBCAF80B08` | yes (`clkrst` + HID, cleanup build) |
| `dist/PokeDaisy-NX-companion-4c.nro` | 15,158,656 | `FD3FE047780F7B95DAD0738B48A00A85B035CF30FE8FD9E9D1FE065DDD834058` | yes (`clkrst` + HID, native Companion 4C) |
| `dist/PokeDaisy-NX-companion-5a.nro` | 15,162,752 | `5A4D61B604C36E4466592E16194BE68FE0383D9BAF7ECCB789A6C5A46FB9624C` | yes (`clkrst` + HID, 5A alpha/touch/safety pass) |
| `dist/PokeDaisy-NX-launcher-classic.nro` | 15,125,888 | `BA51E39C89BD01F65B8146D94ABD546CD1C650DB18A9913A0340351B0EC57AC5` | yes (`clkrst` + HID, full-width `library.c` classic launcher + 6 header actions + touch drag) |

The base NRO is byte-identical to the pre-merge one (`BB64E04F...`).

## Test on the Switch

1. Copy the NRO you want as `sdmc:/switch/pokedaisy/pokedaisy.nro`. Keep the
   others under different names if you want to A/B them; the data root is
   always `sdmc:/switch/pokedaisy`, so saves/settings are shared.
2. Put a `.gba` game and a `.gb` or `.gbc` game in
   `sdmc:/switch/pokedaisy/roms/`.
3. Launch with title takeover (hold **R** over an installed game, then choose
   `pokedaisy.nro`) for the full memory budget and the best chance of the
   clock boost. Album/applet mode may refuse `clkrst`.
4. For the launcher NRO, check:
   - the game list shows both games, grid/list toggle, filter pills, covers
     or category art;
   - touch: tap selects, tap again plays; drag scrolls; controller D-pad/A/B
     also navigates;
   - the six header actions work: SORT, VIEW, ADD, REFRESH, HELP, SETTINGS;
   - the rail's SETTINGS opens, scrolls, and a game's menu opens with B/right
     click;
   - `[clock] CPU 1020 MHz -> 1785 MHz (boost)` on stderr (see logs below);
   - the in-game Companion still opens and its touch controls work;
   - drag the list/grid and SETTINGS with a finger; they scroll, and the
     rounded corners/text shadows have no magenta fringes.
5. GBA and GB/GBC, for each NRO:
   - game loads, picture and sound are correct;
   - scrolling/movement is smooth (60 Hz pacing; no periodic hitch);
   - music has no crackle or pitch wobble; fast-forward still works;
   - Companion opens and shows party/bag/dex/map; HUD and quick menu work;
   - battery save is written, and save states load/save.

### Logs and A/B switches

The production host reads these environment variables:

| Variable | Use |
| --- | --- |
| `POCKET_PERF=1` | Every 5 s on stderr: frames, core ms, work ms, late frames, screen Hz, pacing, queued audio bytes |
| `POCKET_AUDIO_SAMPLES=512` / `1024` / `2048` | Device buffer A/B (default 2048 on Switch) |
| `POCKET_PACE_HZ=59.7275` / `60` | Native vs 60.0 Hz pacing |
| `POCKET_RENDERER=software` / `accelerated` | SDL software blit vs accelerated + vsync |
| `POCKET_NO_VSYNC=1` | Accelerated renderer without vsync; timer pacing |
| `POCKET_CORE_LOG=1` | mGBA warnings |

On Horizon these are easiest to set by launching the NRO with `nxlink -s`
(which also relays stdout/stderr to the PC) or from a homebrew environment that
can set variables. Without that, judge by ear/eye and use the Spike 1 overlay
for frame/clock/touch numbers.

Expected signs:

- `perf` shows ~60 frames/s, low `late`, and `screen 60 Hz, paced by the screen`.
- GBA/GB audio queue stays around 4,000–5,000 samples; no repeated underruns.
- `[clock]` shows 1785 MHz on the launcher NRO. The base/LTO NROs do not boost.
- Touch logs are not printed in production; check that taps move the launcher
  cursor and reach the Companion's touch panel.

## Known limitations

- The launcher is the existing classic `library.c` renderer, not the Android
  dual-screen `LauncherScreen`: the single-screen classic library is the
  Switch target. Its 640x360 grid is scaled whole; the media page and the
  remaining `LauncherScreen`-only details are Launcher 1B.
- The in-game Companion has a native floating PARTY/SETTINGS window with the
  5A alpha presenter and touch drag; the remaining tabs are still the core's
  320x240 UI until 4D-4E.
- Android's ADD button is not present: Switch games are copied into
  `sdmc:/switch/pokedaisy/roms/`.
- Online cover download, browser opening, Finder/Explorer reveal and moving
  the saves folder use POSIX tools that Horizon does not have; they are stubbed.
- The macOS menu bar, updater, signing/notarizing and DSperate `MAP_JIT` patch
  are not part of the Switch build.
- The base and LTO NROs are the mGBA performance build only; `clkrst`/HID are
  in the Daisy Launcher NRO.
- DS still uses the existing Switch DS path; melonDS JIT/fastmem/GPU work is
  the separate Spike 3.
