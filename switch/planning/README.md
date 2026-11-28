# PokeDaisy NX - living plan

This directory is the entry point for what is done, what is missing, and in what
order. It does not replace the code or the area-specific documents; it links
them.

## Governing rule

**Maximum fidelity to Android `app/` in landscape.** The Switch UI must look,
behave, and be structured like Android's single-screen landscape UI. The only
accepted differences are Horizon OS technical limits and the fact that the
Switch is always one landscape screen. Do not add features that Android does
not have. Reuse libnx, Fulldex, Emerald NX, and mkxp-z for technique, not for
the visible interface.

The full rule, the Android feature ledger, the approved platform differences,
and the legacy paths to retire are in
[`ANDROID_PARITY.md`](ANDROID_PARITY.md). That page wins over older decisions
in this directory.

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
| Latest code | 5A standardization and touch pass (commit recorded in [`DONE.md`](DONE.md)) |
| Reference NRO | `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` |
| Reference SHA-256 | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` |
| Latest test NRO | `dist/PokeDaisy-NX-companion-5a.nro` |
| Latest test SHA-256 | `5A4D61B604C36E4466592E16194BE68FE0383D9BAF7ECCB789A6C5A46FB9624C` |
| Audit NRO | `dist/PokeDaisy-NX-pre4c-audit.nro` |
| Audit SHA-256 | `DC3A1BC267988DFFE27457E96DFD67858D6EEEBDED11398BD974E1FBCAF80B08` |
| Undefined symbols | 0 |
| Hardware | **Final test pending** |

The TTF launcher is built and audited, but **it has not been tested on a
physical Switch yet**. The native Companion now has 4A (shared kit/bridge),
4B (native `L3` pause), the 4C base (floating window, PARTY, SETTINGS) and the
5A standardization/touch pass (alpha presenter, `ui_event` drag router, safe
party swap, unified volume/mute, PARTY INFO/EXP/palette). The pre-4C audit
reconciled the Android parity rule: the launcher must adopt Android's landscape
`GAMES / TOOLS / SETTINGS` rail, and the remaining Android-only features are
inventoried in [`ANDROID_PARITY.md`](ANDROID_PARITY.md). 4C.1 (Android RING/GRID
Quick Menu) is next.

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
- Native hardening: `Swkbd` preset/guide/cancel/log, tabletop touch, explicit
  `appletMainLoop`, exit mode, focus pause and clock restore.
- Companion 4A: shared `ui_kit` and `pd_core_ui` bridge.
- Companion 4B: native pause menu on `L3` with field quick actions, save/load,
  fast-forward, companion/settings, leave, confirmations, controller and touch.
- Companion 4C: native Android-style floating window (879x634 / 1317x950),
  PARTY with slots and MOVES/STATS/LEARN summary, SETTINGS with native pick-lists,
  and `L3` opening it instead of the 320x240 core Companion.
- Companion 5A: one alpha `ui_kit` surface/presenter (no key-color fringes),
  `ui_event` pointer/drag router with touch drag in launcher/pause/PARTY LEARN/
  SETTINGS, emulation frozen during party swaps, GAME VOLUME/MUTE unified in
  `pd_settings`, and PARTY INFO/EXP/types/gender plus `pd_party_source` palette.
- mGBA performance baseline, `clkrst` at 1785 MHz, and HID touch.

> **The Companion already exists inside the core.** `libretro/CMakeLists.txt`
> compiles `3ds/core/*.c`, `hud.c`, and `quick_menu.c`; `pd_libretro.c` already
> draws the Companion, Quick Menu, and HUD. Phase 4 does not rewrite the logic:
> it replaces the 320x240 presentation with a native 720p/1080p TTF/Glass layer.
> The same applies to CHEATS, saves, and the rest: the engine is usually there;
> the Switch screen is missing.

## Now: next steps

1. **Test `PokeDaisy-NX-companion-5a.nro` on hardware** and record failures in
   `HARDWARE_TEST.md`: window geometry, PARTY, summary, SWITCH, SETTINGS,
   pick-lists, L3, touch drag, input masking, tabletop, Swkbd, exit.
2. **Companion 4C.1**: Android RING/GRID Quick Menu on `L3`, reusing
   `linux/quick_menu.c` geometry/actions with native TTF and HID touch.
3. **Companion 4D-4F**: BAG, DEX, MAP, GUIDE, BATTLE, STATES, BOXES, CARD,
   NUZLOCKE, native HUD (including the missing GAME look and MOVE ADVICE part).
4. **Launcher 1B**: Android landscape rail (`GAMES / TOOLS / SETTINGS`),
   PixelSmall parity, exact frames, animated backdrop, badges, ToolsPage, media
   page. The previous no-rail decision is revoked. See
   [`LAUNCHER_UI.md`](LAUNCHER_UI.md).
5. **SET COVER** and **CHEATS**.

## Index

| Document | Contents |
|---|---|
| [`STANDARDIZATION.md`](STANDARDIZATION.md) | Compatibility/reuse audit, one renderer/input/path/data standard, regressions, adjusted 4C proposal. |
| [`ANDROID_PARITY.md`](ANDROID_PARITY.md) | Governing rule, Android feature ledger, approved differences, legacy paths, forgotten requirements. |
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

- `app/src/main/kotlin/` is the visual, structural, and behavioural
  specification, in its **landscape** form. See
  [`ANDROID_PARITY.md`](ANDROID_PARITY.md).
- Do not add features that do not exist in Android.
- Reuse a C/C++ menu from `linux/`, `windows-support`, `macos-support` or
  `mac-launcher` when it matches Android; adapt it to native 720p/1080p TTF.
- Every Android-touch surface must accept HID touch in handheld and tabletop.
- One `ui_kit` renderer, one input/focus/touch model, one path/save service and
  one data model. See [`STANDARDIZATION.md`](STANDARDIZATION.md).
- At most one build per turn; zero when no C/C++ changed.
- `linux/library.c` is the data/action backend (`library_native_*`); its old
  drawing code is not the Switch UI.
- Switch UI is written under `switch/ui/` using PokeDaisy's language: TTF,
  Glass, light/dark themes, the Android rail/header, and tabs.
- Do not copy the UI of Fulldex, Emerald NX, mkxp-z, or Oracles. Reuse logic,
  loaders, structures, and patterns only.
- No dead buttons and no "Not available on Switch yet": an action is shown only
  when it has a real backend.
- No ROMs, saves, or copyrighted data.
- `M_CORE_GB` and `M_CORE_GBA` stay enabled.
- The NRO in `dist/` is not overwritten until the change is built and verified.
- Update this directory after every block, including commits and artifacts.
