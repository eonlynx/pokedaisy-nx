#ifndef POKEDAISY_COMPANION_PARTY_H
#define POKEDAISY_COMPANION_PARTY_H

#include <stdbool.h>

struct ui_surface;

void companion_party_open(void);
void companion_party_close(void);
void companion_party_draw(struct ui_surface *c, int x, int y, int w, int h);
/* True when the input was used inside PARTY (a summary closed, a slot moved). */
bool companion_party_keys(int dx, int dy, bool accept, bool back);
bool companion_party_pointer(int x, int y, bool click);
void companion_party_drag(int dx, int dy);

#endif
