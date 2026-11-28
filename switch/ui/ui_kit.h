#ifndef POKEDAISY_UI_KIT_H
#define POKEDAISY_UI_KIT_H

#include "pd_canvas.h"

#include <stdbool.h>
#include <stdint.h>

/* Shared native-resolution drawing for the Switch UI: ARGB primitives, TTF text
 * with the launcher's cache, a simple Glass panel and a full-screen dim. */
bool ui_kit_init(void);
void ui_kit_shutdown(void);
bool ui_kit_active(void);
void ui_kit_resize(int width, int height);
int ui_kit_width(void);
int ui_kit_height(void);
int ui_kit_scale(void);

uint32_t ui_kit_mix(uint32_t a, uint32_t b, int k);
void ui_kit_put(struct pd_canvas *c, int x, int y, uint32_t col);
void ui_kit_blend(struct pd_canvas *c, int x, int y, uint32_t col, int a);
int ui_kit_cov(int x, int y, int w, int h, int r);
void ui_kit_round_fill(struct pd_canvas *c, int x, int y, int w, int h, int r, uint32_t col, int alpha);
void ui_kit_round_stroke(struct pd_canvas *c, int x, int y, int w, int h, int r, int t, uint32_t col, int alpha);
void ui_kit_line(struct pd_canvas *c, int x0, int y0, int x1, int y1, int t, uint32_t col, int a);
void ui_kit_fill_circle(struct pd_canvas *c, int cx, int cy, int r, uint32_t col, int a);
void ui_kit_stroke_circle(struct pd_canvas *c, int cx, int cy, int r, int t, uint32_t col, int a);
void ui_kit_fill_tri(struct pd_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t col, int a);

int ui_kit_text_width(const char *text, int font, int px);
void ui_kit_text_draw(struct pd_canvas *c, int x, int y, const char *text, int font, int px, uint32_t color,
                      uint32_t shadow, int align);
void ui_kit_text_fit(struct pd_canvas *c, int x, int y, int maxw, const char *text, int font, int px, uint32_t color,
                     uint32_t shadow);

void ui_kit_dim(struct pd_canvas *c, int alpha);
void ui_kit_panel(struct pd_canvas *c, int x, int y, int w, int h, int r, uint32_t fill, uint32_t border, int alpha);

#endif
