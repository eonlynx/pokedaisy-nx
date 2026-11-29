#ifndef POKEDAISY_HUD_UI_H
#define POKEDAISY_HUD_UI_H

#include <SDL.h>
#include <stdbool.h>

/* Native Android FieldHud at the window's own pixels (no 256x192/320x240
 * rescale), plus the status bar. Draws only when a game is running and the
 * HUD is on. */
bool hud_ui_available(void);
void hud_ui_present(SDL_Renderer *renderer, int width, int height, SDL_Rect frame);
/* A press on a HUD target or popup: true when the HUD took it. */
bool hud_ui_pointer(int x, int y, bool click);
/* Virtual D-pad/A/B bits in RETRO_DEVICE_ID_JOYPAD order, while a touch is held. */
unsigned hud_ui_virtual_keys(void);
/* OFF / GAME / COMPANION status bar, shared with Companion SETTINGS. */
int hud_ui_status_mode(void);
const char *hud_ui_status_name(void);
void hud_ui_status_next(void);
int hud_ui_pad_size(void);
int hud_ui_pad_opacity(void);
void hud_ui_pad_size_next(void);
void hud_ui_pad_opacity_next(void);

#endif
