# Launcher UI: qué es Android y qué falta en Switch

Documento de decisión visual. Nace de la auditoría de `app/` y de la comparación
con el merge `mac-launcher`. Su conclusión cambia el rumbo del launcher:

> El launcher actual de Switch es un **subconjunto funcional** del launcher
> clásico de Android, no la paridad visual completa. El launcher moderno de
> Android incluye una **página de medios** (fanart, box art, captura, ficha,
> sinopsis) que `mac-launcher` no tiene. No se debe seguir “pintando TTF encima
> del layout del Mac” como solución final.

La UI aprobada de Switch se mantiene: barra superior completa, **sin rail
lateral**, Ajustes en `Y`. Lo que cambia es el nivel de fidelidad de los
componentes y la incorporación de la página de medios.

---

## 1. Las dos capas del launcher Android

### 1.1 Biblioteca clásica (pixel-art)

Referencias:

- `LibraryScreen.kt:271-298` (`LibraryFrame`): `AppBackdrop(logos = true)`;
  en pantalla ancha `LibraryNav(vertical = true)` a la izquierda; en pantalla
  alta, barra inferior; cabecera `OptionTitleWindow`; contenido y overlays.
- `LibraryActivity.kt:1844-1994` (`LauncherList`): rail GAMES / TOOLS /
  SETTINGS, cabecera POKéDAISY, botones sort/search/grid/add/refresh/help,
  `SearchStrip`, `QuickViewPills`, grid o lista de `RomTile`/`RomRow`,
  `ButtonLegend` y `LauncherMenuOverlay`.

No es Material 3. Usa:

- `LibraryScreen.kt:69-93` (`LibraryCard`): `OptionListWindow` con marco
  pixelado, `gbaFocusRing`, relleno blanco al enfocar.
- `GbaMenu.kt` (`OptionTitleWindow`, `OptionListWindow`): marcos de varias
  capas pixeladas.
- `QuickViewPills.kt:45-170`: pills pixeladas con borde, relleno, rayas
  diagonales en la activa, iconos de estrella/reloj y anillo de foco.
- `LibraryTools.kt:118-193` (`LibraryNav`): rail/barra con iconos pixel de
  32/36, etiqueta pequeña, bloque blanco en la sección abierta y badge NEW.
- `GbaMenu.kt` (`OptionColors`): paleta de ventanas pixeladas.
- `DaisyBackdrop.kt:38-101`: página clara/noche, tres blobs, rejilla de puntos
  cada 12 dp y **petals/logo animados** en un loop de 10 minutos.
- `LibraryScreen.kt:301-306` (`LibraryHeaderIcon`): botón pixelado.
- `LibraryScreen.kt:317-368` (`LibraryGameMenu`): `DropdownMenu` solo como
  primitiva; las filas son GbaText, iconos y borde pixelado.

Material 3 aparece como infraestructura (`DropdownMenu`, `Icon`, `Text`), no
como lenguaje visual.

### 1.2 Launcher de doble pantalla (página de medios)

Referencias:

- `LauncherScreen.kt:86-95`: dos pantallas; `X` intercambia lista y medios con
  animación.
- `LauncherScreen.kt:327-421` (`LauncherMediaPane` / `MediaPage`):
  - fondo fanart o screenshot con `ContentScale.Crop` y degradado
    `0x66000000 -> 0xE6000000`;
  - layout ancho: box art a la izquierda (40%), logo arriba, captura/vídeo y
    ficha de datos, sinopsis abajo;
  - layout cuadrado: logo arriba, box art + ficha, captura + sinopsis.
- `LauncherScreen.kt:436-458` (`BoxArt`): box art en marco o cartucho dibujado.
- `LauncherScreen.kt:460-481` (`Screen`): screenshot 3:2 o vídeo tras 1,2 s.
- `LauncherScreen.kt:486-509` (`FactsWindow`): RELEASED, DEVELOPER, PUBLISHER,
  GENRE, PLAYERS, RATING, LAST PLAYED, SAVE.
- `LauncherScreen.kt:528-541` (`Story`): sinopsis con `AutoScroll`.
- `LauncherScreen.kt:548-576` (`AutoScroll`): scroll lento con pausas y
  fundido en los bordes.
- `LauncherScreen.kt:610-673` (`LauncherMenuOverlay`): menú del launcher con
  iconos y leyenda.
- `LauncherScreen.kt:675-760` (`ButtonLegend`, `FaceButton`): leyenda A/B/X/Y.

Esto es lo que se siente “moderno”. **No existe en `mac-launcher`.**

---

## 2. Tipografías reales

La fuente por defecto **no es Atkinson**:

- `Prefs.kt:1004-1007`: `appFont` por defecto es `4`, que es
  `AppFont.PIXEL_SMALL`.
- `AppFont.kt:16-32`: `DEFAULT = PIXEL_SMALL`; el menú es
  `PIXEL_SMALL, PIXEL, SMOOTH, SMOOTH_BOLD, SYSTEM`.
- `Theme.kt:366-374`: `pixelFontFamily()` devuelve `pixelSmall()` si el ajuste
  es `PIXEL_SMALL`; si no, `pixel()`.
- `PixelTypeface.kt:14-43`: “The app's one font: Pixel Operator…”, con
  PixelSmall como variante pequeña y Atkinson para `smooth`/`reading`.
- `GbaText.kt:96-116`: métricas con `textScale = 1.25` para texto principal y
  `1.0` para secundario, con escalado a píxeles enteros.
- `GbaText.kt:132-146`: sombra de **tres copias** (derecha, abajo y diagonal),
  no una sombra Material.

Atkinson Hyperlegible aparece en:

- `PixelTypeface.kt:117-134`: fuente de lectura para manual/docs.
- `AppFont.kt`: modos `SMOOTH`, `SMOOTH_BOLD` y `SYSTEM`.
- `CompanionSettingsScreen.kt:993-998`: fila `FONT`.

Conclusión: PixelSmall/PixelOperator para la UI; Atkinson solo para sinopsis,
manual y textos largos.

---

## 3. Qué es `mac-launcher` realmente

`linux/library.h` lo describe como “the app's library (LibraryActivity)”: rail
GAMES / TOOLS / SETTINGS, cabecera POKéDAISY, pills, grid/lista, menú de juego
y leyenda. Es el **clásico**, no el launcher de doble pantalla.

Lo que tiene:

- backdrop de blobs + rejilla, pero cacheado estático y sin petals animados;
- rail, cabecera, pills, grid/lista, settings, tools;
- búsqueda, favoritos, recientes, ocultos, saves, covers locales;
- menú de juego parcial.

Lo que **no** tiene:

- `LauncherMediaPane`, `MediaPage`, `FactsWindow`, `Story`, `AutoScroll`,
  crossfade ni el swap `X`;
- ScreenScraper ni medios (fanart, screenshot, vídeo, wheel, sinopsis);
- badges NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED;
- las 8 herramientas de Android (solo SAVE EDITOR, TRADE SAVES, ADD GAMES);
- el menú de juego completo de Android;
- la composición exacta de `LibraryNav` con iconos/badge;
- animaciones de carga, intercambio de pantallas y temas seasonal completos.

En resumen: es el clásico Android en C, más plano y sin la capa de medios.

---

## 4. Estado actual de Switch

Lo que ya hay:

- barra superior completa con flor, `POKéDAISY` y 5 acciones reales;
- sin rail; Ajustes en `Y`, según el diseño aprobado;
- pills, lista/grid, portadas, favoritos, save, menú de juego;
- TTF PixelSmall/PixelOperator, Glass cacheado, temas claro/oscuro;
- búsqueda/rename con `Swkbd`, borrar, backups, ocultar.

Lo que falta para paridad visual:

- PixelSmall como fuente principal **por defecto** (hoy el launcher usa
  PixelSmall/PixelOperator, pero no reproduce las métricas 1.25/1.0 ni la
  sombra de tres copias de `GbaText`);
- marcos pixelados por capas exactos (`OptionTitleWindow`,
  `OptionListWindow`, `LibraryCard`, `QuickViewPills`);
- `DaisyBackdrop` animado con petals/logo y drift de 30 s;
- badges NEW / PLAYING / BLOCKED / NOT SUPPORTED / PARTIALLY SUPPORTED;
- menú de juego a dos columnas con iconos y todas las acciones reales;
- ToolsPage completa (solo las que tengan backend Switch);
- página de medios con `X`: fanart/screenshot, logo, box art, captura/vídeo,
  ficha, sinopsis con auto-scroll;
- crossfades, swap de pantalla, auto-scroll y carga de medios;
- ScreenScraper opcional (primero medios locales).

El launcher actual es **interino funcional**, no la paridad final.

---

## 5. Decisión corregida

1. **No seguir con “TTF superpuesto al layout del Mac”** como solución final.
   Solo mejora la nitidez del listado clásico; no crea la página de medios ni
   la composición moderna.
2. **Conservar `linux/library.c` como backend** de datos/acciones
   (`library_native_*`), sin usar su dibujo para la UI final.
3. **Escribir la UI en `switch/ui/`** con Canvas ARGB nativo y TTF/Glass:
   - PixelSmall por defecto; PixelOperator como opción; Atkinson para lectura;
   - sombra de tres copias;
   - marcos pixelados y pills de Android;
   - backdrop animado;
   - página de medios adaptada a una sola pantalla.
4. **Mantener el layout aprobado de Switch**: barra superior, sin rail,
   Ajustes en `Y`. La página de medios se abre con `X`.
5. **No copiar la UI de Fulldex, Emerald NX, mkxp-z ni Oracles.** Solo lógica.

El intento de TTF por captura queda en `stash@{0}` y es obsoleto; no es la
solución final.

---

## 6. Plan 1B corregido

### 1B.1 — Datos headless

- [ ] Adaptador de `linux/library.c` sin dibujar: ROMs, títulos, SHA-1,
      categorías, hacks, covers, favoritos, recientes, ocultos, saves,
      búsqueda, orden, filtros.
- [ ] Añadir campos que Android tiene y el Mac no: `playing`, `isNew`,
      `support` (`BLOCKED / UNSUPPORTED / PARTIAL`), `lastPlayed`.
- [ ] Medios locales: `box`, `fanart`, `screenshot`, `title`, `wheel`, `video`,
      `cart`.
- [ ] Persistencia de la elección de portada y de medios.

### 1B.2 — Shell nativa

- [ ] Canvas 1280x720 / 1920x1080 sin reescalar un canvas 640x360.
- [ ] `DaisyBackdrop` animado: blobs, puntos y petals/logo.
- [ ] Glass cacheado por tamaño/tema.
- [ ] Barra superior, pills, contenido, leyenda.
- [ ] TTF PixelSmall por defecto; PixelOperator opcional; Atkinson lectura.
- [ ] Sombra de tres copias y métricas 1.25/1.0.

### 1B.3 — Tarjetas y navegación

- [ ] `LibraryCard` / `RomTile` / `RomRow` con marcos por capas, cover well,
      focus ring, fill blanco, favorito/save, badges.
- [ ] Grid/lista, foco con mando, touch, drag scrolling.
- [ ] Menú de juego a dos columnas con iconos y acciones reales.
- [ ] Search/Sort/Tools/Settings.

### 1B.4 — ToolsPage

- [ ] PATCH A ROM, LINK PLAY, SAVE EDITOR, TRADE SAVES, PAL PARK,
      POKÉ TRANSFER, COLLECTION, SPRITE PACK: solo las que tengan backend
      Switch; el resto no se muestra.

### 1B.5 — Página de medios

- [ ] `X` alterna lista ↔ medios con crossfade.
- [ ] Fondo fanart/screenshot + degradado.
- [ ] Logo, box art, captura/vídeo, ficha, sinopsis con auto-scroll.
- [ ] Medios locales primero; ScreenScraper después, opcional.

### 1B.6 — Animaciones y rendimiento

- [ ] Petals/logo, crossfade, auto-scroll, carga de medios.
- [ ] Componer solo cuando cambia la UI; textura cacheada cuando está quieta.
- [ ] Mantener mGBA/`clkrst`/HID intactos.

### 1B.7 — Hardware

- [ ] 720p/1080p, handheld/tabletop/dock.
- [ ] Touch y mando.
- [ ] Sin regresiones en GB/GBC/GBA/Companion.

---

## 7. Criterios de aceptación

- La UI se compone a 1280x720/1920x1080 reales, no a 640x360 escalado.
- PixelSmall es la fuente principal por defecto.
- La sombra de texto es de tres copias.
- El backdrop tiene blobs, puntos y petals animados.
- Las tarjetas y pills usan los marcos pixelados de Android, no Material3.
- NEW/PLAYING/support badges solo si el backend los conoce.
- ToolsPage no muestra herramientas sin backend.
- `X` abre la página de medios con fanart, box art, captura, ficha y sinopsis.
- El launcher actual sigue funcionando como fallback hasta que la nueva shell
  esté completa.
- GB/GBC/GBA, Companion, saves y estados no se rompen.

---

## 8. Lo que no se hace

- No se usa `library_draw`/`library_draw_top`/`library_present` como UI final.
- No se copia el dibujo de `mac-launcher`.
- No se convierte todo a Material3.
- No se usa Atkinson en toda la UI.
- No se añade un rail si el diseño aprobado de Switch no lo quiere.
- No se muestra ScreenScraper hasta que haya red y decisión de producto.
