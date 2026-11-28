# Schedule de trabajo

Sin fechas: la disponibilidad y la prueba en hardware mandan. El orden sí es importante: cada bloque asume lo anterior.

Tamaños: **S** (una sesión), **M** (2–4 sesiones), **L** (1–2 semanas), **XL** (varias semanas / dependencia externa).

## Orden recomendado

| # | Bloque | Tamaño | Depende de | Resultado |
|---|---|---|---|---|
| 0 | Probar el NRO actual en hardware | S | — | Lista de fallos reales, no supuestos |
| 1 | Endurecer lo nativo de Switch | M | 0 | `Swkbd` correcto, touch tabletop, salida/foco |
| 2 | SET COVER + RESET COVER | M | 1 | Portadas propias PNG/JPG en `covers/` |
| 2b | Launcher 1B: paridad visual + página de medios | L | 0, 1 | PixelSmall, marcos, backdrop animado, badges, media page |
| 3 | Companion 4A: `ui_kit` + puente `pd_core_ui` | M | 0 | Base compartida, sin cambio visual |
| 4 | Companion 4B: menú de pausa nativo | M | 3 | `L3` abre un menú TTF/Glass real |
| 5 | Companion 4C: shell + PARTY + SETTINGS | L | 4 | Ventana flotante operativa |
| 6 | Companion 4D: BAG, DEX, MAP, GUIDE | L | 5 | Tabs principales completos |
| 7 | Companion 4E: BATTLE, STATES, BOXES, CARD, NUZLOCKE | L | 6 | Paridad con `pd_ui` |
| 8 | Companion 4F: HUD nativo y pulido | M | 7 | No queda UI pixelada in-game |
| 9 | CHEATS | M | 3 | `pk_cheats` + lista + UI nativa |
| 10 | SAVE EDITOR Gen 3 nativo | L | 3 | `pd_save.c` con UI PokeDaisy |
| 11 | TRADE SAVES Gen 3 | M | 10 | `pd_trade` con UI nativa |
| 12 | Hub PKSM-Core: TRADE SAVES, PAL PARK, POKÉ TRANSFER | XL | 9, 11 | Gen 3–7 con reglas reales |
| 13 | SAVE EDITOR Gen 4/5 con PKSM-Core | XL | 12 | Editor DS opcional |
| 14 | LINK PLAY local | XL | 3 | `pk_link.c`, 2–4 juegos |
| 15 | melonDS DS | XL | 0 | `.nds` en el NRO |
| 16 | ADD TO HOME (forwarders) | L | 0 | Iconos en el HOME Menu |
| 17 | Opcionales: RA, cloud, media, temas | XL | — | Backlog |

## Hitos

### Hito A - "Launcher fiable"
- 0, 1, 2 y 2b.
- El launcher actual se prueba, el teclado se ve bien, tabletop funciona, las portadas se pueden cambiar sin PC y la shell nativa alcanza la paridad visual clásica + página de medios.
- No toca el Companion.

### Hito B — “Companion nativo”
- 3, 4, 5, 6, 7 y 8.
- La experiencia in-game deja de ser 320x240 escalado y pasa a TTF/Glass a resolución real.
- Reutiliza `pd_ui` como máquina de estados.

### Hito C — “Herramientas”
- 9, 10, 11 y 12.
- Cheats, editor Gen 3, trade Gen 3 y el Hub Gen 3–7.
- Aquí entra PKSM-Core (C++20, GPL-3.0).

### Hito D — “Multijugador y DS”
- 14 y 15.
- Link local y melonDS.
- Co-op online sigue fuera hasta que exista transporte en Switch.

### Hito E — “Extras”
- 13, 16, 17.
- Editor DS completo, forwarders, RA/cloud/media.

## Qué se puede paralelizar

- SET COVER (2) puede ir antes o después de 3–4; no depende del Companion.
- CHEATS (9) puede ir en paralelo con 5–7 si se trabaja en archivos distintos.
- La documentación y los tests de hardware no bloquean código.

## Qué no empezar todavía

- **CO-OP online**: el transporte Kotlin no está en Switch. `hub_link.cpp` de Fulldex sirve de referencia, no es co-op jugable.
- **ADD TO HOME**: requiere forwarders NCA, assets y sigpatches; no bloquea nada.
- **Pantallas de ACHIEVEMENTS**: no hay backend rcheevos en el NRO actual.
- **Pantallas de LOAD SAVE / SAVE FOLDER**: no hay file picker del sistema; necesitan carpeta dedicada y selector propio.
- **PAL PARK / POKÉ TRANSFER**: mejor sobre PKSM-Core que reescribir la lógica Kotlin.

## Definición de “terminado”

Un bloque se considera terminado cuando:

1. compila sin símbolos indefinidos;
2. no rompe GB/GBC/GBA;
3. tiene navegación con mando y touch;
4. no muestra acciones sin backend;
5. está probado en hardware o marcado explícitamente como “pendiente de hardware”;
6. el NRO resultante y su hash quedan anotados en `HARDWARE_TEST.md` o `DONE.md`.
