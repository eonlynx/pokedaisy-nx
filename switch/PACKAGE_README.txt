PokeDaisy NX - PokeDaisy for Nintendo Switch
============================================

An unofficial homebrew port of PokeDaisy. It runs Game Boy, Game Boy Color and
Game Boy Advance Pokemon games and ROM hacks with the PokeDaisy companion, HUD
and quick menu. No games, ROMs, saves or game data are included.

Install
-------

1. Extract this folder at the root of the SD card:

       sdmc:/switch/pokedaisy/pokedaisy.nro

2. Put your legally obtained .gb, .gbc or .gba files directly in:

       sdmc:/switch/pokedaisy/roms/

3. Launch pokedaisy.nro from the Homebrew Menu. For the most available memory,
   hold R while opening an installed game and choose pokedaisy.nro (title
   takeover). The Album starts homebrew in applet mode with less memory.

On first start the app creates:

       sdmc:/switch/pokedaisy/saves/
       sdmc:/switch/pokedaisy/states/

Battery saves are written to saves/. Automatic backups are kept in
saves/pokedaisy-backups/. Save states are in states/. Replace only the NRO to
update; your games, saves and states stay in place.

What this build does not include
--------------------------------

- Nintendo DS games (the DSperate core is not linked yet).
- GBA games on the armGBA core; this build uses mGBA for GB, GBC and GBA.
- SteamGridDB cover downloads. Local covers and gamelist.xml metadata work.

Controls
--------

The face buttons keep their printed labels (A is A, B is B); A/B BUTTONS is
SWAPPED by default and can be changed in the in-game menu. + and - are START
and SELECT. Press + and - together to open the in-game menu. In the game
list, A opens a game, B opens its menu and L/R change the view.

Credits and licence
-------------------

Based on PokeDaisy by Lidor Itzhari - https://github.com/lidor30/pokedaisy
Switch port maintained at https://github.com/eonlynx/pokedaisy

PokeDaisy is distributed under the GNU GPL v3 with an additional attribution
term. See LICENSE and NOTICE. The third-party licences are in LICENSES/.
mGBA is by Vicki Pfau and contributors (MPL 2.0). SDL2 is by Sam Lantinga and
contributors (zlib licence). Built with devkitPro, devkitA64, libnx and
switch-tools.

This is a fan project, not affiliated with or endorsed by Nintendo, Game Freak,
Creatures or The Pokemon Company. Use your own legally dumped ROMs.
