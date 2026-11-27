# PokeDaisy NX v1.6.2.1 — the first Switch build

First public Nintendo Switch build of **PokeDaisy NX**, based on
**PokeDaisy 1.6.2.1**. The original project, its companion and its shared
engine are by [Lidor Itzhari](https://github.com/lidor30/pokedaisy) and the
PokeDaisy contributors. This port is maintained at
[eonlynx/pokedaisy](https://github.com/eonlynx/pokedaisy).

It runs Game Boy, Game Boy Color and Game Boy Advance Pokémon games and ROM
hacks natively on the console. It is a homebrew `.nro`, not a packaged
emulator: the project's mGBA-based libretro core and its SDL2 frontend are
linked into one executable.

> **Hardware note:** The NRO, static core and SD package are built and checked
> on the host, but the final package has not run on a physical Switch yet. Back
> up your SD card and your saves before testing, and expect first-boot issues.

> **No games, ROMs or saves are included.** You need your own legally obtained
> `.gb`, `.gbc` or `.gba` files. This is unofficial homebrew, not affiliated
> with Nintendo, Game Freak, Creatures or The Pokémon Company.

---

## What's in this build

### One NRO, no loose core

The Switch build links `pokedaisy_gbc_libretro` statically. There is no
`pokedaisy_gbc_libretro.so` on the SD card and no `dlopen`: the frontend calls
the core's `retro_*` entry points directly. The core keeps the companion, HUD,
quick menu and EXPAND / ZOOM, so the interface is the same PokeDaisy code used
on the other fronts.

### The SDL2 frontend, on the console

The existing Linux SDL2 frontend supplies the game list, local covers,
battery-save backups, save states, rewind, fast-forward and the host menus. On
Switch it:

- uses `sdmc:/switch/pokedaisy` as its data folder;
- runs full-screen and scales the core's canvas to the panel;
- keeps the Switch face-button labels by default (A is A, B is B), with
  `A/B BUTTONS: SWAPPED` because SDL names the pad's buttons by position; the
  setting can be changed in the in-game menu;
- skips the terminal signal handlers and the `curl` worker.

### The SD package

`PokeDaisy-NX-v1.6.2.1.zip` unpacks at the SD root:

```text
switch/pokedaisy/
    pokedaisy.nro
    README.txt
    LICENSE
    NOTICE
    LICENSES/
    SOURCE.txt
    roms/
        README.txt
```

It contains no ROM, save, state or game data.

## Features

- Game Boy, Game Boy Color and GBA games and ROM hacks through mGBA.
- Party, bag, dex, map, guide and settings; the live HUD; the quick menu with
  PC, FLY, TAKE OFF, FLASH, REPEL, BIKE and WILD ENCOUNTERS.
- EXPAND and ZOOM, with the core drawing its own HUD and touch panel.
- Game list with grid/list views, favorites, recently played and local covers.
- Battery saves with automatic backups, save states, rewind and configurable
  fast-forward.
- The core's LCD filter and A/B button swap.
- Full-screen SDL2 output on the console.

## Not in this build

- **Nintendo DS games.** The DSperate core is not part of the static link yet.
- **GBA on armGBA.** This build uses mGBA for GB, GBC and GBA.
- **SteamGridDB cover downloads.** Local covers and `gamelist.xml` metadata
  work; the network worker is compiled out on Switch.
- **In-app updates, accounts and RetroAchievements.** Those are Android
  services.

## Install

1. Extract the ZIP at the root of the SD card.
2. Put your ROMs in `sdmc:/switch/pokedaisy/roms/`.
3. Launch `pokedaisy.nro` from the Homebrew Menu. For the most memory, hold
   **R** while opening an installed game and choose the NRO (title takeover).
   The Album runs homebrew in applet mode with less memory.

On first start the app creates `saves/` and `states/`. See the
[project README](README.md#install) for the full layout, updating and controls.

## Release artifacts

| Artifact | Size | SHA-256 |
| :--- | ---: | :--- |
| `PokeDaisy-NX-v1.6.2.1.zip` | 4,292,479 bytes | `AA830D378512F0BD5C13B674416B7974DBBE994BC6BD1FA863922673A9A11F32` |
| `pokedaisy.nro` (inside the ZIP) | 12,880,056 bytes | `BB6609E02FDE05A13CC49D5231CBE663562E6F752193AD3C203AB97A273F18F2` |

## Verification

- Clean configure and build with the devkitPro Switch toolchain, devkitA64 GCC
  16.1.0 and SDL2 2.28.5.
- The ELF links with no undefined symbols; no `dlopen`/`dlsym` path is compiled
  in the static build.
- The NRO contains the `PokeDaisy` NACP and a 256x256 icon.
- The ZIP contains the NRO, text documentation and licences; its `roms/` folder
  contains only a placeholder README.
- First boot and longer play sessions on physical hardware are still pending.

## Credits and licence

- **PokeDaisy** by Lidor Itzhari and contributors:
  <https://github.com/lidor30/pokedaisy>
- **mGBA** by Vicki Pfau (endrift) and contributors, MPL 2.0:
  <https://github.com/mgba-emu/mgba>
- **SDL2** by Sam Lantinga and contributors, zlib licence:
  <https://github.com/libsdl-org/SDL>
- **devkitPro**, **devkitA64**, **libnx** and **switch-tools**:
  <https://devkitpro.org>

PokeDaisy is distributed under the GNU GPL v3 with an additional attribution
term. See `LICENSE` and `NOTICE` in the package. The additional term requires
keeping the credit **"Based on PokeDaisy by Lidor Itzhari -
https://github.com/lidor30/pokedaisy"** in the documentation and credits.

PokeDaisy NX is a fan project, not affiliated with or endorsed by Nintendo,
Game Freak, Creatures or The Pokémon Company. Pokémon and all related names are
trademarks of their respective owners; Game Boy, Game Boy Color and Game Boy
Advance are trademarks of Nintendo. No games, BIOS or game art are included.
