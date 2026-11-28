#ifndef POKEDAISY_COMPANION_SETTINGS_H
#define POKEDAISY_COMPANION_SETTINGS_H

#include <stdbool.h>

struct ui_surface;

void companion_settings_open(void);
void companion_settings_close(void);
void companion_settings_draw(struct ui_surface *c, int x, int y, int w, int h);
/* True when the input was used inside SETTINGS (a pick-list closed, a row moved). */
bool companion_settings_keys(int dx, int dy, bool accept, bool back);
bool companion_settings_pointer(int x, int y, bool click);
void companion_settings_drag(int dx, int dy);

#endif
