# Legacy removal plan

This is the deletion/replacement ledger for the Switch tree. It follows the
audit in [`AUDIT_100.md`](AUDIT_100.md) and the phase plan in
[`PORT_PLAN_100.md`](PORT_PLAN_100.md).

Rule: **delete only after the replacement is code-complete and tested**, never
while it is still the fallback. Keep every backend that is still the only
implementation of a feature.

## 1. Duplicate stacks that must disappear

| Duplicate | Current files | Replacement | Delete when |
|---|---|---|---|
| Old launcher drawing/input | `linux/library.c` old UI blocks | `linux/library_android.c` + the new launcher renderer | Launcher visual parity and host pages are code-complete |
| Old in-game host menus/pages | `linux/main.c` `pd_menu` pages | Android SETTINGS/HELP/GAME SETTINGS pages | The corresponding Android pages are native and games still work |
| Native invented Companion shell | `switch/ui/companion_ui.c`, `companion_party.c`, `companion_settings.c` | Android Companion renderer over `pd_ui`/`pd_snapshot` | All Companion tabs, MORE and SETTINGS are in the new renderer |
| Interim pause menu | `switch/ui/pause_ui.c` | Android `QuickMenu.kt` RING/GRID | RING and GRID are both native and tested |
| 3DS Companion drawing | `3ds/core/pd_ui_*.c` drawing paths | New Android Companion renderer | No native code calls the 3DS drawing; keep `pd_ui.c/h` state |
| 3DS library drawing | `3ds/core/pd_library*.c` | `linux/library_android.c` | No 3DS library page is referenced by Switch |
| Core Quick Menu drawing | `linux/quick_menu.c` drawing | Android Quick Menu renderer | Native Quick Menu replaces the fallback |
| Core pixel HUD | `linux/hud.c` drawing | Android `FieldHud` renderer | Native HUD covers every part/layout/look and the status bar |
| Old settings implementations | `library.c` old rows, `main.c` host rows, `companion_settings.c` | Android SETTINGS pages | All pages exist with one backend |
| Old game menu/legend | `library.c` menu/legend | `LibraryGameMenu`/`ButtonLegend` | Native menu handles every row and game |

## 2. File-by-file candidates

### Keep as backends

- `linux/library.c`: scanning, covers, metadata, saves, backups, favorites,
  hidden, `library_native_*`.
- `linux/main.c`: SDL/libretro host, paths, audio, pacing, HID, game loop.
- `linux/cover_png.c`, `3ds/desktop/pd_png.c`, `linux/host_io.c`.
- `linux/fly.c`, `flight.c`, `flash.c`, `field_items.c`, `wild.c`,
  `gb_field.c`, `polished_field.c`, `tm_teach.c`.
- `3ds/core/pd_save.c`, `pd_settings.c`, `pd_style.c/h`, `pd_snapshot.c`.
- `3ds/core/pd_ui.c/h` state model until the native renderer has its own state.
- `linux/hud.c` until the native HUD is complete.
- `switch/ui/ui_kit.c/h` until the texture/asset renderer replaces its
  primitives; then retire only the drawing helpers that were superseded.
- `switch/ui/input.c/h` until the unified focus/touch router exists; then fold
  it into that router.

### Delete after replacement

| File/path | Why |
|---|---|
| `switch/ui/companion_ui.c/.h` | Invented 2-tab shell, not Android |
| `switch/ui/companion_party.c/.h` | Invented party rendering; Android `PartyScreen`/`GbaPartySlot` is the truth |
| `switch/ui/companion_settings.c/.h` | Invented rows and pickers; Android Settings pages are the truth |
| `switch/ui/pause_ui.c/.h` | Interim list; Android Quick Menu RING/GRID replaces it |
| `linux/library.c` old UI blocks | Once `library_android.c` is complete; split data from drawing first |
| `linux/main.c` old `pd_menu` pages | Once Android pages replace SAVES FOLDER/HOTKEYS/GAME SETTINGS/RESTORE |
| `linux/quick_menu.c` drawing | After native RING/GRID; keep any action/label data still needed |
| `3ds/core/pd_ui_*.c` (drawing-only files) | After native Android Companion covers all tabs |
| `3ds/core/pd_library*.c` | After native launcher covers cards, cover, save tools |
| `linux/libretro-ds/*` | Not built on Switch; DS adapter pattern only |
| `linux/dsperate/*`, `linux/libretro-unified/*` | Not built on Switch; DS/alternate host leftovers |
| `linux/mac_menu.m/.h`, `windows/*`, `linux/win32_dl.h` | Not built on Switch |
| `3ds/ctr/devlink.*`, `3ds/desktop/pd_preview.c`, `pd_library_preview.c`, `pd_docs_shots.c`, `3ds/desktop/sim/*` | 3DS/dev-only |
| Old tests not in the Switch target (`linux/test_*.c`, `3ds/test/*`) | Host/dev tests; keep only if still run |

### Explicitly do not delete yet

- `hud.c` until the native HUD.
- `pd_ui.c/h` until the native Companion no longer reads its state.
- `pd_snapshot.c`, `pd_save.c`, `pd_settings.c`.
- `fly.c`, `flight.c`, `flash.c`, `field_items.c`, `wild.c`, `gb_field.c`,
  `polished_field.c`, `tm_teach.c`.
- `cover_png.c`, `pd_png.c`, `host_io.c`.
- `ui_kit.c/h`.

## 3. Build-file cleanup

- `switch/CMakeLists.txt`: remove replaced `switch/ui/*` sources from the
  target list; keep `ui_kit` and `input` until superseded.
- `switch/CMakeLists.txt`: drop `POCKET_NATIVE_UI` and the old/new `#ifdef`
  forks in `main.c` after the native path is the only path.
- `libretro/CMakeLists.txt`: replace `file(GLOB ../3ds/core/*.c)` with an
  explicit backend list once 3DS drawing files are retired; keep `pd_save`,
  `pd_settings`, `pd_style`, `pd_snapshot`, `pd_ui` state.
- `libretro/CMakeLists.txt`: remove `quick_menu.c` after native Quick Menu;
  keep `hud.c` until native HUD.
- `linux/CMakeLists.txt`: keep the Linux build configurable; apply exclusions
  only to the Switch target, or make the backend split shared.
- Remove `mac_menu`/Windows source blocks only when those files are deleted.

## 4. Verification gates

1. No `undefined reference`; the NRO still builds.
2. GB/GBC/GBA boot, save, state, fast-forward and rewind still work.
3. Touch and controller work on every remaining screen.
4. The removed path has no call sites (`rg` for the symbol/function).
5. The NRO hash and size are recorded; protected NROs untouched.
6. Hardware smoke test or explicit "hardware pending" note.

## 5. Phase mapping

| Phase | Legacy removed |
|---|---|
| L1 after launcher visual parity | old `library.c` menu/legend/header/settings/tools drawing; old launcher input |
| L2 after launcher host pages | old `main.c` `pd_menu` SAVES FOLDER/HOTKEYS/GAME SETTINGS/RESTORE paths |
| L3 after Companion shell | `switch/ui/companion_ui.c` + `companion_party.c` |
| L4 after Companion SETTINGS | `switch/ui/companion_settings.c` |
| L5 after Quick Menu | `switch/ui/pause_ui.c`, core `quick_menu.c` drawing |
| L6 after HUD | `linux/hud.c` drawing (keep data if needed) |
| L7 after tools/save editor | 3DS `pd_library_saves` drawing paths and dead host menu pages |
| L8 after DS/co-op/achievements | core dead host adapters and any remaining 3DS-only draws |
