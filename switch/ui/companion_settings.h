#ifndef POKEDAISY_COMPANION_SETTINGS_H
#define POKEDAISY_COMPANION_SETTINGS_H

#include <stdbool.h>

struct pd_canvas;

void companion_settings_open(void);
void companion_settings_close(void);
void companion_settings_draw(struct pd_canvas *c, int x, int y, int w, int h);
/* True when the input was used inside SETTINGS (a pick-list closed, a row moved). */
bool companion_settings_keys(int dx, int dy, bool accept, bool back);
bool companion_settings_pointer(int x, int y, bool click);

#endif
