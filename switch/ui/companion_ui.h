#ifndef POKEDAISY_COMPANION_UI_H
#define POKEDAISY_COMPANION_UI_H

#include <stdbool.h>
#include <stdint.h>

struct SDL_Renderer;

/* The native Android-style floating Companion: geometry from SidePanel.kt
 * (879x634 at 720p, 1317x950 at 1080p), dim 0x8C, title frame, X and tab bar.
 * PARTY and SETTINGS are native; tabs without a native screen stay hidden. */
bool companion_ui_init(void);
void companion_ui_shutdown(void);
bool companion_ui_active(void);
void companion_ui_open(int tab);
void companion_ui_close(void);
void companion_ui_resize(int width, int height);

/* dx/dy: D-pad or stick step (-1/0/+1). prev/next: L/R. */
void companion_ui_keys(int dx, int dy, bool accept, bool back, bool prev, bool next);
/* Touch drag in output pixels: scrolls the active tab's list. */
void companion_ui_drag(int dx, int dy);
/* Pointer in output pixels; click is a press this frame. */
void companion_ui_pointer(int x, int y, bool click);

void companion_ui_present(struct SDL_Renderer *renderer, int width, int height);

#endif
