# Prueba en hardware

Checklist para la Switch física. El objetivo es convertir “compila” en “funciona” y dejar registro de cada fallo.

## NROs

| NRO | Uso | SHA-256 |
|---|---|---|
| `dist/PokeDaisy-NX-daisy-launcher-ttf.nro` | Launcher TTF actual + core | `F41423446022942638EB22E4FC91C9EAED58A407F872CF27E3D49269B962145A` |
| `dist/PokeDaisy-NX-daisy-launcher.nro` | Launcher pixel anterior | `3377B350503111E79C2D9121BB05DEC8244A6C114D8D1AFD9EDF54B3520B361A` |
| `dist/PokeDaisy-NX-mGBA-base.nro` | mGBA base sin launcher/clock | `BB64E04F57CA95304D0321A6C128633A88D4DCBBD6FFF6127F59ABBCCE9B16BE` |
| `dist/PokeDaisy-NX-mGBA-lto.nro` | mGBA + LTO | `907DF694B1663BA8CBBF0018CE6127059914736161DAF0A404BC293395344865` |

Copiar el NRO a probar como:

```text
sdmc:/switch/pokedaisy/pokedaisy.nro
```

## Antes de empezar

- [ ] Copia de seguridad de `sdmc:/switch/pokedaisy/saves/` y `states/`.
- [ ] ROMs de prueba: una `.gba`, una `.gb` y una `.gbc`. No commitear.
- [ ] Covers locales en `sdmc:/switch/pokedaisy/covers/` (cuando exista SET COVER).
- [ ] Lanzar con **title takeover** (mantener R sobre un juego instalado y elegir el NRO) para memoria y `clkrst`.
- [ ] Tener `nxlink -s` o acceso a stderr para ver logs.
- [ ] Anotar modelo de Switch, firmware, modo (handheld/tabletop/dock) y NRO.

## 1. Arranque y launcher

- [ ] Arranca sin pantalla negra.
- [ ] `[clock] CPU ... -> 1785 MHz (boost)` en stderr.
- [ ] El launcher detecta la resolución: 1280x720 handheld, 1920x1080 dock.
- [ ] La barra superior muestra flor, `POKéDAISY` y 5 botones.
- [ ] Sort, search, lista/grid, refresh y ayuda responden.
- [ ] Pills ALL/FAV/RECENT/GB/GBC/GBA/DS/HACKS con contadores correctos.
- [ ] Lista y grid muestran portada/título/ruta/save.
- [ ] Tema claro/oscuro y HIDDEN GAMES.
- [ ] `A` abre juego; `B` abre menú; `Y` abre ajustes.
- [ ] D-pad/stick y touch navegan; no hay doble toque.
- [ ] Menú de juego: FAVORITE, INFO, RENAME, RESTORE BACKUP, HIDE, DELETE.
- [ ] DELETE pide confirmación y borra.
- [ ] RESTORE BACKUP lista backups reales y restaura con confirmación.
- [ ] HIDE quita el juego; SHOW ALL lo devuelve.

## 2. Teclado `Swkbd`

- [ ] Search abre el teclado.
- [ ] Se ve el texto de ayuda “SEARCH GAMES” (si no, aplicar el cambio de `NATIVE_SWITCH.md`).
- [ ] Escribir con acentos (`Pokémon`) y confirmar.
- [ ] Cancelar no cambia la búsqueda.
- [ ] Enviar vacío limpia el filtro.
- [ ] Rename abre con el nombre actual y el cursor al final.
- [ ] Rename con acentos y cancelar.
- [ ] Rename a un nombre largo no rompe el archivo.
- [ ] Tras cerrar el teclado, el launcher se redibuja y no queda input atascado.

## 3. Touch

- [ ] Handheld: tap selecciona, tap de nuevo abre; long-press abre menú.
- [ ] Tabletop: **debe** funcionar; si no, aplicar el fix `!= Console`.
- [ ] Dock: touch desactivado (no hay pantalla táctil).
- [ ] Drag/scroll si está implementado.
- [ ] No hay taps fantasma ni doble activación.

## 4. GB / GBC / GBA

Para cada juego:

- [ ] Carga y se ve correctamente.
- [ ] Audio sin crackle ni pitch raro.
- [ ] Movimiento a 60 Hz, sin hitch periódico.
- [ ] `POCKET_PERF=1`: ~60 fps, `late` bajo, audio queue estable.
- [ ] Companion abre con party/bag/dex/map.
- [ ] Quick Menu abre y sus acciones funcionan.
- [ ] HUD se dibuja a la escala correcta.
- [ ] Guardar partida y reiniciar: el save persiste.
- [ ] Save state y load state.
- [ ] Fast-forward y rewind.
- [ ] Dock/undock en caliente: la imagen se reajusta sin reiniciar.
- [ ] HOME y volver: no se corrompe el save ni el audio.

## 5. Ciclo de vida

- [ ] HOME pausa o silencia (según `pauseAway`).
- [ ] Volver de HOME reanuda sin teclas atascadas.
- [ ] Sleep de la consola y despertar.
- [ ] Cerrar desde HOME con el juego abierto.
- [ ] Salir desde el menú del launcher.
- [ ] **No** aparece “The software was closed because an error occurred”.
- [ ] El clock vuelve al valor original al salir.

Si falla el cierre, probar `__nx_applet_exit_mode = 1` y `appletMainLoop` explícito.

## 6. Companion nativo (cuando exista)

- [ ] Ventana 879x634 en handheld y 1317x950 en dock.
- [ ] Fondo dim 0x8C; el juego sigue visible.
- [ ] Tabs máx. 5 + gear; MORE; L/R.
- [ ] X cierra; tocar fuera cierra.
- [ ] PARTY: slots, resumen, MOVES/STATS/LEARN.
- [ ] SETTINGS: grupos y filas; cambios persisten.
- [ ] BAG/DEX/MAP/GUIDE.
- [ ] BATTLE/STATES/BOXES/CARD/NUZLOCKE.
- [ ] Touch y mando; sin tabs vacíos.
- [ ] El juego no recibe input mientras el overlay está abierto.

## 7. SET COVER (cuando exista)

- [ ] `covers/` se crea sola.
- [ ] Se listan PNG y JPG.
- [ ] Miniatura y nombre.
- [ ] Elegir una portada actualiza la lista.
- [ ] RESET vuelve a la original.
- [ ] Reiniciar mantiene la elección.
- [ ] Un archivo corrupto no rompe el launcher.

## 8. CHEATS (cuando exista)

- [ ] Master switch OFF no aplica nada.
- [ ] Cargar `.cheats` del juego.
- [ ] Toggle ON/OFF en caliente.
- [ ] El save se respalda antes.
- [ ] Los 15 cheats GBA integrados aparecen solo en juegos compatibles.
- [ ] Un cheat desconocido no rompe el core.

## 9. Save editor / trade / Pal Park / Poké Transfer (cuando exista)

- [ ] Detectar save Gen 3/4/5.
- [ ] Backup antes de escribir.
- [ ] Editar y guardar; el juego carga el save.
- [ ] Trade entre dos saves.
- [ ] Pal Park GBA → DS.
- [ ] Poké Transfer DS → DS.
- [ ] Reglas y mensajes de pérdida.
- [ ] Rollback si el segundo save falla.

## 10. Link play / melonDS (cuando exista)

- [ ] LINK PLAY 2 juegos.
- [ ] LINK PLAY 4 juegos.
- [ ] Trade en el Cable Club.
- [ ] Batalla.
- [ ] Record mixing.
- [ ] melonDS: `.nds` carga, pantalla táctil, audio, save, estados.

## 11. Variables y logs

| Variable | Uso |
|---|---|
| `POCKET_PERF=1` | Cada 5 s: frames, core ms, work ms, late, Hz, pacing, audio |
| `POCKET_AUDIO_SAMPLES=512/1024/2048` | A/B del buffer |
| `POCKET_PACE_HZ=59.7275/60` | A/B de pacing |
| `POCKET_RENDERER=software/accelerated` | A/B de renderer |
| `POCKET_NO_VSYNC=1` | Sin vsync |
| `POCKET_CORE_LOG=1` | Warnings de mGBA |

En hardware, lanzar con `nxlink -s` para ver stderr.

## 12. Registro de resultados

Plantilla:

```text
Fecha:
Switch / firmware:
Modo: handheld / tabletop / dock
NRO / SHA-256:
Juego:
Resultado: OK / FALLO
Qué falló:
Log:
```

Guardar los fallos en `switch/planning/PENDING.md` o en un issue, no solo en el chat.
