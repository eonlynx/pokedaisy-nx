# Pendiente

Todo lo que falta, por prioridad. Cada entrada dice qué se reutiliza, de qué depende y dónde vive.

Prioridades:

- **P0**: bloquea la prueba o puede romper la experiencia.
- **P1**: siguiente entrega visible.
- **P2**: función grande de roadmap.
- **P3**: extra o deuda técnica.

Tamaños: **S** / **M** / **L** / **XL**.

---

## P0 — Estabilización y nativo de Switch

- [ ] **Probar el NRO actual en hardware** · S · sin dependencias
  - Seguir [`HARDWARE_TEST.md`](HARDWARE_TEST.md).
  - Registrar: arranque, salida, `clkrst`, touch, audio, saves, Companion, Quick Menu, HUD.
  - No cambiar código hasta tener los fallos reales.

- [ ] **Arreglar el prompt de `Swkbd`** · S · detalle en [`NATIVE_SWITCH.md`](NATIVE_SWITCH.md)
  - `swkbdConfigMakePresetDefault()` después de `swkbdCreate()`.
  - `swkbdConfigSetGuideText()` para que “SEARCH GAMES” / “RENAME GAME” se vea; `HeaderText` no aparece con `stringLenMax > 32`.
  - `swkbdConfigSetInitialCursorPos(1)`, `swkbdConfigSetBlurBackground(1)`.
  - Limpiar `out[0]`, registrar `Result`, tratar cancelación como “no cambiar”.
  - Para rename: limitar a un nombre de archivo seguro (no 199 bytes).
  - Referencias: `fulldex/frontend/switch_platform.cpp` (`Keyboard`), `mkxp-zSwitchPort/switch/switch_swkbd.cpp`.

- [ ] **Touch en tabletop** · S
  - `linux/main.c` desactiva touch con `appletGetOperationMode() != AppletOperationMode_Handheld`.
  - Debe permitir `Handheld` y `Tabletop`, y desactivar solo `Console` (dock).
  - Referencia: `emerald-3ds/switch_port/src/switch_input.c`.

- [ ] **Verificar cierre y ciclo de vida** · S
  - `__nx_applet_exit_mode = 1` no está definido; el port Emerald lo usa para que un NRO en title takeover salga sin el error de Horizon. Verificar y añadir si procede.
  - Llamada explícita a `appletMainLoop()` en `events()` (aunque SDL ya llame a alguna); si devuelve false, `running = 0`.
  - Enfoque: `windowAway`/`pauseAway` o un flag de `appletGetFocusState()` para pausar emulación/audio al ir a HOME.
  - Referencias: `emerald-3ds/switch_port/src/switch_lifecycle.c`, `mkxp-zSwitchPort/docs/SWITCH.md`.

- [ ] **Decidir boost de memoria EMC** · S
  - Hoy solo CPU 1785 MHz. Fulldex sube EMC a 1600 MHz durante fast-forward; Emerald NX solo CPU.
  - Medir antes de dejarlo fijo: calor, batería y mejora real en mGBA.

- [ ] **Limpiar checklist y comentarios obsoletos** · S
  - `switch/ANDROID_LAUNCHER_CHECKLIST.md` tiene entradas duplicadas y texto viejo (“six line-icon buttons” en `launcher_ui.c`).
  - Dejar una sola lista y enlazar a este directorio.

---

## P1 — Launcher: funciones que faltan

### Launcher 1B — paridad visual + página de medios

Detalle completo y referencias: [`LAUNCHER_UI.md`](LAUNCHER_UI.md). El launcher actual es un subconjunto funcional del clásico; no es la paridad final ni tiene la página de medios.

- [ ] `DaisyBackdrop` animado (blobs, puntos, petals/logo) · M
- [ ] PixelSmall por defecto; PixelOperator opcional; Atkinson solo lectura · S
- [ ] Sombra de texto de tres copias y métricas 1.25/1.0 · S
- [ ] Marcos pixelados exactos: `LibraryCard`, `OptionTitleWindow`, `OptionListWindow`, pills · M
- [ ] Badges NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED · M
- [ ] ToolsPage con las herramientas que tengan backend Switch · M
- [ ] Página de medios con `X`: fanart/screenshot, logo, box art, captura/vídeo, ficha, sinopsis con auto-scroll · L
- [ ] Crossfade, swap lista ↔ medios, carga de medios · M
- [ ] Medios locales primero; ScreenScraper después, opcional · L

### SET COVER y resto del launcher

- [ ] **SET COVER** · M · depende de P0
  - Carpeta dedicada: `sdmc:/switch/pokedaisy/covers/`.
  - Selector visual propio; no hay diálogo de archivos del sistema en Horizon.
  - Leer PNG y JPG. Hoy `linux/cover_png.c` solo hace PNG; añadir `stb_image` o un decoder JPEG.
  - Backend nuevo en `linux/library.c/.h`: `library_native_cover_count`, `library_native_cover_name`, `library_native_set_cover`, `library_native_reset_cover`.
  - Persistir la elección por ROM (archivo de pares, como `fulldex-art.txt`).
  - Referencia de lógica: `fulldex/frontend/launcher.h` (`LoadArt`, `LoadSquareArt`, `ImportArt`, `ApplyArt`) y `switch_platform.cpp` (lista de `artwork/`).
  - UI: `switch/ui/` con TTF/Glass; no copiar la UI de Fulldex.

- [ ] **RESET COVER** · S · depende de SET COVER
  - Volver a la portada automática o a la tarjeta de categoría.
  - Confirmación y refresco de la lista.

- [ ] **CHEATS en el launcher** · M
  - El motor ya existe: `app/src/main/cpp/pk_cheats.c`.
  - Falta cargar el `.cheats` del juego (por CRC), master switch, lista, toggle y persistencia.
  - Reutilizar de Fulldex: `frontend/cheats.h` (loader, carpetas, búsqueda, `OnFile`) y `frontend/gba_cheats.h` (15 cheats GBA integrados y sus notas).
  - UI propia en `switch/ui/`; no mostrar CHEATS hasta que el backend esté conectado.

- [ ] **SAVE EDITOR Gen 3 en el launcher** · L
  - Motor: `3ds/core/pd_save.c` y `pd_save.h`.
  - Flujo: `3ds/core/pd_library_saves.c` (páginas, pickers, confirmaciones, trade).
  - UI nativa: POKéMON / BAG / TRAINER, cajas, resumen, stats, moves.
  - Backend de archivos en `linux/library.c`; backups antes de escribir.

- [ ] **TRADE SAVES Gen 3** · M · depende de SAVE EDITOR
  - Motor: `pd_trade`, `pd_trade_back`, `pd_trade_blocker`, `pd_trade_evolution`.
  - Dos saves, reglas del juego, evolución al llegar, backup y rollback.
  - UI propia; reutilizar mensajes/reglas de `pd_library_saves.c`.

- [ ] **TRADE SAVES Gen 4/5 y Hub** · XL · depende de PKSM-Core
  - Ver [`REUSE.md`](REUSE.md).
  - `PokemonHub` + `HubLink` de Fulldex; UI PokeDaisy.
  - Incluye intercambio entre dos saves, oferta/regalo y Wi-Fi local/relay.

- [ ] **PAL PARK / POKÉ TRANSFER** · XL · depende de PKSM-Core
  - Motor: `PokemonHub::CanMove` / `Move` / `transfer` de Fulldex.
  - Reglas: solo hacia delante, especie/forma/movimiento/habilidad/objeto/ball válidos, pérdidas (“FORGETS SURF (HM)”).
  - UI de “mover entre juegos”, no una pantalla separada por generación.

- [ ] **LINK PLAY local** · XL
  - Motor: `app/src/main/cpp/pk_link.c` (mGBA lockstep, 2–4 GBA).
  - Requiere varios cores, selección de juegos, saves separados y UI de cambio de juego.
  - Sin Companion/EXPAND/HUD/save states mientras corre, como en Android.
  - No confundir con `hub_link` de Fulldex: aquello son trades de saves, no link cable.

- [ ] **LOAD SAVE / SAVE FOLDER** · M
  - No hay file picker del sistema; usar carpetas dedicadas (`load/`, `saves/`) y selector visual.
  - Solo mostrar si el selector existe.

- [ ] **ADD TO HOME** · L · opcional
  - En Switch son forwarders NCA, no atajos Android.
  - Referencia completa: `fulldex/frontend/switch_forwarder.h/.cpp` (`SwitchForwarder::Install`).
  - Requiere assets `romfs:/forwarder/main` y `.npdm`, iconos 256x256 y sigpatches.
  - No bloquea nada; dejar para el final.

- [ ] **Badges NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED** · M
  - El backend C aún no expone esos estados; no inventarlos.

- [ ] **Drag scrolling con inercia** · M
  - Hoy: tap + rueda/botones. Añadir arrastre y momentum en lista/grid y menús.

- [ ] **Fondo animado DaisyBackdrop** · M
  - Hoy: arte estático cacheado. Añadir pétalos/blobs con `ui_anim` o un tween propio.

- [ ] **Página de medios del launcher** · L · opcional
  - Fanart/screenshot, logo, caja, captura/vídeo, datos, historia con auto-scroll.
  - Depende de datos locales; ScreenScraper es opcional y necesita red.

- [ ] **Haptics / click sounds** · S · opcional
- [ ] **Start/Menu para salir y recorrido de foco completo** · S
- [ ] **Añadir juegos con selector propio** · M
  - Equivalente al document picker de Android; carpeta `roms/` + selector visual.
- [ ] **Portadas online / ScreenScraper** · L · opcional
  - Hoy el build Switch no tiene `curl`/`posix_spawn`; solo portadas locales.

---

## P1 — Companion nativo (Fase 4)

Objetivo: mantener `pd_ui` como máquina de estados y sustituir solo la presentación 320x240 por TTF/Glass a 1280x720 / 1920x1080.

### 4A — `ui_kit` + puente

- [ ] Extraer de `switch/ui/launcher_ui.c` a `switch/ui/ui_kit.c/.h`:
  `mix`, `blend`, `round_fill`, `round_stroke`, `glass_panel`, caché TTF, `text_draw/text_fit`, paletas, flor, iconos.
- [ ] Refactorizar el launcher para usarlo sin cambiar un píxel.
- [ ] Crear `libretro/pd_core_ui.h`:
  - `pd_core_ui()`, `pd_core_snapshot()`, `pd_core_game()`, `pd_core_settings()`, `pd_core_host_info()`.
  - `pd_core_native_overlay(bool)`.
  - `pd_core_quick_items()` / `pd_core_quick_activate()`.
  - `pd_core_state_save/load/exists`, `pd_core_toggle_ff`, `pd_core_leave_game`, `pd_core_restart_game`.
- [ ] Añadir en `3ds/core/pd_ui.c/.h`:
  - `pd_ui_activate(ui, id)` (envuelve `act`).
  - `pd_ui_set_tab(ui, tab)` (mismo reset que `pd_ui_next_tab`).
  - `pd_ui_settings_changed(ui)`.
- [ ] En `libretro/pd_libretro.c`:
  - `nativeOverlay`; `want_canvas()` lo ignora.
  - No dibujar `pd_ui` si el host tiene el overlay.
  - Saltar el input del Companion.
  - Forzar refresco de snapshot.
  - Extraer `build_quick_items()` y `quick_activate()`.
- [ ] Criterio: launcher idéntico; 0 símbolos indefinidos; el core se comporta igual.

### 4B — Menú de pausa nativo (`L3`)

- [ ] `switch/ui/pause_ui.c/.h`.
- [ ] Ventana Glass centrada: 560x480 en 720p; 840x720 en 1080p.
- [ ] `RESUME`, acciones de `pd_core_quick_items` (PC, HEAL, FLY, TAKE OFF, FLASH, REPEL, BIKE, WILD), `SAVE STATE`, `LOAD STATE`, `FAST-FORWARD`, `COMPANION`, `SETTINGS`, `LEAVE GAME`.
- [ ] Filas bloqueadas con su `why` y atenuadas.
- [ ] Confirmaciones nativas para LOAD/LEAVE.
- [ ] Input del juego a cero; el core sigue corriendo.
- [ ] Criterio: desaparece el Quick Menu pixelado; mismas acciones; sin filas muertas.

### 4C — Ventana + PARTY + SETTINGS

- [ ] `switch/ui/companion_ui.c/.h`: ventana 879x634 / 1317x950, dim 0x8C, marco, X, tabs (máx. 5 + gear), MORE, L/R, transiciones.
- [ ] `switch/ui/companion_party.c`: 2x3 slots, icono, mote, nivel, HP, estado, objeto; resumen MOVES/STATS/LEARN, SWITCH/EVOLVE/TAKE.
- [ ] `switch/ui/companion_settings.c`: grupos/filas de `pd_ui_settings.c`; pick-lists nativas; `pd_settings` + `PD_ACTION_SETTINGS_CHANGED`.
- [ ] Navegación D-pad/stick + A/B, touch, L/R.
- [ ] Criterio: PARTY y SETTINGS 100% operativos; ajustes persisten; sin tabs vacíos.

### 4D — BAG, DEX, MAP, GUIDE

- [ ] `companion_bag.c`: pockets, filas, descripción, USE/GIVE; `pd_snapshot` + `field_items.c`.
- [ ] `companion_dex.c`: filtros, lista, ficha, tipos, evoluciones, zonas, movimientos; `pd_dex.c` / `pd_gb_dex.c`.
- [ ] `companion_map.c`: mapa, cursor, PLACES, FLY/TAKE OFF; `pd_map.c` / `pd_gb_map.c`, `fly.c`, `flight.c`.
- [ ] `companion_guide.c`: páginas, filas, texto largo con Atkinson; `pd_guide.c`.
- [ ] Criterio: cada tab solo si hay datos; paridad con `pd_ui`.

### 4E — BATTLE, STATES, BOXES, CARD, NUZLOCKE

- [ ] `companion_battle.c`: tarjetas, movimientos, efectividad, INFO/SUGGESTIONS, controles; `pd_ui_battle*` + `pd_binput`.
- [ ] `companion_states.c`: 10 slots + miniaturas; host states.
- [ ] `companion_boxes.c`: cajas + party, withdraw/deposit/swap; `pd_boxes.c`.
- [ ] `companion_card.c`, `companion_nuzlocke.c`.
- [ ] ACHIEVEMENTS oculto hasta backend rcheevos.
- [ ] Criterio: solo tabs con backend real.

### 4F — HUD nativo y pulido

- [ ] `switch/ui/hud_ui.c`: CORNERS/CORNERS 2/RAILS/DOCK, GLASS/WHITE GLASS/WINDOW, party/minimapa/balls/repel/botones; `hud.c` para datos/hits.
- [ ] `switch/ui/ui_anim.c`: transiciones, shoulder hints, toasts. Referencia MIT: `The-Oracles-Project-NX/launcher/ui/ui_anim.c`.
- [ ] `HEAL` en pausa si se valida `PD_FIELD_HEAL`; `ROD` no tiene C portable todavía.
- [ ] Criterio: no queda UI pixelada in-game.

---

## P2 — Motores grandes

- [ ] **melonDS para `.nds`** · XL
  - Core separado, JIT/fastmem, deko3D/GPU, audio, touch DS.
  - Hoy `switch/PORT.md` dice que DSperate no está enlazado y el README no anuncia DS.
  - No empezar CHEATS DS hasta que el core DS exista.

- [ ] **PKSM-Core en el build Switch** · XL
  - C++20, GPL-3.0, `std::filesystem`, datos embebidos.
  - Fulldex lo compila con `SSR_POKEMON_HUB=ON`; usar su CMake como referencia.
  - Habilita TRADE SAVES, PAL PARK, POKÉ TRANSFER y SAVE EDITOR Gen 4/5.

- [ ] **CO-OP LINK online** · XL · fuera por ahora
  - El gameplay C ya existe (`pk_coop*.c`), el transporte Kotlin no.
  - `hub_link.cpp` sirve de referencia de sockets/relay, pero no es co-op.

- [ ] **SAVE EDITOR Gen 4/5** · XL · depende de PKSM-Core
  - `pksm::Sav` tiene dinero, bolsa, cajas, party, dex, trainer.
  - UI PokeDaisy; no reutilizar la UI de Fulldex.

- [ ] **Memory Link / Pokédex combinada** · M/L · opcional
  - `fulldex/frontend/memory_link.h`, `dex_page.h`.
  - Útil si se quiere paridad con Fulldex, no bloquea PokeDaisy.

---

## P3 — Deuda técnica y documentación

- [ ] Unificar `switch/ANDROID_LAUNCHER_CHECKLIST.md` con este directorio (evitar duplicados).
- [ ] Actualizar `switch/PORT.md` cuando el Companion nativo y SET COVER estén dentro.
- [ ] Añadir `NOTICE` de Fulldex/PKSM-Core/stb_image/Oracles si se reutiliza código.
- [ ] Tests de host para el puente `pd_core_ui` y para el selector de portadas.
- [ ] Capturas de 720p/1080p para la documentación.
- [ ] Medir tamaño del NRO antes/después de PKSM-Core.
- [ ] Revisar `switch/package.py` para incluir `covers/` vacío y README de carpetas.

---

## Decisiones pendientes

1. **¿Companion antes o SET COVER/CHEATS antes?**
   - Recomendado: P0 → SET COVER → Companion 4A–4C → CHEATS → resto.
2. **¿PKSM-Core para Gen 4/5 o portar la lógica Kotlin?**
   - Recomendado: PKSM-Core; ya compila en Switch en Fulldex y evita duplicar reglas.
3. **¿ADD TO HOME entra?**
   - Es posible en Switch, pero requiere forwarders/sigpatches. Dejarlo opcional.
4. **¿EMC 1600 fijo o solo en FF?**
   - Medir; Fulldex lo usa solo en fast-forward.
5. **¿Pantalla completa o ventana flotante para el Companion?**
   - Aprobado: ventana flotante con la geometría de `SidePanel.kt`.
