#ifndef POKEDAISY_LAUNCHER_UI_H
#define POKEDAISY_LAUNCHER_UI_H

#include <stdbool.h>
#include <stdint.h>

struct pd_canvas;

/* The native Switch launcher. It reads games from linux/library.c (library_native_*) and draws them with TTF text
 * into an ARGB canvas at the renderer's own size. Returns false when the fonts/RomFS are unavailable: the host then
 * keeps the old library drawing. */
bool launcher_ui_init(int width, int height);
void launcher_ui_shutdown(void);
bool launcher_ui_active(void);
void launcher_ui_resize(int width, int height);
void launcher_ui_draw(struct pd_canvas *c);
void launcher_ui_keys(unsigned down);
void launcher_ui_pointer(int x, int y, bool click, int wheel);
/* Touch drag in output pixels: scrolls the list/grid. */
void launcher_ui_drag(int dx, int dy);
/* Called every frame while a finger/mouse is down, for the ~400 ms long-press that opens a game's options. */
void launcher_ui_hold(int x, int y, bool held);
/* Data changed under it (a cover landed, a game was added): redraw next time. */
void launcher_ui_invalidate(void);

#endif
