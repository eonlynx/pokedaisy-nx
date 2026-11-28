#include "pause_ui.h"

#include "companion_ui.h"
#include "pd_canvas.h"
#include "pd_core_ui.h"
#include "quick_menu.h"
#include "ui_kit.h"

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAUSE_KEY 0x00FF00FFu

enum pause_kind {
  PK_QUICK,
  PK_SAVE,
  PK_LOAD,
  PK_FF,
  PK_COMPANION,
  PK_SETTINGS,
  PK_LEAVE,
  PK_RESUME
};

struct pause_row {
  int kind;
  int quick;
  const char *label;
  const char *value;
  const char *why;
};

static bool open;
static int selected;
static int confirm; // 0 none, 1 load, 2 leave
static int confirmSel;
static struct pause_row rows[24];
static int rowCount, quickCount;
static char message[96];
static Uint32 messageUntil;

static int panelX, panelY, panelW, panelH;
static int rowH, topY, quickTop, gameTop;
static uint32_t *pixels;
static int pixelsW, pixelsH;
static SDL_Texture *texture;
static int texW, texH;

static bool dark(void) {
  const struct pd_settings *s = pd_core_settings();
  return !s || s->darkMode;
}

static uint32_t panel_fill(void) { return dark() ? 0x1D2128 : 0xFFFFFF; }
static uint32_t panel_border(void) { return dark() ? 0x3A4150 : 0xD8D4E3; }
static uint32_t text_color(void) { return dark() ? 0xE3E6EC : 0x3A3A44; }
static uint32_t muted_color(void) { return dark() ? 0x8F95A3 : 0x7C7C88; }
static uint32_t accent_color(void) { return 0xFFB238; }
static uint32_t selected_fill(void) { return dark() ? 0x3A2F1A : 0xFFF0C0; }

static bool field_action(int action) {
  return action == QUICK_PC || action == QUICK_FLY || action == QUICK_FLIGHT || action == QUICK_FLASH ||
         action == QUICK_REPEL || action == QUICK_BIKE || action == QUICK_WILD;
}

static const char *value_of(const struct pause_row *r) {
  if (r->kind == PK_FF)
    return pd_core_ff_on() ? "ON" : "OFF";
  if (r->kind == PK_LOAD && !pd_core_state_exists())
    return "NONE";
  return r->value;
}

static bool enabled_of(const struct pause_row *r) {
  if (r->kind == PK_LOAD)
    return pd_core_state_exists();
  return r->why == NULL;
}

static void build_rows(void) {
  rowCount = quickCount = 0;
  const struct quick_item *quick = NULL;
  const int n = pd_core_quick_items(&quick);
  for (int i = 0; i < n && rowCount < 16; i++) {
    if (!field_action(quick[i].action))
      continue;
    rows[rowCount++] = (struct pause_row){PK_QUICK, i, quick_label(quick[i].action),
                                          quick[i].off ? "OFF" : quick[i].lit ? "ON" : quick[i].label,
                                          quick[i].why};
  }
  quickCount = rowCount;
  rows[rowCount++] = (struct pause_row){PK_SAVE, 0, "SAVE STATE", NULL, NULL};
  rows[rowCount++] = (struct pause_row){PK_LOAD, 0, "LOAD STATE", NULL, NULL};
  rows[rowCount++] = (struct pause_row){PK_FF, 0, "FAST-FORWARD", NULL, NULL};
  rows[rowCount++] = (struct pause_row){PK_COMPANION, 0, "COMPANION", NULL, NULL};
  rows[rowCount++] = (struct pause_row){PK_SETTINGS, 0, "SETTINGS", NULL, NULL};
  rows[rowCount++] = (struct pause_row){PK_LEAVE, 0, "LEAVE GAME", NULL, NULL};
  rows[rowCount++] = (struct pause_row){PK_RESUME, 0, "RESUME", NULL, NULL};
}

static void layout(void) {
  const int u = ui_kit_scale();
  rowH = 15 * u;
  topY = 58 * u;
  const int own = rowCount - quickCount;
  const int gameLabel = 20 * u;
  const int footer = 26 * u;
  panelW = 320 * u;
  panelH = topY + quickCount * rowH + gameLabel + own * rowH + footer;
  if (panelH > ui_kit_height() - 16 * u)
    panelH = ui_kit_height() - 16 * u;
  panelX = (ui_kit_width() - panelW) / 2;
  panelY = (ui_kit_height() - panelH) / 2;
  quickTop = panelY + topY;
  gameTop = quickTop + quickCount * rowH + gameLabel;
}

static void row_rect(int i, int *x, int *y, int *w, int *h) {
  *x = panelX + 12 * ui_kit_scale();
  *w = panelW - 24 * ui_kit_scale();
  *h = rowH - 2 * ui_kit_scale();
  *y = (i < quickCount ? quickTop + i * rowH : gameTop + (i - quickCount) * rowH) - ui_kit_scale();
}

static void say(const char *text) {
  snprintf(message, sizeof message, "%s", text);
  messageUntil = SDL_GetTicks() + 3000;
}

static void close_pause(void) {
  open = false;
  confirm = 0;
}

static void activate(int i) {
  if (i < 0 || i >= rowCount)
    return;
  const struct pause_row *r = &rows[i];
  if (!enabled_of(r))
    return;
  switch (r->kind) {
  case PK_QUICK:
    pd_core_quick_activate(r->quick);
    close_pause();
    break;
  case PK_SAVE:
    say(pd_core_state_save() ? "STATE SAVED" : "STATE SAVE FAILED");
    break;
  case PK_LOAD:
    confirm = 1;
    confirmSel = 1;
    break;
  case PK_FF:
    say(pd_core_toggle_ff() ? (pd_core_ff_on() ? "FAST-FORWARD ON" : "FAST-FORWARD OFF")
                            : "FAST-FORWARD UNAVAILABLE");
    break;
  case PK_COMPANION:
    companion_ui_open(PD_TAB_PARTY);
    if (!companion_ui_active())
      pd_core_open_companion(PD_TAB_PARTY);
    close_pause();
    break;
  case PK_SETTINGS:
    companion_ui_open(PD_TAB_SETTINGS);
    if (!companion_ui_active())
      pd_core_open_companion(PD_TAB_SETTINGS);
    close_pause();
    break;
  case PK_LEAVE:
    confirm = 2;
    confirmSel = 1;
    break;
  case PK_RESUME:
    close_pause();
    break;
  }
}

static void draw_rows(struct pd_canvas *c) {
  const int u = ui_kit_scale();
  const uint32_t text = text_color(), muted = muted_color(), shadow = dark() ? 0x0B0D11 : 0xD6D6CE;
  const struct pd_game *g = pd_core_game();
  if (g && g->title)
    ui_kit_text_fit(c, panelX + 18 * u, panelY + 31 * u, panelW - 36 * u, g->title, 0, 8 * u, muted, shadow);
  if (quickCount) {
    ui_kit_text_draw(c, panelX + 18 * u, panelY + 44 * u, "QUICK ACTIONS", 0, 7 * u, accent_color(), shadow, 0);
    ui_kit_text_draw(c, panelX + 18 * u, gameTop - 15 * u, "GAME", 0, 7 * u, accent_color(), shadow, 0);
  }
  for (int i = 0; i < rowCount; i++) {
    int x, y, w, h;
    row_rect(i, &x, &y, &w, &h);
    const struct pause_row *r = &rows[i];
    const bool on = i == selected;
    const bool enabled = enabled_of(r);
    if (on)
      ui_kit_round_fill(c, x, y, w, h, 6 * u, selected_fill(), 255);
    if (on)
      ui_kit_round_fill(c, x + 3 * u, y + 3 * u, 3 * u, h - 6 * u, 2 * u, accent_color(), 255);
    ui_kit_text_fit(c, x + 12 * u, y + 3 * u, w - 110 * u, r->label, 0, 9 * u,
                    enabled ? text : muted, shadow);
    const char *v = value_of(r);
    if (v && *v) {
      const int vw = ui_kit_text_width(v, 0, 8 * u);
      ui_kit_text_draw(c, x + w - 10 * u - vw, y + 3 * u, v, 0, 8 * u,
                       enabled ? (r->kind == PK_FF ? accent_color() : muted) : muted, shadow, 0);
    }
  }
  const char *foot = message[0] && SDL_GetTicks() < messageUntil ? message : NULL;
  if (!foot && selected >= 0 && selected < rowCount && rows[selected].why)
    foot = rows[selected].why;
  ui_kit_text_fit(c, panelX + 18 * u, panelY + panelH - 19 * u, panelW - 36 * u,
                  foot ? foot : "A SELECT   B CLOSE", 0, 7 * u, foot ? muted : accent_color(), shadow);
}

static void draw_confirm(struct pd_canvas *c) {
  const int u = ui_kit_scale();
  const int w = 190 * u, h = 84 * u;
  const int x = (ui_kit_width() - w) / 2, y = (ui_kit_height() - h) / 2;
  const uint32_t text = text_color(), shadow = dark() ? 0x0B0D11 : 0xD6D6CE;
  ui_kit_round_fill(c, x, y, w, h, 10 * u, panel_fill(), 255);
  ui_kit_round_stroke(c, x, y, w, h, 10 * u, 2 * u, panel_border(), 255);
  ui_kit_text_draw(c, x + 16 * u, y + 12 * u, confirm == 1 ? "LOAD STATE?" : "LEAVE GAME?", 0, 10 * u,
                   text, shadow, 0);
  const char *opts[2] = {"YES", "CANCEL"};
  for (int i = 0; i < 2; i++) {
    const int ry = y + 42 * u + i * 16 * u;
    if (i == confirmSel)
      ui_kit_round_fill(c, x + 12 * u, ry - 2 * u, w - 24 * u, 14 * u, 4 * u, selected_fill(), 255);
    ui_kit_text_draw(c, x + 22 * u, ry, opts[i], 0, 8 * u, text, shadow, 0);
  }
}

static void draw(struct pd_canvas *c) {
  const int u = ui_kit_scale();
  layout();
  ui_kit_round_fill(c, panelX, panelY, panelW, panelH, 12 * u, panel_fill(), 255);
  ui_kit_round_stroke(c, panelX, panelY, panelW, panelH, 12 * u, 2 * u, panel_border(), 255);
  ui_kit_text_draw(c, panelX + panelW / 2, panelY + 12 * u, "PAUSED", 1, 15 * u, text_color(),
                   dark() ? 0x0B0D11 : 0xD6D6CE, 1);
  draw_rows(c);
  if (confirm)
    draw_confirm(c);
}

bool pause_ui_init(void) {
  if (!ui_kit_init())
    return false;
  static bool registered;
  if (!registered) {
    atexit(pause_ui_shutdown);
    registered = true;
  }
  return true;
}

void pause_ui_shutdown(void) {
  free(pixels);
  pixels = NULL;
  if (texture)
    SDL_DestroyTexture(texture);
  texture = NULL;
  texW = texH = 0;
  pixelsW = pixelsH = 0;
}

bool pause_ui_active(void) { return open; }

void pause_ui_open(void) {
  build_rows();
  open = true;
  selected = 0;
  confirm = 0;
  confirmSel = 1;
  message[0] = 0;
  messageUntil = 0;
}

void pause_ui_close(void) { close_pause(); }

void pause_ui_resize(int width, int height) {
  if (width <= 0 || height <= 0)
    return;
  ui_kit_resize(width, height);
}

void pause_ui_keys(int dir, bool accept, bool back) {
  if (!open)
    return;
  if (confirm) {
    if (dir)
      confirmSel = (confirmSel + 1) & 1;
    if (back) {
      confirm = 0;
      return;
    }
    if (accept) {
      if (confirmSel == 1) {
        confirm = 0;
        return;
      }
      if (confirm == 1) {
        say(pd_core_state_load() ? "STATE LOADED" : "STATE LOAD FAILED");
        confirm = 0;
      } else {
        pd_core_leave_game();
        close_pause();
      }
    }
    return;
  }
  if (dir) {
    selected += dir;
    if (selected < 0)
      selected = rowCount - 1;
    if (selected >= rowCount)
      selected = 0;
  }
  if (back) {
    close_pause();
    return;
  }
  if (accept)
    activate(selected);
}

void pause_ui_pointer(int x, int y, bool click) {
  if (!open || !click)
    return;
  const int u = ui_kit_scale();
  if (confirm) {
    const int w = 190 * u, h = 84 * u;
    const int px = (ui_kit_width() - w) / 2, py = (ui_kit_height() - h) / 2;
    for (int i = 0; i < 2; i++) {
      const int ry = py + 42 * u + i * 16 * u;
      if (x >= px + 12 * u && x < px + w - 12 * u && y >= ry - 2 * u && y < ry + 12 * u) {
        confirmSel = i;
        pause_ui_keys(0, true, false);
        return;
      }
    }
    confirm = 0;
    return;
  }
  for (int i = 0; i < rowCount; i++) {
    int rx, ry, rw, rh;
    row_rect(i, &rx, &ry, &rw, &rh);
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
      selected = i;
      activate(i);
      return;
    }
  }
  close_pause();
}

static bool ensure_texture(SDL_Renderer *renderer, int w, int h) {
  if (w <= 0 || h <= 0 || w > 1920 || h > 1080)
    return false;
  if (!pixels || pixelsW != w || pixelsH != h) {
    free(pixels);
    pixels = malloc((size_t)w * h * 4);
    if (!pixels)
      return false;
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

void pause_ui_present(SDL_Renderer *renderer, int width, int height) {
  if (!open || !renderer)
    return;
  pause_ui_resize(width, height);
  if (!ensure_texture(renderer, width, height))
    return;
  for (int i = 0; i < width * height; i++)
    pixels[i] = PAUSE_KEY & 0xFFFFFF;
  struct pd_canvas c;
  pd_canvas_init(&c, width, height, pixels);
  draw(&c);
  for (int i = 0; i < width * height; i++) {
    const uint32_t p = pixels[i] & 0xFFFFFF;
    pixels[i] = p == (PAUSE_KEY & 0xFFFFFF) ? 0 : 0xFF000000u | p;
  }
  SDL_UpdateTexture(texture, NULL, pixels, width * 4);
  SDL_RenderSetClipRect(renderer, NULL);
  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150);
  SDL_RenderFillRect(renderer, NULL);
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderCopy(renderer, texture, NULL, NULL);
}
