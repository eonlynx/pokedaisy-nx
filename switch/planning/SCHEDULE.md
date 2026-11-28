# Work schedule

No dates: availability and hardware testing decide. The order matters: each
block assumes the previous one.

Sizes: **S** (one session), **M** (2–4 sessions), **L** (1–2 weeks), **XL**
(several weeks / external dependency).

Project rules now include: **100% Android fidelity**, **reuse desktop C/C++
when it matches Android**, **HID touch on every Android-touch surface**, **one
renderer/input/path/data architecture**, and **at most one build per turn**
(zero when no C/C++ changed). See
[`STANDARDIZATION.md`](STANDARDIZATION.md).

Current position: **1 (native hardening)**, **3 (Companion 4A)**,
**4 (Companion 4B)**, **5 (Companion 4C base)**, **5a (standardization +
touch)** and **5c (classic launcher correction)** are implemented. Hardware
test of 0/1/2b/3/4/5/5a/5c is pending.
Next code block: **5b (4C.1 Android Quick Menu)**.

## Recommended order

| # | Block | Size | Depends on | Result |
|---|---|---|---|---|
| 0 | Test the current NRO on hardware | S | — | A list of real failures, not guesses |
| 0b | Pre-4C audit, cleanup, and parity rule | M | 0 | Dead code removed; Android ledger and rail correction documented |
| 0c | Standardization and reuse audit | M | 0b | One renderer/input/path/data standard; regression and reuse report |
| 1 | Harden native Switch | M | 0 | Correct `Swkbd`, tabletop touch, exit/focus |
| 2 | SET COVER + RESET COVER | M | 1 | User PNG/JPG covers in `covers/` |
| 2b | Launcher 1B: Android landscape rail, visual parity, media page | L | 0, 0b, 1 | Rail, PixelSmall, exact frames, animated backdrop, badges, media page |
| 3 | Companion 4A: `ui_kit` + `pd_core_ui` bridge | M | 0 | Shared base, no visual change |
| 4 | Companion 4B: native pause menu | M | 3 | `L3` opens a real TTF/Glass menu (interim; Android Quick Menu in 4C.1) |
| 5 | Companion 4C: shell + PARTY + SETTINGS | L | 4 | Floating window operational; 5A standardization applied |
| 5a | 4C revision: renderer/input/touch standardization | M | 5, 0c | Alpha presenter, pointer/drag router, safe swap, unified volume/mute, PARTY INFO/EXP |
| 5c | Launcher correction: reuse `library.c` | M | 5a | Remove `launcher_ui`; classic renderer, Android icons, 6 header actions, touch drag |
| 5b | Companion 4C.1: Android Quick Menu RING/GRID | M | 5a | `L3` becomes Android's Quick Menu |
| 6 | Companion 4D: BAG, DEX, MAP, GUIDE | L | 5 | Main tabs complete |
| 7 | Companion 4E: BATTLE, STATES, BOXES, CARD, NUZLOCKE | L | 6 | Parity with `pd_ui` |
| 8 | Companion 4F: native HUD and polish | M | 7 | No pixel UI left in-game; GAME look, MOVE ADVICE, status bar, shaders, overlays |
| 9 | CHEATS | M | 3 | `pk_cheats` + list + native UI |
| 10 | Native Gen 3 SAVE EDITOR | L | 3 | `pd_save.c` with PokeDaisy UI |
| 11 | Gen 3 TRADE SAVES | M | 10 | `pd_trade` with native UI |
| 12 | PKSM-Core Hub: TRADE SAVES, PAL PARK, POKÉ TRANSFER | XL | 9, 11 | Gen 3–7 with real rules |
| 13 | Gen 4/5 SAVE EDITOR with PKSM-Core | XL | 12 | Optional DS editor |
| 14 | Local LINK PLAY | XL | 3 | `pk_link.c`, 2–4 games |
| 15 | melonDS DS | XL | 0 | `.nds` in the NRO |
| 16 | ADD TO HOME (forwarders) | L | 0 | HOME Menu icons |
| 17 | Optional: RA, cloud, media, themes | XL | — | Backlog |

## Milestones

### Milestone A - "Reliable launcher"
- 0, 0b, 1, 2, and 2b.
- The current launcher is tested, the keyboard is visible, tabletop works,
  covers can be changed without a PC, and the native shell reaches Android's
  landscape rail, classic visual parity, and the media page.
- Does not touch the Companion.

### Milestone B - "Native Companion"
- 3, 4, 5, 5a, 5b, 6, 7, and 8.
- The in-game experience stops being scaled 320x240 and becomes TTF/Glass at
  the real resolution, with Android's Quick Menu and Companion structure.
- Keeps `pd_ui` as the state machine.

### Milestone C - "Tools"
- 9, 10, 11, and 12.
- Cheats, Gen 3 editor, Gen 3 trade, and the Gen 3–7 Hub.
- PKSM-Core enters here (C++20, GPL-3.0).

### Milestone D - "Multiplayer and DS"
- 14 and 15.
- Local link and melonDS.
- Online co-op stays out until a Switch transport exists.

### Milestone E - "Extras"
- 13, 16, 17.
- Full DS editor, forwarders, RA/cloud/media.

## What can run in parallel

- SET COVER (2) can go before or after 3–4; it does not depend on the
  Companion.
- CHEATS (9) can run in parallel with 5–7 if it touches different files.
- Documentation and hardware tests do not block code.

## What not to start yet

- **Online CO-OP**: the Kotlin transport is not on Switch. Fulldex's
  `hub_link.cpp` is a reference, not playable co-op.
- **ADD TO HOME**: needs NCA forwarders, assets, and sigpatches; it blocks
  nothing.
- **ACHIEVEMENTS screens**: there is no rcheevos backend in the current NRO.
- **LOAD SAVE / SAVE FOLDER screens**: there is no system file picker; they need
  a dedicated folder and a custom picker.
- **PAL PARK / POKÉ TRANSFER**: better on PKSM-Core than rewriting the Kotlin
  logic.

## Definition of done

A block is done when:

1. it builds with no undefined symbols;
2. it does not break GB/GBC/GBA;
3. it has controller and touch navigation;
4. it shows no action without a backend;
5. it is tested on hardware or explicitly marked "hardware test pending";
6. the resulting NRO and its hash are recorded in `HARDWARE_TEST.md` or
   `DONE.md`.
