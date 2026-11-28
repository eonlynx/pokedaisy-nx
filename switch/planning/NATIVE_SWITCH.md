# Auditoría nativa de Switch

Comparación de las llamadas nativas de PokeDaisy con los ports vecinos que ya las usan:

- Fulldex: `frontend/switch_platform.cpp`.
- Emerald NX: `switch_port/src/switch_lifecycle.c`, `switch_input.c`, `switch_main.c`, `switch_clock.c`.
- mkxp-z Switch: `switch/switch_swkbd.cpp`, `switch/switch_pickerui.cpp`, `docs/SWITCH.md`.
- The-Oracles-Project-NX: `launcher/main.c`, `sdl_*`, `ui/ui_anim.c`.

La regla: PokeDaisy conserva su UI; de los vecinos se toman **llamadas, orden de inicialización y manejo de errores**, no su interfaz.

---

## 1. Teclado de Switch (`Swkbd`)

### Lo que hace PokeDaisy hoy

`switch/ui/launcher_ui.c`:

```c
static bool keyboard_text(const char *header, const char *initial, char *out, size_t outsz) {
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0))) return false;
  swkbdConfigSetHeaderText(&kbd, header);
  swkbdConfigSetInitialText(&kbd, initial ? initial : "");
  swkbdConfigSetStringLenMax(&kbd, (u32)(outsz - 1));
  swkbdConfigSetType(&kbd, SwkbdType_Normal);
  Result rc = swkbdShow(&kbd, out, outsz);
  swkbdClose(&kbd);
  return R_SUCCEEDED(rc);
}
```

### Qué está bien

- Usa `Swkbd` nativo, no SDL text input (SDL text input puede sacar el teclado del sistema en momentos raros; Fulldex lo evita).
- `swkbdCreate`/`swkbdClose` emparejados.
- `swkbdConfigSetInitialText` para search/rename.
- `swkbdConfigSetStringLenMax` con el tamaño del buffer.
- `SwkbdType_Normal` es válido para nombres de juego con acentos.
- La cancelación se trata como `false` (no cambia nada).

### Qué falta o está mal

1. **No llama a `swkbdConfigMakePresetDefault`.**
   - `swkbdCreate` pone todo a cero; funciona, pero se pierden `initialCursorPos=1` (cursor al final), `returnButtonFlag`, `blurBackground` y el tipo QWERTY por defecto.
   - Referencia Fulldex: `swkbdConfigMakePresetDefault(&kbd)`.
   - Referencia mkxp: `swkbdConfigMakePresetDefault(&kbd)`.

2. **El header probablemente no se ve.**
   - `SwkbdTextDrawType_Line` solo aplica con `stringLenMax` entre 1 y 32; PokeDaisy usa 63 (search) y 199 (rename). El teclado usa `Box` y el header no aparece.
   - Solución: `swkbdConfigSetGuideText(&kbd, header)` (siempre visible) además/en lugar de `HeaderText`.
   - Referencia Fulldex: `swkbdConfigSetGuideText(&kbd, guide)`.

3. **No registra el `Result`.**
   - En hardware conviene `fprintf(stderr, "[swkbd] 0x%x\n", rc)` para distinguir cancelación de fallo real.
   - Referencia Fulldex: lo imprime.

4. **No limpia `out[0]` antes de `swkbdShow`.**
   - Si el usuario cancela, el caller no debe leer basura. Aunque el caller comprueba el bool, es más seguro.

5. **Rename puede generar un nombre demasiado largo.**
   - `out[200]` permite 199 bytes; el nombre final + extensión puede superar el límite de FAT/exFAT. Limitar a un tamaño seguro (por ejemplo 120) o validar `NAME_MAX`.

6. **Falta un modo numérico para el futuro editor de saves.**
   - Para nivel, IVs, EVs, dinero: `SwkbdType_NumPad` y `swkbdConfigSetStringLenMax` corto.
   - Para claves/API: preset password (`swkbdConfigMakePresetPassword`).

### Cambio propuesto

```c
static bool keyboard_text(const char *guide, const char *initial, char *out, size_t outsz) {
  if (!out || outsz < 2) return false;
  out[0] = 0;
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0))) return false;
  swkbdConfigMakePresetDefault(&kbd);
  swkbdConfigSetType(&kbd, SwkbdType_Normal);
  if (guide && *guide) swkbdConfigSetGuideText(&kbd, guide);
  swkbdConfigSetInitialText(&kbd, initial ? initial : "");
  swkbdConfigSetStringLenMax(&kbd, (u32)(outsz - 1));
  const Result rc = swkbdShow(&kbd, out, outsz);
  swkbdClose(&kbd);
  fprintf(stderr, "[swkbd] guide=\"%s\" rc=0x%x\n", guide ? guide : "", (unsigned)rc);
  if (R_FAILED(rc)) { out[0] = 0; return false; }
  return true;
}
```

No hay que llamar a `swkbdShow` desde otro hilo: el host lo hace en el hilo principal, correcto.

---

## 2. Touch

### Hoy

`linux/main.c`:

```c
if (appletGetOperationMode() != AppletOperationMode_Handheld) {
  switchTouchWasDown = false;
  pointerHeld = false;
  return;
}
```

- Inicializa `hidInitializeTouchScreen()` después de `SDL_Init`.
- Lee `hidGetTouchScreenStates(&state, 1)`.
- Mapea de 1280x720 al output del renderer.
- Desactiva `SDL_HINT_TOUCH_MOUSE_EVENTS` para no duplicar.
- Usa `pointerPulse` para que un toque rápido llegue al core.

### Problema

**Tabletop también tiene pantalla táctil**, pero el código solo la habilita en `Handheld`. En `Tabletop` el usuario no puede tocar la UI.

Referencia Emerald NX (`switch_input.c`): desactiva touch solo con `AppletOperationMode_Console` (dock), no con tabletop.

### Cambio propuesto

```c
if (appletGetOperationMode() == AppletOperationMode_Console) {
  switchTouchWasDown = false;
  pointerHeld = false;
  return;
}
```

Mantener el mapeo 1280x720 → output. En dock no hay touch, así que sigue desactivado.

### Pendiente adicional

- Drag scrolling con inercia en launcher y Companion.
- En el Companion nativo, distinguir tap, long-press y arrastre; hoy el launcher usa ~400 ms para long-press.

---

## 3. Ciclo de vida, HOME y salida

### Hoy

- `switch_clock_hook` escucha `AppletHookType_OnExitRequest` y `AppletFocusState`.
- `windowAway` se pone con eventos SDL `FOCUS_LOST`/`FOCUS_GAINED`.
- `pauseAway` (host.ini) por defecto está a `false`.
- No hay `appletMainLoop()` explícito en `events()`; el binario contiene una llamada (probablemente desde SDL), pero el host no la controla.
- No hay `__nx_applet_exit_mode = 1`.

### Referencias

- Emerald NX: `switch_lifecycle.c` usa `appletHook`, `appletMainLoop()` cada frame y `appletGetFocusState()`; `switch_main.c` define `__nx_applet_exit_mode = 1` y sale con `__libnx_exit`.
- mkxp-z: `appletMainLoop()` cada frame; foco pausa trabajo y resetea clocks al volver.
- Fulldex: `appletMainLoop()` en sus bucles.

### Cambios propuestos

1. En `events()` o en el inicio de cada bucle:

```c
#ifdef __SWITCH__
if (!appletMainLoop())
  running = 0;
#endif
```

2. En `linux/main.c`, fuera de `main`:

```c
#ifdef __SWITCH__
u32 __nx_applet_exit_mode = 1;
#endif
```

Verificar en hardware que el cierre desde title takeover no muestra “The software was closed because an error occurred”.

3. Foco:
   - En `AppletHookType_OnFocusState`, poner un flag `switchFocused`.
   - Si no hay foco, saltar `core.run()` y silenciar audio, o forzar `windowAway = true` en Switch.
   - Al volver, resetear clocks/audio y no reanudar con teclas held.

4. No llamar a `svcExitProcess` salvo emergencia; dejar que `return` + `__nx_applet_exit_mode` haga el cierre limpio.

---

## 4. CPU / memoria (clocks)

### Hoy

- `clkrst` a 1785 MHz con sesión CPU.
- Restaura el clock anterior en pérdida de foco y salida.
- No toca EMC.

### Referencias

- Fulldex: CPU 1785 y EMC 1600 durante fast-forward; restaura ambos.
- Emerald NX: CPU 1785; no EMC.
- mkxp-z: CPU 1785; `noboost.txt` para desactivar.

### Decisión

- Mantener CPU 1785 fijo mientras el juego corre.
- EMC 1600 es opcional; medir en mGBA antes de fijarlo. Si se usa, hacerlo con sesión `PcvModuleId_EMC` y restaurar en foco/salida.
- No abrir/cerrar sesiones cada frame; solo al cambiar de estado.

---

## 5. Sistema de ficheros

- PokeDaisy usa `sdmc:/switch/pokedaisy` y `romfs:/` con newlib.
- No hay `fsdevMountSdmc()` explícito en `main.c`; el port funciona porque SDL/romfs o libnx ya dejan `sdmc:` disponible. Si aparecen fallos de `fopen` en hardware, añadirlo al inicio y `fsdevUnmountAll()` al salir.
- Emerald NX lo hace explícito en `switch_main.c`; es la referencia si hay que depurar.
- `romfsInit` se hace en `launcher_ui_init`; `romfsExit` en shutdown. Correcto para las fuentes.

---

## 6. Diálogos de archivo y selector de portadas

- **No hay diálogo nativo de archivos en Horizon.** Lo confirma `The-Oracles-Project-NX/launcher/file_dialog.h` (“the Switch, which has no dialog”) y lo aplica Fulldex con una carpeta dedicada.
- Para SET COVER:
  - `sdmc:/switch/pokedaisy/covers/`
  - listar PNG/JPG, mostrar miniaturas, elegir con A/touch.
  - guardar la elección por ROM.
- Para LOAD SAVE / SAVE FOLDER:
  - `sdmc:/switch/pokedaisy/load/` y `saves/`, con selector propio.
- No usar `SDL_ShowOpenFileDialog` en Switch: no existe backend.

---

## 7. Texto y fuentes

- El launcher usa `SDL_ttf` con `romfs:/PixelSmall.ttf` y `romfs:/PixelOperator.ttf`.
- `text_width` hace `TTF_SetFontSize` por medición; el tamaño se reutiliza en el dibujo.
- La caché de texto (`TC_MAX 512`) es suficiente para el launcher; para el Companion nativo conviene una caché por tab o por tamaño.
- Atkinson solo para textos largos (GUIDE/DEX). No usar Atkinson en toda la UI.
- El Companion actual del core usa la fuente de píxeles a 320x240; la Fase 4 lo sustituye por TTF.

---

## 8. Empaquetado y arranque

- NRO único, core estático, sin `dlopen`.
- `romfs` con fuentes y licencias.
- NACP con versión de `app/build.gradle.kts`.
- Icono 256x256.
- `nx_create_nro` y `package.py`.
- Título en el HOME Menu: `PokeDaisy`.
- Title takeover recomendado para memoria y `clkrst`; album/applet puede rechazar clocks.

Pendiente:
- Verificar que el NRO sale limpio al cerrar desde title takeover.
- Verificar que el NRO no deja el clock boost al salir.
- Verificar que el log de stderr no crece sin límite (hoy va a consola/nxlink; no hay archivo rotado como Emerald NX). Opcional: log a `sdmc:/switch/pokedaisy/pokedaisy.log` con rotación.

---

## 9. Lo que no hay que copiar

- **UI de Fulldex**: `launcher.h`, `ui_settings.h`, `glass.h` son su lenguaje visual. Solo se reutilizan loaders/estructuras.
- **UI de Emerald NX**: es el motor del juego, no el launcher.
- **UI de mkxp-z**: picker de RPG Maker; solo interesan teclado/touch/lifecycle.
- **UI de Oracles**: su `ui_draw`/`ui_font` es un renderer CSS-like; se puede tomar `ui_anim.c` (MIT) y patrones de `pause.c`, no la estética.
- **Código macOS**: `mac_menu.m`, updater, signing, GameController; fuera de Switch.
- **Código Android**: intents, document picker, `ADD TO HOME` de Android; en Switch son forwarders NRO.

---

## 10. Resumen de acciones nativas

| Acción | Prioridad | Tamaño | Referencia |
|---|---|---|---|
| `Swkbd` preset + guide + cancel/log | P0 | S | Fulldex `Keyboard`, mkxp `switch_swkbd` |
| Touch en tabletop | P0 | S | Emerald NX `switch_input.c` |
| `appletMainLoop` explícito | P0 | S | Emerald NX, mkxp, Fulldex |
| `__nx_applet_exit_mode = 1` | P0 (verificar) | S | Emerald NX `switch_main.c` |
| Pausa al perder foco | P1 | S/M | Emerald NX `switch_lifecycle.c` |
| EMC 1600 opcional | P2 | S | Fulldex `FastClock` |
| Log rotado | P3 | S | Emerald NX, mkxp |
| Selector de portadas propio | P1 | M | Fulldex `ImportArt` |
| Selector de saves propio | P2 | M | Fulldex `artwork/`, `saves_page.h` |
