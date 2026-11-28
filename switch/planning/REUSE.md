# Cross-project reuse

What can be taken from each tree, what is only a reference, and what must not be
touched.

## Mandatory rules

1. **100% Android fidelity** (`app/`, landscape) is the target. Reuse C/C++
   from `linux/`, `windows-support`, `macos-support` or `mac-launcher` when it
   really matches Android, and adapt it to native 720p/1080p with TTF.
2. **Every Android-touch surface must accept HID touch** on Switch (handheld and
   tabletop), not only the controller.
3. **One renderer, one input/focus/touch model, one path/save model and one
   data model.** Standardize on every commit.
4. **At most one build per turn.** Zero builds when no C/C++ changed.

The full audit, incompatibilities and the adjusted 4C proposal are in
[`STANDARDIZATION.md`](STANDARDIZATION.md). The 100% source audit is in
[`AUDIT_100.md`](AUDIT_100.md) and [`PARITY_GAPS.md`](PARITY_GAPS.md).

## 100% audit reuse map

| Piece | Reuse | Not reuse |
|---|---|---|
| Android `app/` Compose | Structure, geometry, strings, behaviour, assets as specification | Kotlin/JVM runtime on Horizon |
| Portable C `pk_call`, `pk_flight`, `pk_wide`, `pk_wide_gb`, `pk_gb_field`, `fly`, `flight`, `flash`, `field_items`, `wild`, `gb_field`, `polished_field` | Already in the Switch libretro core | — |
| Portable C `pk_state`, `pk_savevf`, `pk_host`, `pk_rewind`, `pk_cheats`, `pk_link`, `pk_coop*` | Link into the Switch host after thread/ABI validation | JNI wrappers |
| 3DS `pd_ui.c/h` | State model/actions until the native Companion owns state | 320×240 drawing, 3DS hit maps |
| 3DS `pd_save.c`, `pd_snapshot.c`, `pd_settings.c`, `pd_style.h` | Engines/data | Pixel windows |
| `linux/quick_menu.c` | Action list, RING/GRID geometry reference | 320×240 drawing |
| `linux/hud.c` | Part/layout/state and hit model | Pixel drawing, once native HUD exists |
| `linux/library.c` | Scan/covers/saves/titles/backups/`library_native_*` | Old 640×360 UI/menus |
| `linux/main.c` | SDL/libretro host, HID, pacing, paths | Old `pd_menu` pages |
| `linux/cover_png.c`, `pd_png.c` | PNG decode/write | — |
| `switch/ui/ui_kit.c` | Low-level canvas/TTF/present until the texture renderer replaces it | Invented layouts |
| Kotlin save/trade/Pal Park/Transfer/Collection/BPS/archive/cheat logic | Logic to port to C or a native host | Kotlin runtime |
| Android network/media/accounts | Protocol reference only | Android HTTP/SAF/Presentation/GLES/AudioTrack/Firebase |

Generated assets must come from `gen_icons.py`, `gen_tool_icons.py`,
`gen_library_icons.py`, `gen_ui_atlas.py` or `gen_manual.py`.
`gen_tool_icons.py` emits the raw RGBA tool tiles (`TOOL_*_RGBA[1024]`) used
by the pre-rendered TOOLS card cache; `gen_ui_atlas.py` regenerates the UI
headers; `gen_manual.py` turns `docs/manual/` into the offline DocsReader
(`linux/manual_docs.h`). Do not reuse old pixel drawings that are not the
Android asset. Legacy deletion is in
[`LEGACY_REMOVAL.md`](LEGACY_REMOVAL.md).

## General rule

- **Android `app/` in landscape**: the structural and visual specification.
  See [`ANDROID_PARITY.md`](ANDROID_PARITY.md).
- **Logic, loaders, structures, and rules**: reuse.
- **UI**: do not copy. Every Switch screen is written under `switch/ui/` with
  TTF/Glass and PokeDaisy's Android design.
- **Platform code**: only libnx/Horizon; never Android, macOS, Windows, or 3DS.

---

## 0. Existing frontends vs the 4C Companion

| Source | What it is | Reusable for 4C? |
|---|---|---|
| Android `app/` | Compose/Kotlin, the visual and structural spec | **No code reuse on Horizon** (JVM/Compose). Reuse geometry, colours, text keys, and behaviour as the specification. Party-slot PNGs are generated from ROM data (`RomArt`, `gen_party_assets.py`) and are not copied. |
| `linux/library.c` + `linux/mac_menu.m` (Mac launcher) | 640x360 pixel Daisy Launcher, covers, game menu, Cocoa menu bar | **Data/actions yes**, drawing **no**. Fixed pixel layout (`HEADER_H 30`, 240-wide menus, bitmap font); scaling it to 720p breaks the native-resolution rule. |
| `linux/quick_menu.c` | 320x240 RING/GRID Quick Menu | **Geometry/steps and action model yes** for 4C.1; TTF/ARGB presentation no. |
| `linux/hud.c` | Pixel HUD over the core canvas | **Data and hit model yes** for 4F; pixel drawing no. |
| `3ds/core/pd_ui*` | Companion state machine and 320x240 drawing | **State/data/actions yes** (`pd_snapshot`, `pd_settings`, party/settings logic); pixel drawing no. |
| `3ds/host/pd_session.c` | 3DS host action handling (swap, trade evo, item take) | **Reference for backend behaviour**, not portable as-is. |
| `windows-support` | The same SDL2 frontend in `linux/`; no separate native UI | No extra UI to reuse. |
| `macos-support` / `mac-launcher` | The Mac SDL2 frontend plus Cocoa menu/updater | Same as Linux: backend yes, visible UI no. |
| `switch/ui/ui_kit.c` + `pause_ui.c` | Native ARGB/TTF kit and native panel | **Yes**: the base for the 4C shell. |

Conclusion: no existing frontend provides an Android-style native 720p floating
Companion. 4C is a new C shell under `switch/ui/`, using `ui_kit`,
`pd_snapshot`, `pd_settings`, and the Android `SidePanel.kt` geometry/colours.

## 1. PokeDaisy 3DS (`3ds/core`)

| Piece | Files | Key functions | Use |
|---|---|---|---|
| Full Companion | `pd_ui.c/.h`, `pd_ui_party.c`, `pd_ui_bag.c`, `pd_ui_dex.c`, `pd_ui_map.c`, `pd_ui_guide.c`, `pd_ui_battle*.c`, `pd_ui_states.c`, `pd_ui_boxes.c`, `pd_ui_card.c`, `pd_ui_nuzlocke.c`, `pd_ui_widgets.c` | `pd_ui_draw`, `pd_ui_update`, `pd_ui_touch`, `pd_ui_tick`, `pd_ui_back`, `pd_ui_next_tab`, `pd_ui_take_action`, `pd_ui_settings_control`, `pd_ui_summary_*`, `pd_ui_dex_*` | Native Companion state machine. Kept. |
| Settings | `pd_ui_settings.c` | Groups GAME / FF-SPEED / SOUND / GAMEPLAY / SCREEN / COMPANION / APP | Exact row/value catalogue. |
| Live data | `pd_snapshot.c/.h` | `pd_snapshot_read`, `pd_mon`, party, bag, dex, map, trainer, money, flags | Companion data source. |
| Persistence | `pd_settings.c/.h` | `pd_settings_defaults/load/save` | Already used. |
| Gen 3 save editor/trade | `pd_save.c/.h`, `pd_library_saves.c` | `pd_save_parse/build`, `pd_save_set_*`, `pd_trade`, `pd_trade_back` | Gen 3 editor and trade engine. `pd_library_saves.c` is the flow reference. |
| PC, card, nuzlocke | `pd_boxes.c`, `pd_card.c`, `pd_nuzlocke.c` | Box, trainer card, run APIs | BOXES/CARD/NUZLOCKE tabs. |
| Art | `pd_icon.c`, `pd_party_art.c`, `pd_romart.c`, `pd_style.c` | `pd_draw_mon_icon`, `pd_draw_item_icon`, `pd_cur` palettes | Icons and colours. Text becomes TTF. |
| 3DS orchestration | `3ds/host/pd_session.c/.h` | `overlay_update`, `pd_ui_draw`, `quick_draw`, `hud_draw`, input, focus stripe | Integration reference; not portable as-is because of the 3DS host. |
| PNG | `3ds/desktop/pd_png.c` | — | Already used by Switch. |
| 3DS GPU | `3ds/ctr/gpu.c` | — | Not portable. |

---

## 2. PokeDaisy Linux (`linux/`)

| Piece | Files | Functions | Use |
|---|---|---|---|
| Quick Menu | `quick_menu.c/.h` | `quick_draw`, `quick_step`, `quick_hit`, `quick_list_draw`, `quick_list_hit`, `quick_set_grid`, `quick_finish`, `quick_label` | Already in the NRO. Base for the pause/action menu. |
| Field HUD | `hud.c/.h`, `hud_style.h` | `hud_draw`, `hud_step`, `hud_first`, `hud_focus_draw`, `hud_key`, `hud_panel`, `hud_tile`, `hud_party_draw` | Already in the NRO. Phase 4F. |
| DS Companion adapter | `libretro-ds/companion_ui.cpp/.h` | `DsCompanionUi::draw/control/touch/wheel/companion_id/hud_id` | Best pattern for wrapping `pd_ui` with a custom layout and touch. Port the pattern to C. |
| DS layout | `libretro-ds/layout.cpp/.h` | `ds_arrange`, `ds_compose` | Floating-window ideas only; not for GBA/GB. |
| DS style | `dsperate/companion_style.h`, `companion.cpp`, `frontend.cpp`, `touch.h` | Backdrops, colours, pointer | Colours and touch handling. |
| Field actions | `field_items.c`, `fly.c`, `flight.c`, `flash.c`, `wild.c`, `gb_field.c`, `polished_field.c` | PC, FLY, FLIGHT, FLASH, REPEL, BIKE, WILD | Already linked into the core. |
| Cover PNG | `cover_png.c/.h` | `cover_png_square` | SET COVER; PNG only. JPG missing. |
| Saves/backups | `host_io.c/.h` | states, backups | Already used. |
| macOS menu | `mac_menu.m` | Cocoa | Not portable. |

---

## 3. Windows / `origin/drake-dot-o/windows-support`

| Piece | Files | Functions | Use |
|---|---|---|---|
| Host overlay | `windows/ds-core/pd_ds_overlay.cpp/.h` | `overlay_load/reset/tick/open/menu_open/pointer/wheel/keys/compose`, `overlay_state_save/load`, `overlay_fast_forward` | Blueprint for connecting a native overlay to the core: open/close, pointer, keys, composition. |
| Status bar | `linux/status_bar.c/.h` (that branch only) | `status_bar_draw` | In-game bar: title, place, money, clock, battery. Reusable. |
| DS core / UWP / RA | `windows/ds-core/pd_ds_core.cpp`, `windows/uwp/*`, `windows/ra.c` | — | Windows-specific; no. |

---

## 4. Fulldex (`fulldex/`)

Fulldex is GPL-3.0. PKSM-Core is also GPL-3.0. `stb_image` is public
domain/MIT. All compatible with PokeDaisy, but notices must be added.

| Feature | Files | What it provides | Portability |
|---|---|---|---|
| DS CHEATS | `frontend/cheats.h`, `builtin_cheats.h` | Loader for `.txt`/`.mch`/`usrcheat.dat`, folders, search, 15 popular codes per release | melonDS engine; do not copy. Reuse the list/loader model. |
| GBA CHEATS | `frontend/gba_cheats.h`, `gba/frontend/main.cpp` | 15 built-in GBA cheats (walls, money, candies, Master Balls, shiny, catch, HP, PP, EXP, no wild, eggs, badges, TMs, dex, fly) | C++ with `Bus`; port the logic to C or use `pk_cheats.c`. |
| TRADE SAVES | `frontend/pokemon_hub.h/.cpp` | `Save::Open`, `CanMove`, `Move`, `CanSwap`, `Swap`, `Pack`, `CanReceive`, `Receive`, `Commit`, Gen 3–7 | C++20 + PKSM-Core. Reusable on Switch. |
| Wi-Fi trades | `frontend/hub_link.h/.cpp` | Host/browse/join/online, UDP/TCP, relay, offers | POSIX sockets + libcurl; portable to libnx. |
| PAL PARK / POKÉ TRANSFER | `frontend/pokemon_hub.h/.cpp` | `Sav::transfer`, `invalidTransferReason`, rules and losses | C++20 + PKSM-Core. The missing engine. |
| Gen 1–9 save engine | `third_party/PKSM-Core/include/sav/Sav.hpp` | `money`, `item`, `pkm`, `partyCount`, `dex`, `boxName`, etc. | C++20; builds on Switch in Fulldex with `SSR_POKEMON_HUB=ON`. |
| SET COVER | `frontend/launcher.h` (`LoadArt`, `LoadSquareArt`, `ImportArt`, `ApplyArt`), `switch_platform.cpp` | PNG/JPG through `stb_image`, hash storage in `artwork/`, choice in `fulldex-art.txt`, restore original | Direct; adapt folder and UI. |
| ADD TO HOME | `frontend/switch_forwarder.h/.cpp` | `SwitchForwarder::Install`, NCAs, RomFS, icons, args | Switch; needs assets and sigpatches. Optional. |
| Memory Link | `frontend/memory_link.h` | Black/White -> B2/W2 | C++ header; portable. |
| Combined Pokédex | `frontend/dex_page.h` | Combines dexes from every save | C++ header; optional. |
| Save health/backups | `save_backups.h`, `saves_page.h` | Save health, restore, import/export, states | Model; PokeDaisy already has backups. |
| Trade evolutions via ROM | `trade_evolutions.cpp` | Patches the ROM for trade evolutions | Alternative to `pd_save.c`; not required. |
| GBA Companion | `gba_companion.h`, `gba_dex.h`, `gba_guides.h` | GBA/hack readers, dex, guides | Reference; PokeDaisy already has `pd_configs_gen.h`. |
| Switch network | `achievements_http.cpp` | `socketInitializeDefault`, libcurl, shutdown | Reference for Hub/RA. |

**Do not copy:** `launcher.h`, `ui_settings.h`, `glass.h` (UI), `main.cpp` (its
menu), `gba/frontend/main.cpp` (its player).

Note: Fulldex's Hub is behind `SSR_POKEMON_HUB` (off by default) and builds on
Switch with `-DSSR_POKEMON_HUB=ON`. The engine and screens exist; official
builds do not enable them.

---

## 5. Emerald NX (`emerald-3ds/switch_port`)

This is a 32-bit engine port with its own loader; its loader and renderer are
not reused. Its native layer is:

| Piece | File | What it provides |
|---|---|---|
| Lifecycle | `src/switch_lifecycle.c` | `appletHook`, `appletMainLoop`, focus, exit request. |
| Input/touch | `src/switch_input.c` | `padConfigureInput`, `padInitializeDefault`, tabletop touch, 1280x720 mapping. |
| Exit | `src/switch_main.c` | `__nx_applet_exit_mode = 1`, `__libnx_exit`, `fsdevMountSdmc`, early log. |
| Clock | `src/switch_clock.c` | `clkrst` CPU and restore. |
| Audio | `src/switch_audio.c` | audout feeder; not applicable to SDL2, but a reference. |
| FS | `src/switch_fs.c` | `sdmc:`/`romfs:`; useful for debugging. |
| Packaging/logs | `switch_port/README.md`, `FINAL_AUDIT` | Log rotation, breadcrumbs, title takeover. |

---

## 6. mkxp-z Switch (`mkxp-zSwitchPort`)

| Piece | File | What it provides |
|---|---|---|
| Keyboard | `switch/switch_swkbd.cpp` | `swkbdCreate` + `swkbdConfigMakePresetDefault` + `swkbdShow`; cancellation as 0. |
| Touch/pad picker | `switch/switch_pickerui.cpp` | `hidInitializeTouchScreen`, `padInitializeDefault`, tap/drag, `appletMainLoop`. |
| Lifecycle | `docs/SWITCH.md` | `appletMainLoop` every frame, focus pause, clocks on return. |
| CPU | `switch/switch_main.cpp` | 1785 boost with `noboost.txt`; `userAppInit`/`userAppExit`. |
| Picker/zip | `switch/switch_gamepicker.cpp` | Game list, ZIP extraction, controller profiles. |
| Logs | `switch/DEBUGGING.md` | Rotation and breadcrumbs. |

Do not copy its Ruby runtime or UI.

---

## 7. The-Oracles-Project-NX (`launcher`)

MIT licence in `ui/ui_anim.c`; the rest of the launcher is its own visual
language.

| Piece | File | What it provides |
|---|---|---|
| Animations | `ui/ui_anim.c/.h` | Tween with Bézier curves, `ease` and `ease_swift`; portable to C. |
| Native pause | `pause.c/.h` | Pause menu over the game, focus, touch, toasts. |
| Text/fonts | `ui/ui_font.c/.h` | CSS-like metrics; reference, not needed with SDL_ttf. |
| File picker | `file_dialog.c/.h` | Confirms Switch has no system dialog; folder pattern. |
| Cheats UI | `ui/ui_page_cheats.c` | List/toggle pattern; not the engine. |

---

## 8. Decision matrix

| Feature | Engine | UI | Dependency | Verdict |
|---|---|---|---|---|
| SET COVER | Fulldex `ImportArt` + `stb_image` | PokeDaisy | `stb_image` | **Do first** |
| CHEATS | PokeDaisy `pk_cheats.c` + Fulldex list | PokeDaisy | mGBA | **Do soon** |
| Gen 3 SAVE EDITOR | PokeDaisy `pd_save.c` | PokeDaisy | — | **Do** |
| Gen 3 TRADE SAVES | PokeDaisy `pd_trade` | PokeDaisy | — | **Do** |
| Gen 4/5 TRADE SAVES | Fulldex `PokemonHub` | PokeDaisy | PKSM-Core C++20 | **Large phase** |
| PAL PARK / POKÉ TRANSFER | Fulldex `PokemonHub` | PokeDaisy | PKSM-Core | **Large phase** |
| LINK PLAY | PokeDaisy `pk_link.c` | PokeDaisy | mGBA lockstep | **Large phase** |
| Online CO-OP | PokeDaisy `pk_coop*.c` + transport | PokeDaisy | network | **Out for now** |
| ADD TO HOME | Fulldex `SwitchForwarder` | PokeDaisy | assets/sigpatches | **Optional** |
| melonDS | DS core | PokeDaisy | deko3D/JIT | **Large phase** |

---

## 9. Licences and notices

- PokeDaisy: GPL-3.0 with the line "Based on PokeDaisy by Lidor Itzhari".
- Fulldex: GPL-3.0.
- PKSM-Core: GPL-3.0 (FlagBrew; parts from PKHeX).
- `stb_image`: public domain / MIT.
- Oracles `ui_anim.c`: MIT.
- Fulldex `switch_forwarder.cpp`: adapted from sphaira; keep its notice.

If code is copied, add the file to `NOTICE`/`LICENSES` and keep the original
header.
