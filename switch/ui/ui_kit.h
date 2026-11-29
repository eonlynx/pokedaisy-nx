#ifndef POKEDAISY_UI_KIT_H
#define POKEDAISY_UI_KIT_H

#include "pd_canvas.h"

#include <stdbool.h>
#include <stdint.h>

struct SDL_Renderer;

/* Shared native-resolution drawing for the Switch UI: ARGB primitives, TTF text
 * with the launcher's cache, a simple Glass panel and a full-screen dim. */
bool ui_kit_init(void);
void ui_kit_shutdown(void);
bool ui_kit_active(void);
void ui_kit_resize(int width, int height);
int ui_kit_width(void);
int ui_kit_height(void);
int ui_kit_scale(void);
/* The app's FONT choice: 0 PIXEL SMALL (the default), 1 PIXEL OPERATOR.
 * Atkinson (font 2) stays for DocsReader / GUIDE. */
void ui_kit_set_font_mode(int mode);
int ui_kit_font_mode(void);

/* The single native overlay surface. ARGB8888 with a real alpha channel; the
 * frame is transparent until a screen draws on it, and the presenter uploads
 * one shared texture. No key color. */
struct ui_surface {
  uint32_t *px;
  int w, h;
};
struct ui_surface *ui_kit_frame(int width, int height);
void ui_kit_frame_present(struct SDL_Renderer *renderer);
void ui_surface_fill_rect(struct ui_surface *s, int x, int y, int w, int h, uint32_t rgb, int alpha);
void ui_surface_blend(struct ui_surface *s, int x, int y, uint32_t rgb, int alpha);
void ui_surface_round_fill(struct ui_surface *s, int x, int y, int w, int h, int r, uint32_t rgb, int alpha);
void ui_surface_round_stroke(struct ui_surface *s, int x, int y, int w, int h, int r, int t, uint32_t rgb, int alpha);
void ui_surface_line(struct ui_surface *s, int x0, int y0, int x1, int y1, int t, uint32_t rgb, int alpha);
void ui_surface_fill_circle(struct ui_surface *s, int cx, int cy, int r, uint32_t rgb, int alpha);
void ui_surface_stroke_circle(struct ui_surface *s, int cx, int cy, int r, int t, uint32_t rgb, int alpha);
int ui_surface_text_width(const char *text, int font, int px);
void ui_surface_text(struct ui_surface *s, int x, int y, const char *text, int font, int px, uint32_t color,
                     uint32_t shadow, int align);
void ui_surface_text_fit(struct ui_surface *s, int x, int y, int maxw, const char *text, int font, int px,
                         uint32_t color, uint32_t shadow);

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

#endif
