#ifndef POKEDAISY_PAUSE_UI_H
#define POKEDAISY_PAUSE_UI_H

#include <stdbool.h>
#include <stdint.h>

struct SDL_Renderer;

bool pause_ui_init(void);
void pause_ui_shutdown(void);
bool pause_ui_active(void);
/* TURBO A: the host ORs A into the core input while this is on. */
bool pause_ui_turbo(void);
void pause_ui_open(void);
void pause_ui_close(void);
void pause_ui_resize(int width, int height);

/* dir: -1 up, +1 down, 0 none. accept/back are the A/B presses. */
void pause_ui_keys(int dir, bool accept, bool back);
/* Touch drag in output pixels. */
void pause_ui_drag(int dx, int dy);
/* Pointer in output pixels; click is a press this frame. */
void pause_ui_pointer(int x, int y, bool click);
/* Draws the panel over the already-presented game frame, then leaves it for the
 * caller's SDL_RenderPresent. */
void pause_ui_present(struct SDL_Renderer *renderer, int width, int height);

#endif
