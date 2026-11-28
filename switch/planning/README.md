# PokeDaisy NX - living plan

This directory is the entry point for what is done, what is missing, and in what
order. It does not replace the code or the area-specific documents; it links
them.

Documents reviewed to build it:

- PokeDaisy: `switch/PORT.md`, `switch/DAISY_LAUNCHER.md`,
  `switch/ANDROID_LAUNCHER_CHECKLIST.md`, `switch/UPSTREAM_BRANCHES.md`,
  `README.md`, `docs/manual/*`, `docs/DEVELOPMENT.md`.
- Fulldex: `docs/EXPANSION-ROADMAP.md`, `docs/DEVELOPING.md`,
  `frontend/cheats.h`, `frontend/gba_cheats.h`, `frontend/pokemon_hub.*`,
  `frontend/hub_link.*`, `frontend/switch_forwarder.*`,
  `third_party/PKSM-Core`.
- Emerald NX: `switch_port/FINAL_AUDIT_2026-11-25.md`,
  `switch_port/SWITCH_PORT_PLAN.md`, `switch_port/README.md`,
  `switch_port/src/switch_lifecycle.c`, `switch_input.c`, `switch_main.c`.
- mkxp-z Switch: `docs/SWITCH.md`, `README.md`,
  `switch/switch_swkbd.cpp`, `switch/switch_pickerui.cpp`.
- The-Oracles-Project-NX: `launcher/ui/ui_anim.c`,
  `launcher/pause.c`, `launcher/file_dialog.c`.

## Current status

| Item | Value |
|---|---|
| Branch | `switch/daisy-launcher` |
| Latest commit | `86295199` - *Switch: strict launcher audit, real menu actions and Swkbd* |
| Reference NRO | `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` |
| Size | 15,109,504 bytes |
| SHA-256 | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` |
| Undefined symbols | 0 |
| Hardware | **Final test pending** |

The TTF launcher is built and audited, but **it has not been tested on a
physical Switch yet**. The native 720p/1080p Companion has not started either:
what exists today is the core's 320x240 Companion scaled by the host.

This plan has not touched the NRO: it only adds documents under
`switch/planning/`.

## Naming

- **Phase 4 / Milestone B**: native floating Companion and pause/settings menus.
- **Phase 3**: melonDS and `.nds`; still pending and not moved ahead by Phase 4.
- **Milestone A**: reliable launcher (hardware + native + SET COVER) and
  **Launcher 1B** (visual parity + media page).
- **Milestone C**: tools (CHEATS, SAVE EDITOR, TRADE, PAL PARK/POKÉ TRANSFER).
- **Milestone D**: LINK PLAY and melonDS.
- **Milestone E**: extras (PKSM-Core Gen 4/5, ADD TO HOME, RA/cloud/media).

## What exists now

- Native TTF/Glass launcher at 1280x720 and 1920x1080, a **functional subset of
  the classic launcher**: five-action top bar, pills, list/grid, themes,
  `Swkbd` search/rename, delete, backups, hide, and settings.
- Visual parity still missing: PixelSmall as the default, three-copy text
  shadow, exact pixel frames, animated backdrop, badges, full ToolsPage, and the
  **media page** (`X`). See [`LAUNCHER_UI.md`](LAUNCHER_UI.md).
- GB/GBC/GBA with mGBA, EXPAND/ZOOM, HUD, Quick Menu, core Companion, saves,
  states, fast-forward, and rewind.
- mGBA performance baseline, `clkrst` at 1785 MHz, and HID touch.

> **The Companion already exists inside the core.** `libretro/CMakeLists.txt`
> compiles `3ds/core/*.c`, `hud.c`, and `quick_menu.c`; `pd_libretro.c` already
> draws the Companion, Quick Menu, and HUD. Phase 4 does not rewrite the logic:
> it replaces the 320x240 presentation with a native 720p/1080p TTF/Glass layer.
> The same applies to CHEATS, saves, and the rest: the engine is usually there;
> the Switch screen is missing.

## Now: next steps

1. **Test the current NRO on hardware** and record failures in
   `HARDWARE_TEST.md`.
2. **Harden native Switch**: `Swkbd`, touch in tabletop, lifecycle/exit, focus.
3. **Launcher 1B**: isolated prototype of the native shell with PixelSmall,
   exact pixel frames, animated backdrop, and the media page. See
   [`LAUNCHER_UI.md`](LAUNCHER_UI.md).
4. **SET COVER**: the smallest large feature, with a PNG/JPG loader already
   proven in Fulldex.
5. **Native Companion 4A-4C**: shared kit, core bridge, window + PARTY +
   SETTINGS.
6. **CHEATS**: existing engine (`pk_cheats.c`) plus list/loader and native UI.

## Index

| Document | Contents |
|---|---|
| [`SCHEDULE.md`](SCHEDULE.md) | Work order, dependencies, and size of each block. |
| [`DONE.md`](DONE.md) | What is done, commits, and artifacts. |
| [`PENDING.md`](PENDING.md) | Everything pending, with priority, size, and dependencies. |
| [`LAUNCHER_UI.md`](LAUNCHER_UI.md) | What the Android launcher is (classic + media), real typography, and the corrected 1B plan. |
| [`LAUNCHER_AUDIT.md`](LAUNCHER_AUDIT.md) | 1:1 launcher audit against `app/`: header, cards, menu, tools, settings, landscape. |
| [`RESEARCH.md`](RESEARCH.md) | Research already done, research still open, and its caveats. |
| [`NATIVE_SWITCH.md`](NATIVE_SWITCH.md) | Audit of Switch native calls: `Swkbd`, touch, lifecycle, clocks, exit, files. |
| [`REUSE.md`](REUSE.md) | Which Fulldex, Emerald NX, mkxp-z, and Oracles pieces can be reused, and which cannot. |
| [`HARDWARE_TEST.md`](HARDWARE_TEST.md) | On-console test checklist, NROs, and logs. |

## Project rules

- `app/src/main/kotlin/` is the visual and behavioural specification.
- `linux/library.c` is the data/action backend (`library_native_*`); its old
  drawing code is not the Switch UI.
- Switch UI is written under `switch/ui/` using PokeDaisy's language: TTF,
  Glass, light/dark themes, top bar, and tabs.
- Do not copy the UI of Fulldex, Emerald NX, mkxp-z, or Oracles. Reuse logic,
  loaders, structures, and patterns only.
- No dead buttons and no "Not available on Switch yet": an action is shown only
  when it has a real backend.
- No ROMs, saves, or copyrighted data.
- `M_CORE_GB` and `M_CORE_GBA` stay enabled.
- The NRO in `dist/` is not overwritten until the change is built and verified.
