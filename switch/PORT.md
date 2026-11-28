# PokeDaisy NX: port notes

This folder builds the Nintendo Switch port. For what the app does, how to
install it and how to play, see the [project README](../README.md). This note
covers how the port is put together, which upstream pieces it reuses and what
is still missing.

> Live status, pending work, and schedule: [`planning/README.md`](planning/README.md).

## What the port reuses

The Switch build is the existing **SDL2 frontend** from `linux/` in front of the
existing **mGBA-based libretro core** from `libretro/`:

```
linux/main.c, linux/library.c, linux/cover_png.c
        │
        ├── presentation, game list, saves, states, input, audio
        │
        └── retro_* entry points
                │
        libretro/pd_libretro.c + linux/hud.c + 3ds/core + third_party/mgba
                │
        companion, HUD, quick menu, EXPAND / ZOOM, GB/GBC/GBA
```

The Android Compose UI is not used: it expects a second presentation display
and the Android lifecycle. The Linux SDL2 frontend already has the single-screen
layout, the game list and the host-side save/state handling, so it is the
closest fit for Horizon.

Both halves are linked into one executable. There is no `dlopen`, no `.so` on
the SD card and no second process.

## Static core

`libretro/CMakeLists.txt` gained a `POCKET_STATIC_CORE` option:

- When it is `OFF` (the default), the target stays a shared object with the
  existing version script and hidden visibility.
- When it is `ON`, `pokedaisy_gbc_libretro` is a static archive and the version
  script is skipped. The Switch build sets the option in `switch/CMakeLists.txt`.
- The static link needs every referenced symbol, so the build also compiles
  mGBA's POSIX `vfs-fd.c` and `vfs-dirent.c` on non-Windows hosts. mGBA's own
  CMake only adds them under `UNIX`, which a Switch toolchain is not.
- `PK_WIDE_NO_GUARD=1` is set on `NintendoSwitch`: newlib has `setjmp` but not
  the `sigsetjmp` / `SA_SIGINFO` fault guard used by the EXPAND renderer on
  POSIX.

The core keeps the same `retro_*` entry points as the shared build. The
frontend declares them directly when `PD_STATIC_CORE` is defined, so the
linker resolves them from the archive.

## Frontend changes

`linux/main.c`:

- `PD_STATIC_CORE` replaces the `dlopen`/`dlsym` block with direct assignments
  to the linked `retro_*` functions. The non-static path is unchanged.
- `core_for()` returns the single mGBA core for `.gb`, `.gbc` and `.gba` in the
  static build. `.nds` is not advertised because DSperate is not linked.
- The default data root on `__SWITCH__` is `sdmc:/switch/pokedaisy`; `--data`
  still overrides it.
- The window is full-screen, with a 1920x1080 fallback if the display query
  returns nothing.
- Terminal signal handlers are skipped on the console; quitting goes through
  the in-game menu and the library.
- SDL names the Switch pad's buttons by position (A is the bottom B, B the right
  A, X the top, Y the left). `faceLabels` stays on, and the host defaults
  `A/B BUTTONS` to `SWAPPED` so the printed labels reach the game; `host.ini`
  files without a `version` key migrate once. Setting `POCKET_FACE_LABELS=0`
  still restores the Xbox-place mapping used by other handhelds.

`linux/library.c`:

- `spawn.h` and `sys/wait.h` are not included on `__SWITCH__`.
- The `curl` worker is compiled out. The library still lists local covers and
  reads `gamelist.xml`; SteamGridDB requests return `NET_STOP`, so the Switch
  build never tries to start a missing process.

`switch/CMakeLists.txt`:

- Enforces the devkitPro Switch toolchain.
- Adds `libretro/` as the `core` subdirectory with `POCKET_STATIC_CORE=ON`.
- Uses CMake's `find_path` for SDL2's headers (devkitPro's pkg-config path has a
  Windows drive letter) and pkg-config for SDL2's link line.
- Compiles the host files and `pd_png.c`, then links the static core, the `puff`
  inflater for local cover PNGs, SDL2 and `m`.
- Generates a `PokeDaisy` NACP from the app's `versionName` and packages the ELF
  as `pokedaisy-switch.nro` with `nx_create_nro`.

`switch/package.py` copies the NRO, `README.txt`, `LICENSE`, `NOTICE` and
`LICENSES/` into `switch/pokedaisy/` and creates the SD-root ZIP. It never adds
a ROM, a save or a state.

## Data layout

```
sdmc:/switch/pokedaisy/
    pokedaisy.nro
    README.txt
    LICENSE
    NOTICE
    LICENSES/
    roms/                 user-supplied .gb, .gbc and .gba files
    saves/                created on first run
    states/               created on first run
```

The host's settings are in `host.ini`; the core's companion settings are in the
core's own settings file. Battery saves are written back to `saves/` and
automatic backups go to `saves/pokedaisy-backups/`.

## Build and package

Prerequisites and the exact commands are in the project README's
[Building from source](../README.md#building-from-source). The build target is
`pokedaisy-switch_nro`; `switch/package.py` is the packaging step.

A clean build was verified with devkitA64 GCC 16.1.0, SDL2 2.28.5 and CMake
4.5.1. The resulting NRO links no undefined symbols, contains the `PokeDaisy`
NACP and the 256x256 icon, and runs no `dlopen`.

## Known limitations

The user-facing list is in the README's
[What is not in this build](../README.md#what-is-not-in-this-build). The
port-specific reasons:

- DSperate would need its own static link and frontend path; it is not linked.
- armGBA does not cover GB/GBC and would add a second emulator to the NRO; it
  stays available to the Linux and libretro builds.
- The cover worker needs `curl` and `posix_spawn`; both are absent on Horizon.
- The Android services (updates, accounts, achievements) have no SDL2 frontend
  equivalent here.
- The native launcher is now the literal `linux/library_android.c` translation
  of `LibraryFrame`/`LibraryNav`/`OptionTitleWindow`/`OptionListWindow`/
  `QuickViewPills`/`LibraryRomRow/Tile`/`CategoryArt`/`ButtonLegend`/
  `DaisyBackdrop`/`GbaTextMetrics` at 720p/1080p. The in-game Companion has a
  native floating PARTY/SETTINGS window, but those files still contain
  Switch-authored drawing and must be replaced by `pd_ui`/`QuickMenu.kt`; the
  remaining tabs are still the core's 320x240 UI until 4D-4E. The legacy
  320x240 host menu is still reachable with `START+SELECT` until the native
  SETTINGS/STATES/HOTKEYS pages cover every row.
- Android's ADD button is not present: ROMs are copied into
  `sdmc:/switch/pokedaisy/roms/`.
- Hardware validation is pending.

## Upstream compatibility

The changes are additive:

- The shared `pokedaisy_gbc_libretro` build keeps its default behaviour.
- The Linux CMake build still links the frontend against the shared cores.
- The Android, 3DS, macOS, Windows and iOS trees are untouched.

The original multi-platform documentation is [README-upstream.md](../README-upstream.md).
