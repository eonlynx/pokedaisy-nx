# PokeDaisy NX — planificación viva

Este directorio es el punto de entrada para saber **qué está hecho, qué falta y en qué orden**. No sustituye al código ni a los documentos de cada área; los enlaza.

Documentos revisados para construirlo:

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

## Estado actual

| Dato | Valor |
|---|---|
| Rama | `switch/daisy-launcher` |
| Último commit | `86295199` — *Switch: strict launcher audit, real menu actions and Swkbd* |
| NRO de referencia | `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` |
| Tamaño | 15.109.504 bytes |
| SHA-256 | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` |
| Símbolos indefinidos | 0 |
| Hardware | **Prueba final pendiente** |

El launcher TTF está compilado y auditado, pero **no se ha probado todavía en una Switch física**. El Companion nativo 720p/1080p tampoco ha empezado: lo que existe hoy es el Companion del core a 320x240 escalado.

Esta planificación no ha tocado el NRO: solo añade documentos en `switch/planning/`.

## Nomenclatura

- **Fase 4 / Hito B**: Companion flotante nativo y menús de pausa/ajustes.
- **Fase 3**: melonDS y `.nds`; sigue pendiente y no se adelanta por la Fase 4.
- **Hito A**: launcher fiable (hardware + nativo + SET COVER) y **Launcher 1B** (paridad visual + página de medios).
- **Hito C**: herramientas (CHEATS, SAVE EDITOR, TRADE, PAL PARK/POKÉ TRANSFER).
- **Hito D**: LINK PLAY y melonDS.
- **Hito E**: extras (PKSM-Core Gen 4/5, ADD TO HOME, RA/cloud/media).

## Qué hay ahora mismo

- Launcher nativo TTF/Glass a 1280x720 y 1920x1080, **subconjunto funcional del launcher clásico**: cabecera de 5 acciones, pills, lista/grid, temas, búsqueda/rename con `Swkbd`, borrar, backups, ocultar y ajustes.
- Pendiente de paridad visual: PixelSmall por defecto, sombra de tres copias, marcos pixelados exactos, backdrop animado, badges, ToolsPage completa y **página de medios** (`X`). Ver [`LAUNCHER_UI.md`](LAUNCHER_UI.md).
- GB/GBC/GBA con mGBA, EXPAND/ZOOM, HUD, Quick Menu, Companion del core, saves, estados, FF y rewind.
- Base de rendimiento mGBA, `clkrst` a 1785 MHz y touch HID.

> **El Companion ya existe dentro del core.** `libretro/CMakeLists.txt` compila `3ds/core/*.c`, `hud.c` y `quick_menu.c`; `pd_libretro.c` ya dibuja el Companion, el Quick Menu y el HUD. La Fase 4 no reescribe la lógica: sustituye la capa de presentación 320x240 por una nativa 720p/1080p con TTF y Glass. Lo mismo aplica a CHEATS, saves y demás: el motor suele estar; falta la pantalla de Switch.

## Ahora: los siguientes pasos

1. **Probar el NRO actual en hardware** y registrar fallos en `HARDWARE_TEST.md`.
2. **Endurecer lo nativo de Switch**: teclado `Swkbd`, touch en tabletop, ciclo de vida/exit y foco.
3. **Launcher 1B**: prototipo aislado de la shell nativa con PixelSmall, marcos pixelados, backdrop animado y página de medios. Ver [`LAUNCHER_UI.md`](LAUNCHER_UI.md).
4. **SET COVER**: función grande pequeña y con loader PNG/JPG ya probado en Fulldex.
5. **Companion nativo 4A-4C**: kit compartido, puente con el core, ventana + PARTY + SETTINGS.
6. **CHEATS**: motor ya existente (`pk_cheats.c`) + lista/loader y UI nativa.

## Índice

| Documento | Qué contiene |
|---|---|
| [`SCHEDULE.md`](SCHEDULE.md) | Orden de trabajo, dependencias y tamaño de cada bloque. |
| [`DONE.md`](DONE.md) | Lo ya hecho, commits y artefactos. |
| [`PENDING.md`](PENDING.md) | Todo lo pendiente, con prioridad, tamaño y dependencias. |
| [`LAUNCHER_UI.md`](LAUNCHER_UI.md) | Qué es el launcher Android (clásico + medios), tipografías reales y plan 1B corregido. |
| [`NATIVE_SWITCH.md`](NATIVE_SWITCH.md) | Auditoría de llamadas nativas de Switch: `Swkbd`, touch, lifecycle, clocks, salida, ficheros. |
| [`REUSE.md`](REUSE.md) | Qué piezas de Fulldex, Emerald NX, mkxp-z y Oracles se pueden reutilizar y cuáles no. |
| [`HARDWARE_TEST.md`](HARDWARE_TEST.md) | Checklist de prueba en consola, NROs y logs. |

## Reglas del proyecto

- `app/src/main/kotlin/` es la especificación visual y de comportamiento.
- `linux/library.c` es el backend de datos/acciones (`library_native_*`); su dibujo antiguo no es la UI de Switch.
- La UI de Switch se escribe en `switch/ui/` con el lenguaje de PokeDaisy: TTF, Glass, temas claro/oscuro, barra superior y tabs.
- No se copia la UI de Fulldex, Emerald NX, mkxp-z ni Oracles. Solo lógica, loaders, estructuras y patrones.
- Nada de botones muertos ni “Not available on Switch yet”: una acción se muestra solo si tiene backend real.
- No se incluyen ROMs, saves ni datos con copyright.
- `M_CORE_GB` y `M_CORE_GBA` no se desactivan.
- El NRO de `dist/` no se sobrescribe hasta que el cambio esté compilado y verificado.
