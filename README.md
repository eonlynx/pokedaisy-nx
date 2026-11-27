<div align="center">
  <img src="docs/brand/avatar-512.png" alt="PokeDaisy NX" width="160">

  <h1>PokeDaisy NX</h1>

  <p>
    <strong>Pokémon, natively on Nintendo Switch.</strong><br>
    A homebrew <code>.nro</code> port of <a href="https://github.com/lidor30/pokedaisy">PokeDaisy</a>,
    running the project's mGBA-based libretro core and its SDL2 frontend.
  </p>

  <p>
    <a href="#install">Install</a> ·
    <a href="#features">Features</a> ·
    <a href="#controls">Controls</a> ·
    <a href="#status">Status</a> ·
    <a href="#building-from-source">Building</a> ·
    <a href="#documentation">Documentation</a>
  </p>
</div>

> [!IMPORTANT]
> **No games, ROMs or saves are included.** PokeDaisy NX does not contain a
> Pokémon ROM, a save file or extracted game data in this repository or in its
> release package. You need your own legally obtained copy of each game. This
> is an unofficial fan project, not affiliated with or endorsed by Nintendo,
> Game Freak, Creatures or The Pokémon Company.

> [!WARNING]
> **The first hardware test is still pending.** The NRO, static core and package
> are built and checked on the host, but no physical Switch has run the final
> package yet. Back up your SD card and your saves before testing, and expect
> issues on the first boot.

> [!NOTE]
> **This repository remains multiplatform.** The Android, 3DS, Linux, macOS,
> Windows and iOS builds remain in the tree; the Switch path is additive. The
> original PokeDaisy documentation is kept in
> [README-upstream.md](README-upstream.md); this README covers the Switch port
> and links to the shared developer notes.

---

## What it is

PokeDaisy NX runs the PokeDaisy companion on the Switch as a single homebrew
`.nro`. It links the project's **mGBA-based libretro core** statically and puts
the existing **SDL2 frontend** from `linux/` in front of it, so the companion,
HUD and menus are the same code the other PokeDaisy fronts use.

There is no emulator-inside-an-emulator and no separate `.so` file: the core is
part of the executable. The game's picture, the companion, the HUD, the quick
menu and the EXPAND / ZOOM views are all drawn by the core and presented by the
SDL2 host.

The Switch has one screen, so the layout is the single-screen one: the game
fills the display, the companion and HUD are drawn over it, and the game list is
the host's own library.

## Features

| | What to expect |
| :--- | :--- |
| **Native Switch homebrew** | A libnx `.nro` built with devkitA64 and SDL2. The mGBA core, the companion and the frontend are linked into one executable. |
| **Game Boy, Game Boy Color and GBA** | `.gb`, `.gbc` and `.gba` games and ROM hacks run on the project's mGBA libretro core. |
| **The PokeDaisy companion** | Party, bag, dex, map, guide and settings, the live HUD, and the quick menu with PC, FLY, TAKE OFF, FLASH, REPEL, BIKE and WILD ENCOUNTERS. |
| **EXPAND and ZOOM** | The core's widescreen overworld modes, with the HUD and touch panel drawn at the right scale. |
| **Game list** | The host's library with grid and list views, favorites, recently played, local covers and `gamelist.xml` metadata from your ROM folders. |
| **Saves and states** | Battery saves written back to `saves/` with automatic backups, save states in `states/`, and the host's save / load hotkeys. |
| **Fast-forward and rewind** | Configurable fast-forward speeds and a rewind buffer, as on the Linux front. |
| **Screen options** | The host's LCD filter and A/B button swap, saved with the rest of the settings. |
| **Full-screen SDL2 output** | The core's canvas is scaled to the console's panel; the window follows the display mode SDL2 reports. |

### What is not in this build

- **Nintendo DS games.** The DS path needs the separate DSperate core, which is
  not part of the static Switch link yet.
- **The armGBA core for GBA.** This build uses mGBA for GB, GBC and GBA. The
  armGBA core remains available to the Linux and libretro builds.
- **SteamGridDB cover downloads.** The Switch build has no `curl` or
  `posix_spawn`, so the library shows local covers only. Everything else in the
  game list works.
- **In-app updates and RetroAchievements.** The SDL2 frontend does not include
  the Android app's account, update or achievement services.

## Status

| | Status |
| :--- | :--- |
| Switch NRO build and static core link | Working on the host |
| SDL2 frontend, game list, saves, states | Implemented |
| GB / GBC / GBA through mGBA | Implemented |
| Companion, HUD, quick menu, EXPAND / ZOOM | Implemented in the core |
| Controller mapping and in-game menu | Implemented; Switch face-button labels kept |
| DS games | Not in this milestone |
| Online cover downloads | Disabled on Switch |
| First hardware boot | Pending |
| Android / 3DS / Linux / macOS / Windows / iOS | Kept in the tree |

The build and the port's structure are described in
[switch/PORT.md](switch/PORT.md). The shared engine notes remain in
[docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

## Install

Download `PokeDaisy-NX-v1.6.2.1.zip` from this repository's
[Releases](https://github.com/eonlynx/pokedaisy/releases) page, or build it
yourself (see [Building from source](#building-from-source)).

1. Unzip the archive at the **root** of the SD card. It contains:

   ```text
   sdmc:/switch/pokedaisy/
       pokedaisy.nro
       README.txt
       LICENSE
       NOTICE
       LICENSES/
       roms/
   ```

2. Put your legally obtained `.gb`, `.gbc` or `.gba` games directly in
   `sdmc:/switch/pokedaisy/roms/`. ROM hacks work the same way: put the patched
   ROM file in `roms/`.

3. Launch `pokedaisy.nro` from the Homebrew Menu. For the most available
   memory, use title takeover: hold **R** while opening any installed game,
   then choose `pokedaisy.nro`. Starting from the Album runs in applet mode,
   which has a smaller memory budget.

On first start the app creates `saves/` and `states/` beside the NRO. A game's
battery save is `saves/<ROM file name>.sav` (for example
`Pokemon Emerald.gba.sav`); automatic backups go under
`saves/pokedaisy-backups/`. Save states go in `states/`.

### Updating

Replace `sdmc:/switch/pokedaisy/pokedaisy.nro` with the new NRO. Your `roms/`,
`saves/` and `states/` folders stay where they are. If a release changes the
save or state format, the release notes will say so.

### Uninstalling

Delete `sdmc:/switch/pokedaisy/`. Back up `saves/` first if you want to keep
your progress.

## Controls

The Switch pad keeps its printed face-button labels: **A is A**, **B is B**,
**X is X**, **Y is Y**. The build ships with **A/B BUTTONS: SWAPPED** because
SDL names the Switch pad's buttons by position; you can switch it to NORMAL in
the in-game menu. The D-pad and the left stick both move. **L/R** are the GBA's
shoulder buttons; **ZL/ZR** reach the core as L2/R2.

| Context | Input | Action |
| :--- | :--- | :--- |
| In game | D-pad / left stick | Move |
| In game | A, B, X, Y | Game buttons |
| In game | **+** / **−** | START / SELECT |
| In game | **+** and **−** together | Open or close the in-game menu |
| In-game menu | A | Choose a row |
| In-game menu | B | Back |
| In-game menu | HOTKEYS | Assign fast-forward, rewind, save state, load state and the modifier |
| Game list | D-pad / left stick | Move |
| Game list | A | Open the selected game |
| Game list | B | Open the selected game's menu |
| Game list | L / R | Change view |
| Game list | **+** | Close the app |

Hotkeys are reassigned on the in-game menu's **HOTKEYS** page; the library's
**KEYBOARD** page assigns keyboard keys. The host's own settings are stored in
`sdmc:/switch/pokedaisy/host.ini`; the core's companion settings stay in its
own settings file under `saves/pokedaisy/`.

## Building from source

You need devkitPro with the Switch packages (`switch-dev`, `switch-sdl2`,
`switch-cmake` and `switch-tools`) and the two submodules the build uses:

```sh
git submodule update --init third_party/mgba third_party/zlib
cmake -G Ninja -S switch -B build-switch \
  -DCMAKE_TOOLCHAIN_FILE=$DEVKITPRO/cmake/Switch.cmake \
  -DCMAKE_BUILD_TYPE=Release
cmake --build build-switch
```

The result is `build-switch/pokedaisy-switch.nro`. To create the SD package:

```sh
python switch/package.py
```

That writes `dist/PokeDaisy-NX-v1.6.2.1.zip`, an SD-root archive with the NRO,
the package README, the licence, the notices and an empty `roms/` folder. It
never adds games, ROMs or saves.

The build is additive: the `libretro/CMakeLists.txt` `POCKET_STATIC_CORE`
option produces the static archive used here, while the normal shared-core
builds for Linux and the other fronts keep their existing path. See
[switch/PORT.md](switch/PORT.md) for the link model and the Switch-specific
changes.

## Documentation

| Document | What it covers |
| :--- | :--- |
| [switch/PORT.md](switch/PORT.md) | How the Switch port is put together: static core, frontend, data layout, build and packaging. |
| [README-upstream.md](README-upstream.md) | The original PokeDaisy documentation for Android, 3DS, Linux, macOS, Windows and iOS. |
| [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md) | The shared engine, game support and development notes. |
| [CHANGELOG.md](CHANGELOG.md) | Changes in the Switch port. |
| [RELEASE_NOTES_SWITCH.md](RELEASE_NOTES_SWITCH.md) | The current Switch release notes and artifact checksums. |
| [AI_DISCLOSURE.md](AI_DISCLOSURE.md) | How AI-assisted tooling was used for the port. |
| [NOTICE](NOTICE) | Third-party components, licences and attribution. |

## Credits

PokeDaisy NX is a port of [PokeDaisy](https://github.com/lidor30/pokedaisy) by
**Lidor Itzhari** and contributors. The companion, HUD, quick menu, game list
and the shared engine are their work; the Switch port adds the devkitA64 build,
the static link and the console's frontend path.

- **mGBA** by Vicki Pfau (endrift) and contributors runs the Game Boy, Game Boy
  Color and GBA games (MPL 2.0): <https://github.com/mgba-emu/mgba>
- **SDL2** by Sam Lantinga and contributors provides video, audio, input and the
  window on the console (zlib licence): <https://github.com/libsdl-org/SDL>
- **devkitPro**, **devkitA64**, **libnx** and **switch-tools** provide the
  toolchain and the homebrew runtime: <https://devkitpro.org>
- The **PokeDaisy** community, testers and everyone who reported issues on the
  other fronts.

The Switch port is maintained in this fork:
<https://github.com/eonlynx/pokedaisy>. All credit for the original project
remains with Lidor Itzhari and the PokeDaisy contributors.

## License

PokeDaisy is free software under the [GNU GPL v3](LICENSE), with one
[additional term](NOTICE): if you share PokeDaisy or anything built from it,
keep the credit **"Based on PokeDaisy by Lidor Itzhari -
https://github.com/lidor30/pokedaisy"** in its documentation and credits. Forks
must stay open source under the same licence.

PokeDaisy NX is a fan project, not affiliated with or endorsed by Nintendo,
Game Freak, Creatures or The Pokémon Company. Pokémon and all related names are
trademarks of their respective owners; Game Boy, Game Boy Color and Game Boy
Advance are trademarks of Nintendo. No games, BIOS or game art are included:
use your own legally dumped ROMs.
