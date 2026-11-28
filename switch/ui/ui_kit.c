#include "ui_kit.h"

#include <SDL.h>
#include <SDL_ttf.h>
#include <switch.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UI_KIT_TEXT_CACHE 512

static int kitW = 1280, kitH = 720, kitScale = 2;
static bool active;
static TTF_Font *fontSmall, *fontTitle;

typedef struct {
  char text[192];
  int font, px;
  uint32_t color;
  SDL_Surface *surf;
  unsigned used;
} KitText;
static KitText cache[UI_KIT_TEXT_CACHE];
static unsigned clockTick;

bool ui_kit_active(void) { return active; }
int ui_kit_width(void) { return kitW; }
int ui_kit_height(void) { return kitH; }
int ui_kit_scale(void) { return kitScale; }

bool ui_kit_init(void) {
  if (active)
    return true;
  if (R_FAILED(romfsInit())) {
    fprintf(stderr, "[ui_kit] romfsInit failed: fonts unavailable\n");
    return false;
  }
  if (TTF_Init() != 0) {
    fprintf(stderr, "[ui_kit] TTF_Init: %s\n", TTF_GetError());
    romfsExit();
    return false;
  }
  fontSmall = TTF_OpenFont("romfs:/PixelSmall.ttf", 16);
  fontTitle = TTF_OpenFont("romfs:/PixelOperator.ttf", 16);
  if (!fontSmall || !fontTitle) {
    fprintf(stderr, "[ui_kit] fonts: %s\n", TTF_GetError());
    if (fontSmall)
      TTF_CloseFont(fontSmall);
    if (fontTitle)
      TTF_CloseFont(fontTitle);
    fontSmall = fontTitle = NULL;
    TTF_Quit();
    romfsExit();
    return false;
  }
  active = true;
  atexit(ui_kit_shutdown);
  return true;
}

void ui_kit_shutdown(void) {
  if (!active)
    return;
  active = false;
  for (int i = 0; i < UI_KIT_TEXT_CACHE; i++)
    if (cache[i].surf) {
      SDL_FreeSurface(cache[i].surf);
      cache[i].surf = NULL;
    }
  if (fontSmall)
    TTF_CloseFont(fontSmall);
  if (fontTitle)
    TTF_CloseFont(fontTitle);
  fontSmall = fontTitle = NULL;
  TTF_Quit();
  romfsExit();
}

void ui_kit_resize(int width, int height) {
  if (width <= 0 || height <= 0)
    return;
  kitW = width;
  kitH = height;
  kitScale = height / 360;
  if (kitScale < 1)
    kitScale = 1;
}

uint32_t ui_kit_mix(uint32_t a, uint32_t b, int k) {
  int ar = a >> 16 & 255, ag = a >> 8 & 255, ab = a & 255;
  int br = b >> 16 & 255, bgc = b >> 8 & 255, bb = b & 255;
  int r = ar + (br - ar) * k / 255, g = ag + (bgc - ag) * k / 255, bl = ab + (bb - ab) * k / 255;
  return (uint32_t)r << 16 | (uint32_t)g << 8 | (uint32_t)bl;
}

void ui_kit_put(struct pd_canvas *c, int x, int y, uint32_t col) {
  if (!c || !c->px || x < c->cx0 || x >= c->cx1 || y < c->cy0 || y >= c->cy1)
    return;
  c->px[y * c->w + x] = col & 0xFFFFFF;
}

void ui_kit_blend(struct pd_canvas *c, int x, int y, uint32_t col, int a) {
  if (a <= 0 || !c || !c->px || x < c->cx0 || x >= c->cx1 || y < c->cy0 || y >= c->cy1)
    return;
  if (a >= 255) {
    c->px[y * c->w + x] = col & 0xFFFFFF;
    return;
  }
  uint32_t d = c->px[y * c->w + x];
  c->px[y * c->w + x] = ui_kit_mix(d, col, a);
}

int ui_kit_cov(int x, int y, int w, int h, int r) {
  if (x < 0 || y < 0 || x >= w || y >= h)
    return 0;
  int cx = x < r ? r : x >= w - r ? w - r - 1 : x;
  int cy = y < r ? r : y >= h - r ? h - r - 1 : y;
  float d = sqrtf((float)(x - cx) * (x - cx) + (float)(y - cy) * (y - cy));
  float a = (float)r + 0.5f - d;
  return a <= 0 ? 0 : a >= 1 ? 255 : (int)(a * 255);
}

void ui_kit_round_fill(struct pd_canvas *c, int x, int y, int w, int h, int r, uint32_t col, int alpha) {
  if (w <= 0 || h <= 0)
    return;
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++) {
      int a = ui_kit_cov(xx, yy, w, h, r);
      if (a)
        ui_kit_blend(c, x + xx, y + yy, col, a * alpha / 255);
    }
}

void ui_kit_round_stroke(struct pd_canvas *c, int x, int y, int w, int h, int r, int t, uint32_t col, int alpha) {
  if (w <= 0 || h <= 0)
    return;
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++) {
      int a = ui_kit_cov(xx, yy, w, h, r);
      int b = ui_kit_cov(xx - t, yy - t, w - 2 * t, h - 2 * t, r - t);
      int ring = a - b;
      if (ring > 0)
        ui_kit_blend(c, x + xx, y + yy, col, ring * alpha / 255);
    }
}

void ui_kit_line(struct pd_canvas *c, int x0, int y0, int x1, int y1, int t, uint32_t col, int a) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
  for (;;) {
    for (int yy = -t / 2; yy <= t / 2; yy++)
      for (int xx = -t / 2; xx <= t / 2; xx++)
        ui_kit_blend(c, x0 + xx, y0 + yy, col, a);
    if (x0 == x1 && y0 == y1)
      break;
    int e2 = 2 * err;
    if (e2 >= dy)
      err += dy, x0 += sx;
    if (e2 <= dx)
      err += dx, y0 += sy;
  }
}

void ui_kit_fill_circle(struct pd_canvas *c, int cx, int cy, int r, uint32_t col, int a) {
  for (int y = -r; y <= r; y++)
    for (int x = -r; x <= r; x++)
      if (x * x + y * y <= r * r)
        ui_kit_blend(c, cx + x, cy + y, col, a);
}

void ui_kit_stroke_circle(struct pd_canvas *c, int cx, int cy, int r, int t, uint32_t col, int a) {
  for (int y = -r - t; y <= r + t; y++)
    for (int x = -r - t; x <= r + t; x++) {
      int d2 = x * x + y * y;
      if (d2 <= (r + t / 2) * (r + t / 2) && d2 >= (r - t / 2) * (r - t / 2))
        ui_kit_blend(c, cx + x, cy + y, col, a);
    }
}

void ui_kit_fill_tri(struct pd_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t col, int a) {
  int minx = x1 < x2 ? x1 < x3 ? x1 : x3 : x2 < x3 ? x2 : x3;
  int maxx = x1 > x2 ? x1 > x3 ? x1 : x3 : x2 > x3 ? x2 : x3;
  int miny = y1 < y2 ? y1 < y3 ? y1 : y3 : y2 < y3 ? y2 : y3;
  int maxy = y1 > y2 ? y1 > y3 ? y1 : y3 : y2 > y3 ? y2 : y3;
  int d = (y2 - y3) * (x1 - x3) + (x3 - x2) * (y1 - y3);
  if (!d)
    return;
  for (int y = miny; y <= maxy; y++)
    for (int x = minx; x <= maxx; x++) {
      int a1 = (y2 - y3) * (x - x3) + (x3 - x2) * (y - y3);
      int b1 = (y3 - y1) * (x - x3) + (x1 - x3) * (y - y3);
      int c1 = d - a1 - b1;
      if ((a1 >= 0 && b1 >= 0 && c1 >= 0) || (a1 <= 0 && b1 <= 0 && c1 <= 0))
        ui_kit_blend(c, x, y, col, a);
    }
}

static int font_for(const char *text, int font) {
  if (font == 0 && text)
    for (const unsigned char *p = (const unsigned char *)text; *p; p++)
      if (*p >= 0x80)
        return 1;
  return font;
}

static SDL_Surface *text_surface(const char *text, int font, int px, uint32_t color) {
  if (!text || !*text)
    return NULL;
  font = font_for(text, font);
  for (int i = 0; i < UI_KIT_TEXT_CACHE; i++)
    if (cache[i].surf && cache[i].font == font && cache[i].px == px && cache[i].color == color && !strcmp(cache[i].text, text)) {
      cache[i].used = ++clockTick;
      return cache[i].surf;
    }
  TTF_Font *f = font ? fontTitle : fontSmall;
  if (!f || TTF_SetFontSize(f, px) < 0)
    return NULL;
  SDL_Color col = {(Uint8)(color >> 16), (Uint8)(color >> 8), (Uint8)color, 255};
  SDL_Surface *raw = TTF_RenderUTF8_Blended(f, text, col);
  if (!raw)
    return NULL;
  SDL_Surface *surf = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
  SDL_FreeSurface(raw);
  if (!surf)
    return NULL;
  int slot = -1;
  unsigned oldest = ~0u;
  for (int i = 0; i < UI_KIT_TEXT_CACHE; i++)
    if (!cache[i].surf) {
      slot = i;
      break;
    } else if (cache[i].used < oldest) {
      oldest = cache[i].used;
      slot = i;
    }
  if (cache[slot].surf) {
    SDL_FreeSurface(cache[slot].surf);
    cache[slot].surf = NULL;
  }
  snprintf(cache[slot].text, sizeof cache[slot].text, "%s", text);
  cache[slot].font = font;
  cache[slot].px = px;
  cache[slot].color = color;
  cache[slot].surf = surf;
  cache[slot].used = ++clockTick;
  return surf;
}

static void text_blit(struct pd_canvas *c, SDL_Surface *s, int x, int y) {
  if (!s)
    return;
  for (int yy = 0; yy < s->h; yy++)
    for (int xx = 0; xx < s->w; xx++) {
      uint32_t p = ((uint32_t *)s->pixels)[(yy * s->pitch + xx * 4) / 4];
      int a = p >> 24;
      if (a)
        ui_kit_blend(c, x + xx, y + yy, p & 0xFFFFFF, a);
    }
}

int ui_kit_text_width(const char *text, int font, int px) {
  if (!text || !*text)
    return 0;
  font = font_for(text, font);
  TTF_Font *f = font ? fontTitle : fontSmall;
  if (!f || TTF_SetFontSize(f, px) < 0)
    return 0;
  int w = 0, h = 0;
  return TTF_SizeUTF8(f, text, &w, &h) == 0 ? w : 0;
}

void ui_kit_text_draw(struct pd_canvas *c, int x, int y, const char *text, int font, int px, uint32_t color,
                      uint32_t shadow, int align) {
  int w = ui_kit_text_width(text, font, px);
  int dx = align == 1 ? x - w / 2 : align == 2 ? x - w : x;
  if (shadow != 0xFFFFFFFFu) {
    SDL_Surface *s = text_surface(text, font, px, shadow);
    text_blit(c, s, dx + kitScale, y + kitScale);
  }
  SDL_Surface *s = text_surface(text, font, px, color);
  text_blit(c, s, dx, y);
}

void ui_kit_text_fit(struct pd_canvas *c, int x, int y, int maxw, const char *text, int font, int px, uint32_t color,
                     uint32_t shadow) {
  if (!text)
    return;
  char buf[192];
  snprintf(buf, sizeof buf, "%s", text);
  if (ui_kit_text_width(buf, font, px) > maxw) {
    size_t n = strlen(buf);
    while (n > 1 && ui_kit_text_width(buf, font, px) > maxw)
      buf[--n] = 0;
  }
  ui_kit_text_draw(c, x, y, buf, font, px, color, shadow, 0);
}

void ui_kit_dim(struct pd_canvas *c, int alpha) {
  if (!c || !c->px)
    return;
  for (int y = 0; y < c->h; y++)
    for (int x = 0; x < c->w; x++)
      ui_kit_blend(c, x, y, 0x000000, alpha);
}

void ui_kit_panel(struct pd_canvas *c, int x, int y, int w, int h, int r, uint32_t fill, uint32_t border, int alpha) {
  ui_kit_round_fill(c, x, y, w, h, r, fill, alpha);
  ui_kit_round_stroke(c, x, y, w, h, r, kitScale > 1 ? 3 : 2, border, 235);
}
