# Hecho

Historial de lo que ya está en el árbol y en los NROs. “Hecho” significa compilado y auditado en host; **no** implica probado en hardware.

## Base del port

- [x] NRO único con el core mGBA libretro enlazado estáticamente (`POCKET_STATIC_CORE=ON`), sin `dlopen` ni `.so` en la SD.
- [x] `PD_STATIC_CORE` en `linux/main.c` para llamar a `retro_*` directamente.
- [x] `M_CORE_GB` y `M_CORE_GBA` intactos: `.gb`, `.gbc` y `.gba`.
- [x] mGBA con `-O3`; LTO opcional (`-DPOCKET_LTO=ON`).
- [x] Paridad de rendimiento: `idleOptimization=detect`, audio Switch 2048 + cola, pacing a 60 Hz con ratio de audio, renderer override, guardas del quick menu.
- [x] `clkrst` a 1785 MHz con restauración en pérdida de foco y salida.
- [x] Touch HID de libnx (`hidInitializeTouchScreen` / `hidGetTouchScreenStates`) mapeado desde 1280x720 al output.
- [x] SDL sin touch-mouse sintético para que un toque llegue una sola vez.
- [x] `romfs` con PixelSmall, PixelOperator, Atkinson Hyperlegible y sus licencias.
- [x] NACP, icono y `nx_create_nro`; `package.py` para el ZIP de SD.
- [x] `switch/CMakeLists.txt` con toolchain de devkitA64, SDL2/SDL2_ttf, `pd_puff` y `pd_png`.

## Launcher nativo

> El launcher actual es un **subconjunto funcional** del launcher clásico de Android. La paridad visual completa (PixelSmall por defecto, sombra de tres copias, marcos pixelados exactos, backdrop animado, badges, ToolsPage y página de medios) es **Launcher 1B** y sigue pendiente. Ver [`LAUNCHER_UI.md`](LAUNCHER_UI.md).

- [x] Canvas nativo 1280x720 / 1920x1080; `ui = H/360`.
- [x] Barra superior completa con flor, `POKéDAISY` y 5 acciones reales: sort, search, lista/grid, refresh, ayuda.
- [x] Sin rail lateral y sin botón `+`; Ajustes en `Y` (diseño aprobado).
- [x] Pills ALL / FAVORITES / RECENT / GB / GBC / GBA / DS / HACKS con color, icono y contador del backend.
- [x] Vista lista: portada, título, ruta, favorito, save, `⋮`, borde/fondo dorado.
- [x] Vista grid: portada, título, disquete, borde dorado.
- [x] Temas claro/oscuro, Glass cacheado, fondo con blobs.
- [x] Leyenda flotante `A OPEN / B OPTIONS / Y SETTINGS`.
- [x] Sort NAME / LAST PLAYED con selector real (`library_native_set_sort`).
- [x] Búsqueda con `Swkbd` y filtro real (`library_native_set_search`).
- [x] Menú de juego con acciones reales: FAVORITE/UNFAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE, DELETE.
- [x] RENAME con `Swkbd` y rename real del archivo.
- [x] DELETE con confirmación y borrado real.
- [x] RESTORE BACKUP con lista real de `saves/pokedaisy-backups` y confirmación de dos pasos.
- [x] HIDE y HIDDEN GAMES > SHOW ALL.
- [x] Ajustes del launcher: THEME/DARK MODE y HIDDEN GAMES.
- [x] Auditoría estricta: eliminados `"Not available on Switch yet"`, `SAVE FOLDER`, `ADD TO HOME`, `LINK PLAY`, `CHEATS`, `REPLACE/SET/RESET COVER`, `LOAD SAVE`, `SAVE EDITOR`, iconos y enums muertos.

## Core y experiencia in-game

- [x] Companion del core (`pd_ui`) con PARTY, BAG, DEX, MAP, GUIDE, SETTINGS y más.
- [x] Quick Menu del core en anillo/grid (`quick_menu.c`).
- [x] Field HUD (`hud.c`) con layouts y looks.
- [x] EXPAND / ZOOM y HUD del host a resolución de ventana.
- [x] Saves de batería con backups automáticos antes de abrir.
- [x] Save states y rewind.
- [x] Fast-forward configurable y FF smart.
- [x] Filtro LCD y swap A/B.
- [x] Panel táctil del core para DS cuando esté el core DS.
- [x] GB/GBC/GBA y hacks mediante `pd_configs_gen.h`.

## Documentación

- [x] `switch/PORT.md`: arquitectura del port, core estático, frontend, datos, build y limitaciones.
- [x] `switch/DAISY_LAUNCHER.md`: merge de `mac-launcher`, `clkrst`, HID, artefactos y guía de prueba.
- [x] `switch/UPSTREAM_BRANCHES.md`: auditoría de `macos-support` y `mac-launcher`.
- [x] `switch/ANDROID_LAUNCHER_CHECKLIST.md`: checklist del launcher Android/Switch.
- [x] `README.md`: descripción, features, instalación, build y “What is not in this build”.
- [x] `docs/manual/*`: especificación de Companion, cheats, saves, link play, Pal Park/Poké Transfer.

## Commits de referencia

| Commit | Qué |
|---|---|
| `c0918e11` | mGBA performance parity con FullDex. |
| `9d38d328` | Spike 1 del UI kit: TTF, touch, clocks, Glass. |
| `9bba2f04` | Merge de `origin/mac-launcher` en `switch/daisy-launcher`. |
| `0b0aec2f` | Integración Switch: `clkrst`, HID touch, guardas POSIX, viewport 2x. |
| `cf4fbd8b` | Launcher nativo Android-style y menú de juego (Fase 1B). |
| `3d3dac5c` | Menú recortado a acciones reales; `Swkbd` para search/rename. |
| `86295199` | Auditoría estricta del launcher, acciones reales y `Swkbd`. |

## Artefactos

| NRO | Tamaño | SHA-256 | Estado |
|---|---:|---|---|
| `PokeDaisy-NX-daisy-launcher-ttf.nro` | 15.109.504 | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` | Referencia actual; hardware pendiente |
| `PokeDaisy-NX-daisy-launcher.nro` | 13.322.424 | `3377B350503111E79C2D9121BB05DEC8244A6C114D8D1AFD9EDF54B3520B361A` | Launcher pixel anterior |
| `PokeDaisy-NX-mGBA-base.nro` | 13.277.368 | `BB64E04F57CA95304D0321A6C128633A88D4DCBBD6FFF6127F59ABBCCE9B16BE` | Base mGBA sin launcher/clock |
| `PokeDaisy-NX-mGBA-lto.nro` | 13.445.304 | `907DF694B1663BA8CBBF0018CE6127059914736161DAF0A404BC293395344865` | mGBA + LTO |

## Hecho pero sin verificar en hardware

- Arranque y salida con title takeover.
- `clkrst` y restauración al perder foco.
- Touch en handheld; tabletop está pendiente de corregir.
- `Swkbd`: funciona, pero el prompt no se ve bien y falta el preset.
- Companion/Quick Menu/HUD del core a 320x240 escalado.
- Audio, pacing y ausencia de crackle.
- Save/load states y backups.
- Covers locales y `gamelist.xml`.

La lista de comprobación está en [`HARDWARE_TEST.md`](HARDWARE_TEST.md).
