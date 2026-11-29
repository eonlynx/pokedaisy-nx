#ifndef POKEDAISY_COMPANION_TABS_H
#define POKEDAISY_COMPANION_TABS_H

#include <SDL.h>
#include <stdbool.h>

struct ui_surface;

/* Native Android Companion tab bodies, drawn with ui_kit at the window's own
 * resolution. No 320x240 canvas is involved. */
void companion_tabs_open(int tab);
void companion_tabs_draw(struct ui_surface *s, int tab, int x, int y, int w, int h);
bool companion_tabs_keys(int tab, int dir, bool accept, bool back);
bool companion_tabs_pointer(int tab, int x, int y, bool click);
void companion_tabs_drag(int dy);

#endif
