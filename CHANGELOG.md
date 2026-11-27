# Changelog

## v1.6.2.1-switch - 2026-11-27

First public Nintendo Switch build of PokeDaisy NX, based on PokeDaisy
1.6.2.1. The original project is by
[Lidor Itzhari](https://github.com/lidor30/pokedaisy); this port is maintained
at [eonlynx/pokedaisy](https://github.com/eonlynx/pokedaisy).

### Added

- Native libnx `.nro` built with devkitA64 and SDL2.
- The existing SDL2 frontend from `linux/`, with the game list, local covers,
  battery-save backups, save states, rewind, fast-forward and the host menus.
- The PokeDaisy mGBA-based libretro core linked statically into the NRO, with
  the companion, HUD, quick menu and EXPAND / ZOOM views unchanged.
- `POCKET_STATIC_CORE` in `libretro/CMakeLists.txt` for single-image ports,
  while the shared-core builds keep their existing path.
- Switch data root at `sdmc:/switch/pokedaisy`, with `roms/`, `saves/` and
  `states/` created or reused on the SD card.
- Full-screen presentation and direct `retro_*` calls instead of `dlopen`.
- Switch face-button labels kept by default (A is A, B is B). The build ships
  with `A/B BUTTONS: SWAPPED` because SDL names the pad's buttons by position;
  existing `host.ini` files migrate to it once, and a later choice is kept.
- SD-root package with `README.txt`, `LICENSE`, `NOTICE`, `LICENSES/`, a
  `SOURCE.txt` and an empty `roms/` placeholder. No ROMs or saves are included.
- Port notes in [`switch/PORT.md`](switch/PORT.md), release notes in
  [`RELEASE_NOTES_SWITCH.md`](RELEASE_NOTES_SWITCH.md) and this changelog.

### Fixed for the static link

- mGBA's POSIX `vfs-fd.c` and `vfs-dirent.c` are compiled on non-Windows builds.
  mGBA's CMake only includes them under `UNIX`, which left `VFileOpenFD`
  unresolved in a static Switch link.
- The EXPAND fault guard is disabled on `NintendoSwitch`: newlib has `setjmp`
  but not the `sigsetjmp` / `SA_SIGINFO` path it uses on POSIX.

### Not included

- Nintendo DS games. The DSperate core is not part of this static link yet.
- GBA on armGBA. This build uses mGBA for GB, GBC and GBA.
- SteamGridDB cover downloads. Local covers and `gamelist.xml` metadata work.
- In-app updates, accounts and RetroAchievements, which are Android services.

### Pending

- First boot on physical Switch hardware.
- Longer play sessions, sleep / wake, dock / undock and controller testing.
- DS support and an optional GBA core in a later milestone.
