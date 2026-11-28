#include "companion_ui.h"

#include "companion_party.h"
#include "companion_settings.h"
#include "pd_canvas.h"
#include "pd_core_ui.h"
#include "pd_ui.h"
#include "ui_kit.h"

#include <SDL.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COMPANION_KEY 0x00FF00FFu

enum { TAB_PARTY, TAB_SETTINGS, TAB_COUNT };

static bool open;
static int tab;
static int W, H;
static int wx, wy, ww, wh;
static int contentX, contentY, contentW, contentH;
static int tabX[TAB_COUNT], tabY, tabW[TAB_COUNT], tabH;
static int closeX, closeY, closeS;
static int lhX, lhY, lhW, rhX, rhY, rhW;

static uint32_t *pixels, *layer;
static int pixelsW, pixelsH;
static SDL_Texture *texture;
static int texW, texH;

static bool dark(void) {
  const struct pd_settings *s = pd_core_settings();
  return !s || s->darkMode;
}
static uint32_t c_frame(void) { return dark() ? 0x465061 : 0x3860A8; }
static uint32_t c_gold(void) { return dark() ? 0xB08A38 : 0xF8D060; }
static uint32_t c_fill(void) { return dark() ? 0x1D2128 : 0xF8F8F0; }
static uint32_t c_panel(void) { return dark() ? 0x242932 : 0xFFFFFF; }
static uint32_t c_panel_alt(void) { return dark() ? 0x2D333E : 0xE0DFDF; }
static uint32_t c_text(void) { return dark() ? 0xE3E6EC : 0x404850; }
static uint32_t c_muted(void) { return dark() ? 0x8F95A3 : 0x8890A0; }
static uint32_t c_shadow(void) { return dark() ? 0x0B0D11 : 0xD6D6CE; }
static uint32_t c_accent(void) { return dark() ? 0xFF6A5C : 0xCB0707; }
static uint32_t c_selected(void) { return dark() ? 0x353C49 : 0xFFFFFF; }

static void window_geometry(void) {
  const int u = ui_kit_scale();
  W = ui_kit_width();
  H = ui_kit_height();
  int h = (int)(H * 0.88f + 0.5f);
  const int maxh = 480 * u;
  if (h > maxh)
    h = maxh;
  float aspect = (float)W / (float)H * 0.78f;
  if (aspect < 1240.0f / 1080.0f)
    aspect = 1240.0f / 1080.0f;
  if (aspect > 1.4f)
    aspect = 1.4f;
  int w = (int)(W * 0.94f + 0.5f);
  const int byAspect = (int)(h * aspect + 0.5f);
  if (w > byAspect)
    w = byAspect;
  ww = w;
  wh = h;
  wx = (W - ww) / 2;
  wy = (H - wh) / 2;
  contentX = wx + 14 * u;
  contentY = wy + 54 * u;
  contentW = ww - 28 * u;
  contentH = wh - 66 * u;
  tabY = wy + 12 * u;
  tabH = 28 * u;
  lhW = 18 * u;
  lhY = tabY + (tabH - lhW) / 2;
  lhX = wx + 12 * u;
  closeS = 24 * u;
  closeX = wx + ww - closeS - 10 * u;
  closeY = wy + 10 * u;
  rhW = 18 * u;
  rhX = closeX - rhW - 10 * u;
  rhY = lhY;
  int x = lhX + lhW + 10 * u;
  for (int i = 0; i < TAB_COUNT; i++) {
    tabX[i] = x;
    tabW[i] = i == TAB_PARTY ? 110 * u : 40 * u;
    x += tabW[i] + 6 * u;
  }
}

static void gear(struct pd_canvas *c, int cx, int cy, int r, uint32_t col) {
  const int u = ui_kit_scale();
  ui_kit_stroke_circle(c, cx, cy, r, 2 * u, col, 255);
  ui_kit_fill_circle(c, cx, cy, r / 3, col, 255);
  for (int i = 0; i < 8; i++) {
    const float a = (float)i * 3.14159265f / 4.0f;
    ui_kit_line(c, cx + (int)(cosf(a) * (r - u)), cy + (int)(sinf(a) * (r - u)),
                cx + (int)(cosf(a) * (r + 2 * u)), cy + (int)(sinf(a) * (r + 2 * u)), 2 * u, col, 255);
  }
}

static void tab_chip(struct pd_canvas *c, int i) {
  const int u = ui_kit_scale();
  const bool on = i == tab;
  const int x = tabX[i], y = tabY, w = tabW[i], h = tabH;
  ui_kit_round_fill(c, x, y, w, h, 4 * u, on ? c_panel() : c_panel_alt(), 255);
  ui_kit_round_stroke(c, x, y, w, h, 4 * u, 2 * u, on ? c_accent() : c_frame(), 255);
  if (i == TAB_SETTINGS) {
    gear(c, x + w / 2, y + h / 2, 7 * u, on ? c_accent() : c_text());
  } else {
    ui_kit_text_draw(c, x + w / 2, y + (h - 10 * u) / 2, "PARTY", 0, 10 * u,
                     on ? c_accent() : c_text(), c_shadow(), 1);
  }
}

static void hint_chip(struct pd_canvas *c, int x, int y, int w, const char *label) {
  const int u = ui_kit_scale();
  ui_kit_round_fill(c, x, y, w, w, w / 2, c_panel_alt(), 255);
  ui_kit_round_stroke(c, x, y, w, w, w / 2, 1 * u, c_frame(), 255);
  ui_kit_text_draw(c, x + w / 2, y + (w - 9 * u) / 2, label, 0, 9 * u, c_text(), c_shadow(), 1);
}

static void close_button(struct pd_canvas *c) {
  const int u = ui_kit_scale();
  ui_kit_round_fill(c, closeX, closeY, closeS, closeS, 4 * u, c_panel(), 255);
  ui_kit_round_stroke(c, closeX, closeY, closeS, closeS, 4 * u, 2 * u, c_frame(), 255);
  const int in = 7 * u;
  ui_kit_line(c, closeX + in, closeY + in, closeX + closeS - in, closeY + closeS - in, 2 * u, c_text(), 255);
  ui_kit_line(c, closeX + closeS - in, closeY + in, closeX + in, closeY + closeS - in, 2 * u, c_text(), 255);
}

static void draw_shell(struct pd_canvas *c) {
  const int u = ui_kit_scale();
  window_geometry();
  ui_kit_round_fill(c, wx + 3 * u, wy + 4 * u, ww, wh, 5 * u, dark() ? 0x050608 : 0x30343C, 255);
  ui_kit_round_fill(c, wx, wy, ww, wh, 5 * u, c_fill(), 255);
  ui_kit_round_stroke(c, wx, wy, ww, wh, 5 * u, 3 * u, c_frame(), 255);
  ui_kit_round_stroke(c, wx + 3 * u, wy + 3 * u, ww - 6 * u, wh - 6 * u, 4 * u, 1 * u, c_gold(), 255);
  hint_chip(c, lhX, lhY, lhW, "L");
  hint_chip(c, rhX, rhY, rhW, "R");
  for (int i = 0; i < TAB_COUNT; i++)
    tab_chip(c, i);
  close_button(c);
  if (tab == TAB_PARTY)
    companion_party_draw(c, contentX, contentY, contentW, contentH);
  else
    companion_settings_draw(c, contentX, contentY, contentW, contentH);
}

static void switch_tab(int t) {
  if (t < 0)
    t = TAB_COUNT - 1;
  if (t >= TAB_COUNT)
    t = 0;
  if (t == tab)
    return;
  tab = t;
  struct pd_ui *ui = pd_core_ui();
  if (ui)
    pd_ui_set_tab(ui, tab == TAB_PARTY ? PD_TAB_PARTY : PD_TAB_SETTINGS);
  if (tab == TAB_PARTY)
    companion_party_open();
  else
    companion_settings_open();
}

bool companion_ui_init(void) {
  if (!ui_kit_init())
    return false;
  static bool registered;
  if (!registered) {
    atexit(companion_ui_shutdown);
    registered = true;
  }
  fprintf(stderr, "[companion] native UI ready\n");
  return true;
}

void companion_ui_shutdown(void) {
  free(pixels);
  free(layer);
  pixels = layer = NULL;
  pixelsW = pixelsH = 0;
  if (texture)
    SDL_DestroyTexture(texture);
  texture = NULL;
  texW = texH = 0;
  open = false;
}

bool companion_ui_active(void) { return open; }

void companion_ui_open(int t) {
  if (!ui_kit_active() && !companion_ui_init())
    return;
  tab = t == PD_TAB_SETTINGS ? TAB_SETTINGS : TAB_PARTY;
  open = true;
  pd_core_native_overlay(true);
  struct pd_ui *ui = pd_core_ui();
  if (ui)
    pd_ui_set_tab(ui, tab == TAB_PARTY ? PD_TAB_PARTY : PD_TAB_SETTINGS);
  if (tab == TAB_PARTY) {
    companion_party_close();
    companion_party_open();
  } else
    companion_settings_open();
  fprintf(stderr, "[companion] open %s\n", tab == TAB_PARTY ? "PARTY" : "SETTINGS");
}

void companion_ui_close(void) {
  if (!open)
    return;
  open = false;
  companion_party_close();
  companion_settings_close();
  pd_core_native_overlay(false);
  fprintf(stderr, "[companion] closed\n");
}

void companion_ui_resize(int width, int height) {
  if (width > 0 && height > 0)
    ui_kit_resize(width, height);
}

void companion_ui_keys(int dx, int dy, bool accept, bool back, bool prev, bool next) {
  if (!open)
    return;
  if (prev || next) {
    switch_tab(tab + (next ? 1 : -1));
    return;
  }
  const bool used = tab == TAB_PARTY ? companion_party_keys(dx, dy, accept, back)
                                     : companion_settings_keys(dx, dy, accept, back);
  if (back && !used)
    companion_ui_close();
}

void companion_ui_pointer(int x, int y, bool click) {
  if (!open || !click)
    return;
  window_geometry();
  if (x < wx || y < wy || x >= wx + ww || y >= wy + wh) {
    companion_ui_close();
    return;
  }
  if (x >= closeX && x < closeX + closeS && y >= closeY && y < closeY + closeS) {
    companion_ui_close();
    return;
  }
  for (int i = 0; i < TAB_COUNT; i++)
    if (x >= tabX[i] && x < tabX[i] + tabW[i] && y >= tabY && y < tabY + tabH) {
      switch_tab(i);
      return;
    }
  if (tab == TAB_PARTY)
    companion_party_pointer(x, y, true);
  else
    companion_settings_pointer(x, y, true);
}

static bool ensure_texture(SDL_Renderer *renderer, int w, int h) {
  if (w <= 0 || h <= 0 || w > 1920 || h > 1080)
    return false;
  if (!pixels || pixelsW != w || pixelsH != h) {
    free(pixels);
    free(layer);
    pixels = malloc((size_t)w * h * 4);
    layer = malloc((size_t)w * h * 4);
    if (!pixels || !layer) {
      free(pixels);
      free(layer);
      pixels = layer = NULL;
      pixelsW = pixelsH = 0;
      return false;
    }
    pixelsW = w;
    pixelsH = h;
  }
  if (!texture || texW != w || texH != h) {
    if (texture)
      SDL_DestroyTexture(texture);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
    if (!texture)
      return false;
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    texW = w;
    texH = h;
  }
  return true;
}

void companion_ui_present(SDL_Renderer *renderer, int width, int height) {
  if (!open || !renderer)
    return;
  companion_ui_resize(width, height);
  if (!ensure_texture(renderer, width, height))
    return;
  for (int i = 0; i < width * height; i++) {
    pixels[i] = 0x8C000000u; // SidePanel.kt's WINDOW_SCRIM
    layer[i] = COMPANION_KEY;
  }
  struct pd_canvas c;
  pd_canvas_init(&c, width, height, layer);
  draw_shell(&c);
  for (int i = 0; i < width * height; i++) {
    const uint32_t p = layer[i] & 0xFFFFFFu;
    if (p != (COMPANION_KEY & 0xFFFFFFu))
      pixels[i] = 0xFF000000u | p;
  }
  SDL_UpdateTexture(texture, NULL, pixels, width * 4);
  SDL_RenderSetClipRect(renderer, NULL);
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  SDL_RenderCopy(renderer, texture, NULL, NULL);
}
