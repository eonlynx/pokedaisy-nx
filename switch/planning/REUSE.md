# Reutilización entre proyectos

Qué se puede tomar de cada árbol, qué es solo referencia y qué no se toca.

Regla general:

- **Lógica, loaders, estructuras y reglas**: se reutilizan.
- **UI**: no. Toda pantalla de Switch se escribe en `switch/ui/` con TTF/Glass y el diseño de PokeDaisy.
- **Código de plataforma**: solo si es libnx/Horizon; nunca Android, macOS, Windows o 3DS.

---

## 1. PokeDaisy 3DS (`3ds/core`)

| Pieza | Archivos | Funciones clave | Uso |
|---|---|---|---|
| Companion completo | `pd_ui.c/.h`, `pd_ui_party.c`, `pd_ui_bag.c`, `pd_ui_dex.c`, `pd_ui_map.c`, `pd_ui_guide.c`, `pd_ui_battle*.c`, `pd_ui_states.c`, `pd_ui_boxes.c`, `pd_ui_card.c`, `pd_ui_nuzlocke.c`, `pd_ui_widgets.c` | `pd_ui_draw`, `pd_ui_update`, `pd_ui_touch`, `pd_ui_tick`, `pd_ui_back`, `pd_ui_next_tab`, `pd_ui_take_action`, `pd_ui_settings_control`, `pd_ui_summary_*`, `pd_ui_dex_*` | Máquina de estados del Companion nativo. Se conserva. |
| Ajustes | `pd_ui_settings.c` | Grupos GAME / FF-SPEED / SOUND / GAMEPLAY / SCREEN / COMPANION / APP | Catálogo exacto de filas y valores. |
| Datos vivos | `pd_snapshot.c/.h` | `pd_snapshot_read`, `pd_mon`, party, bag, dex, map, trainer, money, flags | Fuente de datos del Companion. |
| Persistencia | `pd_settings.c/.h` | `pd_settings_defaults/load/save` | Ya se usa. |
| Save editor/trade Gen 3 | `pd_save.c/.h`, `pd_library_saves.c` | `pd_save_parse/build`, `pd_save_set_*`, `pd_trade`, `pd_trade_back` | Motor del editor y trade Gen 3. La UI de `pd_library_saves.c` es guía de flujo. |
| PC, card, nuzlocke | `pd_boxes.c`, `pd_card.c`, `pd_nuzlocke.c` | APIs de cajas, trainer card, run | Tabs BOXES/CARD/NUZLOCKE. |
| Arte | `pd_icon.c`, `pd_party_art.c`, `pd_romart.c`, `pd_style.c` | `pd_draw_mon_icon`, `pd_draw_item_icon`, paletas `pd_cur` | Iconos y colores. El texto se sustituye por TTF. |
| Orquestación 3DS | `3ds/host/pd_session.c/.h` | `overlay_update`, `pd_ui_draw`, `quick_draw`, `hud_draw`, input, focus stripe | Referencia de integración; no portable tal cual por el host 3DS. |
| PNG | `3ds/desktop/pd_png.c` | — | Ya usado por Switch. |
| GPU 3DS | `3ds/ctr/gpu.c` | — | No portable. |

---

## 2. PokeDaisy Linux (`linux/`)

| Pieza | Archivos | Funciones | Uso |
|---|---|---|---|
| Quick Menu | `quick_menu.c/.h` | `quick_draw`, `quick_step`, `quick_hit`, `quick_list_draw`, `quick_list_hit`, `quick_set_grid`, `quick_finish`, `quick_label` | Ya está en el NRO. Base del menú de pausa/acciones. |
| Field HUD | `hud.c/.h`, `hud_style.h` | `hud_draw`, `hud_step`, `hud_first`, `hud_focus_draw`, `hud_key`, `hud_panel`, `hud_tile`, `hud_party_draw` | Ya está en el NRO. Fase 4F. |
| Companion DS adapter | `libretro-ds/companion_ui.cpp/.h` | `DsCompanionUi::draw/control/touch/wheel/companion_id/hud_id` | Mejor patrón para envolver `pd_ui` con un layout propio y touch. Se porta el patrón a C. |
| Layout DS | `libretro-ds/layout.cpp/.h` | `ds_arrange`, `ds_compose` | Solo ideas de ventana flotante; no aplica a GBA/GB. |
| Estilo DS | `dsperate/companion_style.h`, `companion.cpp`, `frontend.cpp`, `touch.h` | Backdrops, colores, pointer | Colores y manejo táctil. |
| Acciones de campo | `field_items.c`, `fly.c`, `flight.c`, `flash.c`, `wild.c`, `gb_field.c`, `polished_field.c` | PC, FLY, FLIGHT, FLASH, REPEL, BIKE, WILD | Ya enlazadas en el core. |
| Portadas PNG | `cover_png.c/.h` | `cover_png_square` | SET COVER; solo PNG. Falta JPG. |
| Guardados/backups | `host_io.c/.h` | estados, backups | Ya usado. |
| Menú macOS | `mac_menu.m` | Cocoa | No portable. |

---

## 3. Windows / `origin/drake-dot-o/windows-support`

| Pieza | Archivos | Funciones | Uso |
|---|---|---|---|
| Overlay de host | `windows/ds-core/pd_ds_overlay.cpp/.h` | `overlay_load/reset/tick/open/menu_open/pointer/wheel/keys/compose`, `overlay_state_save/load`, `overlay_fast_forward` | Blueprint para conectar un overlay nativo al core: abrir/cerrar, pointer, teclas, composición. |
| Status bar | `linux/status_bar.c/.h` (solo en esa rama) | `status_bar_draw` | Barra in-game: título, lugar, dinero, reloj, batería. Reutilizable. |
| DS core / UWP / RA | `windows/ds-core/pd_ds_core.cpp`, `windows/uwp/*`, `windows/ra.c` | — | Específico de Windows; no. |

---

## 4. Fulldex (`fulldex/`)

Fulldex es GPL-3.0. PKSM-Core también. `stb_image` es dominio público/MIT. Todo compatible con PokeDaisy, pero hay que añadir los avisos.

| Función | Archivos | Qué aporta | Portabilidad |
|---|---|---|---|
| CHEATS DS | `frontend/cheats.h`, `builtin_cheats.h` | Loader `.txt`/`.mch`/`usrcheat.dat`, carpetas, búsqueda, 15 populares por release | Motor melonDS; no se copia. Se reutiliza el modelo de lista/loader. |
| CHEATS GBA | `frontend/gba_cheats.h`, `gba/frontend/main.cpp` | 15 cheats GBA integrados (walls, money, candies, master balls, shiny, catch, HP, PP, EXP, no wild, eggs, badges, TMs, dex, fly) | C++ con `Bus`; se puede portar la lógica a C o usar `pk_cheats.c`. |
| TRADE SAVES | `frontend/pokemon_hub.h/.cpp` | `Save::Open`, `CanMove`, `Move`, `CanSwap`, `Swap`, `Pack`, `CanReceive`, `Receive`, `Commit`, Gen 3–7 | C++20 + PKSM-Core. Reutilizable en Switch. |
| Wi-Fi trades | `frontend/hub_link.h/.cpp` | Host/browse/join/online, UDP/TCP, relay, ofertas | POSIX sockets + libcurl; portable a libnx. |
| PAL PARK / POKÉ TRANSFER | `frontend/pokemon_hub.h/.cpp` | `Sav::transfer`, `invalidTransferReason`, reglas y pérdidas | C++20 + PKSM-Core. Es el motor que falta. |
| Save engine Gen 1–9 | `third_party/PKSM-Core/include/sav/Sav.hpp` | `money`, `item`, `pkm`, `partyCount`, `dex`, `boxName`, etc. | C++20; compila en Switch en Fulldex con `SSR_POKEMON_HUB=ON`. |
| SET COVER | `frontend/launcher.h` (`LoadArt`, `LoadSquareArt`, `ImportArt`, `ApplyArt`), `switch_platform.cpp` | PNG/JPG con `stb_image`, guardado por hash en `artwork/`, elección en `fulldex-art.txt`, restaurar original | Directo; adaptar carpeta y UI. |
| ADD TO HOME | `frontend/switch_forwarder.h/.cpp` | `SwitchForwarder::Install`, NCAs, RomFS, iconos, args | Switch; requiere assets y sigpatches. Opcional. |
| Memory Link | `frontend/memory_link.h` | Black/White → B2/W2 | C++ header; portable. |
| Pokédex combinada | `frontend/dex_page.h` | Une dex de todos los saves | C++ header; opcional. |
| Save health/backups | `save_backups.h`, `saves_page.h` | Salud del save, restore, import/export, estados | Modelo; PokeDaisy ya tiene backups. |
| Trade evolutions por ROM | `trade_evolutions.cpp` | Parchea la ROM para evoluciones por trade | Alternativa a `pd_save.c`; no necesaria. |
| GBA Companion | `gba_companion.h`, `gba_dex.h`, `gba_guides.h` | Lectores GBA/hacks, dex, guías | Referencia; PokeDaisy ya tiene `pd_configs_gen.h`. |
| Red Switch | `achievements_http.cpp` | `socketInitializeDefault`, libcurl, cierre | Referencia para Hub/RA. |

**No copiar:** `launcher.h`, `ui_settings.h`, `glass.h` (UI), `main.cpp` (su menú), `gba/frontend/main.cpp` (su player).

Nota: el Hub de Fulldex está detrás de `SSR_POKEMON_HUB` (off por defecto) y compila en Switch con `-DSSR_POKEMON_HUB=ON`. El motor y las pantallas existen; la build oficial no las activa.

---

## 5. Emerald NX (`emerald-3ds/switch_port`)

Es un port de un motor 32-bit con loader propio; no se reutiliza su loader ni su renderer. Sí su capa nativa:

| Pieza | Archivo | Qué aporta |
|---|---|---|
| Lifecycle | `src/switch_lifecycle.c` | `appletHook`, `appletMainLoop`, foco, exit request. |
| Input/touch | `src/switch_input.c` | `padConfigureInput`, `padInitializeDefault`, touch en tabletop, mapeo 1280x720. |
| Salida | `src/switch_main.c` | `__nx_applet_exit_mode = 1`, `__libnx_exit`, `fsdevMountSdmc`, log temprano. |
| Clock | `src/switch_clock.c` | `clkrst` CPU y restauración. |
| Audio | `src/switch_audio.c` | audout feeder; no aplica a SDL2, pero sirve de referencia. |
| FS | `src/switch_fs.c` | `sdmc:`/`romfs:`; útil si hay que depurar. |
| Packaging/logs | `switch_port/README.md`, `FINAL_AUDIT` | Rotación de logs, breadcrumbs, title takeover. |

---

## 6. mkxp-z Switch (`mkxp-zSwitchPort`)

| Pieza | Archivo | Qué aporta |
|---|---|---|
| Teclado | `switch/switch_swkbd.cpp` | `swkbdCreate` + `swkbdConfigMakePresetDefault` + `swkbdShow`; cancelación como 0. |
| Touch/pad picker | `switch/switch_pickerui.cpp` | `hidInitializeTouchScreen`, `padInitializeDefault`, tap/drag, `appletMainLoop`. |
| Lifecycle | `docs/SWITCH.md` | `appletMainLoop` cada frame, foco pausa, clocks al volver. |
| CPU | `switch/switch_main.cpp` | Boost 1785 con `noboost.txt`; `userAppInit`/`userAppExit`. |
| Picker/zip | `switch/switch_gamepicker.cpp` | Lista de juegos, extracción ZIP, perfiles de mando. |
| Logs | `switch/DEBUGGING.md` | Rotación y breadcrumbs. |

No se copia su runtime Ruby ni su UI.

---

## 7. The-Oracles-Project-NX (`launcher`)

Licencia MIT en `ui/ui_anim.c`; el resto del launcher es su propio lenguaje visual.

| Pieza | Archivo | Qué aporta |
|---|---|---|
| Animaciones | `ui/ui_anim.c/.h` | Tween con curvas Bézier, `ease` y `ease_swift`; portable a C. |
| Pausa nativa | `pause.c/.h` | Patrón de menú de pausa sobre el juego, foco, touch, toasts. |
| Texto/fuentes | `ui/ui_font.c/.h` | Métricas CSS-like; referencia, no necesario con SDL_ttf. |
| Picker de archivos | `file_dialog.c/.h` | Confirma que Switch no tiene diálogo del sistema; patrón de carpetas. |
| Cheats UI | `ui/ui_page_cheats.c` | Patrón de lista/toggle; no el motor. |

---

## 8. Matriz de decisión

| Función | Motor | UI | Dependencia | Veredicto |
|---|---|---|---|---|
| SET COVER | Fulldex `ImportArt` + `stb_image` | PokeDaisy | `stb_image` | **Hacer primero** |
| CHEATS | PokeDaisy `pk_cheats.c` + lista Fulldex | PokeDaisy | mGBA | **Hacer pronto** |
| SAVE EDITOR Gen 3 | PokeDaisy `pd_save.c` | PokeDaisy | — | **Hacer** |
| TRADE SAVES Gen 3 | PokeDaisy `pd_trade` | PokeDaisy | — | **Hacer** |
| TRADE SAVES Gen 4/5 | Fulldex `PokemonHub` | PokeDaisy | PKSM-Core C++20 | **Fase grande** |
| PAL PARK / POKÉ TRANSFER | Fulldex `PokemonHub` | PokeDaisy | PKSM-Core | **Fase grande** |
| LINK PLAY | PokeDaisy `pk_link.c` | PokeDaisy | mGBA lockstep | **Fase grande** |
| CO-OP online | PokeDaisy `pk_coop*.c` + transporte | PokeDaisy | red | **Fuera por ahora** |
| ADD TO HOME | Fulldex `SwitchForwarder` | PokeDaisy | assets/sigpatches | **Opcional** |
| melonDS | core DS | PokeDaisy | deko3D/JIT | **Fase grande** |

---

## 9. Licencias y avisos

- PokeDaisy: GPL-3.0 con la línea “Based on PokeDaisy by Lidor Itzhari”.
- Fulldex: GPL-3.0.
- PKSM-Core: GPL-3.0 (FlagBrew; partes de PKHeX).
- `stb_image`: dominio público / MIT.
- `ui_anim.c` de Oracles: MIT.
- `switch_forwarder.cpp` de Fulldex: adaptado de sphaira; conservar su aviso.

Si se copia código, añadir el archivo a `NOTICE`/`LICENSES` y mantener la cabecera original.
