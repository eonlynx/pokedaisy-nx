#include "pause_ui.h"

#include "companion_ui.h"
#include "pd_core_ui.h"
#include "quick_menu.h"
#include "ui_kit.h"

#include <SDL.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
static int scrollPx;

static int panelX, panelY, panelW, panelH;
static int rowH, topY, quickTop, gameTop, contentTop, contentBottom;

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
  contentTop = panelY + topY;
  contentBottom = panelY + panelH - footer;
}

static int row_base_y(int i) {
  return i < quickCount ? quickTop + i * rowH : gameTop + (i - quickCount) * rowH;
}

static int total_height(void) {
  return (rowCount ? row_base_y(rowCount - 1) + rowH : 0) - contentTop;
}

static void clamp_scroll(void) {
  const int max = total_height() - (contentBottom - contentTop);
  if (max <= 0)
    scrollPx = 0;
  else if (scrollPx < 0)
    scrollPx = 0;
  else if (scrollPx > max)
    scrollPx = max;
}

static void ensure_selected(void) {
  if (selected < 0 || selected >= rowCount)
    return;
  const int y = row_base_y(selected) - scrollPx;
  if (y < contentTop)
    scrollPx -= contentTop - y;
  else if (y + rowH > contentBottom)
    scrollPx += y + rowH - contentBottom;
  clamp_scroll();
}

static void row_rect(int i, int *x, int *y, int *w, int *h) {
  const int u = ui_kit_scale();
  *x = panelX + 12 * u;
  *w = panelW - 24 * u;
  *h = rowH - 2 * u;
  *y = row_base_y(i) - scrollPx - u;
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

static void draw_rows(struct ui_surface *s) {
  const int u = ui_kit_scale();
  const uint32_t text = text_color(), muted = muted_color(), shadow = dark() ? 0x0B0D11 : 0xD6D6CE;
  const struct pd_game *g = pd_core_game();
  if (g && g->title)
    ui_surface_text_fit(s, panelX + 18 * u, panelY + 31 * u, panelW - 36 * u, g->title, 0, 8 * u, muted, shadow);
  const int quickLabelY = quickTop - 15 * u - scrollPx;
  const int gameLabelY = gameTop - 15 * u - scrollPx;
  if (quickLabelY >= contentTop - 2 * u && quickLabelY < contentBottom)
    ui_surface_text(s, panelX + 18 * u, quickLabelY, "QUICK ACTIONS", 0, 7 * u, accent_color(), shadow, 0);
  if (gameLabelY >= contentTop - 2 * u && gameLabelY < contentBottom)
    ui_surface_text(s, panelX + 18 * u, gameLabelY, "GAME", 0, 7 * u, accent_color(), shadow, 0);

  for (int i = 0; i < rowCount; i++) {
    int x, y, w, h;
    row_rect(i, &x, &y, &w, &h);
    if (y + h < contentTop || y > contentBottom)
      continue;
    const struct pause_row *r = &rows[i];
    const bool on = i == selected;
    const bool enabled = enabled_of(r);
    if (on) {
      ui_surface_round_fill(s, x, y, w, h, 6 * u, selected_fill(), 255);
      ui_surface_round_fill(s, x + 3 * u, y + 3 * u, 3 * u, h - 6 * u, 2 * u, accent_color(), 255);
    }
    ui_surface_text_fit(s, x + 12 * u, y + 3 * u, w - 110 * u, r->label, 0, 9 * u,
                        enabled ? text : muted, shadow);
    const char *v = value_of(r);
    if (v && *v) {
      const int vw = ui_surface_text_width(v, 0, 8 * u);
      ui_surface_text(s, x + w - 10 * u - vw, y + 3 * u, v, 0, 8 * u,
                      enabled ? (r->kind == PK_FF ? accent_color() : muted) : muted, shadow, 0);
    }
  }
  const char *foot = message[0] && SDL_GetTicks() < messageUntil ? message : NULL;
  if (!foot && selected >= 0 && selected < rowCount && rows[selected].why)
    foot = rows[selected].why;
  ui_surface_text_fit(s, panelX + 18 * u, panelY + panelH - 19 * u, panelW - 36 * u,
                      foot ? foot : "A SELECT   B CLOSE", 0, 7 * u, foot ? muted : accent_color(), shadow);
}

static void draw_confirm(struct ui_surface *s) {
  const int u = ui_kit_scale();
  const int w = 190 * u, h = 84 * u;
  const int x = (ui_kit_width() - w) / 2, y = (ui_kit_height() - h) / 2;
  const uint32_t text = text_color(), shadow = dark() ? 0x0B0D11 : 0xD6D6CE;
  ui_surface_round_fill(s, x, y, w, h, 10 * u, panel_fill(), 255);
  ui_surface_round_stroke(s, x, y, w, h, 10 * u, 2 * u, panel_border(), 255);
  ui_surface_text(s, x + 16 * u, y + 12 * u, confirm == 1 ? "LOAD STATE?" : "LEAVE GAME?", 0, 10 * u,
                  text, shadow, 0);
  const char *opts[2] = {"YES", "CANCEL"};
  for (int i = 0; i < 2; i++) {
    const int ry = y + 42 * u + i * 16 * u;
    if (i == confirmSel)
      ui_surface_round_fill(s, x + 12 * u, ry - 2 * u, w - 24 * u, 14 * u, 4 * u, selected_fill(), 255);
    ui_surface_text(s, x + 22 * u, ry, opts[i], 0, 8 * u, text, shadow, 0);
  }
}

static void draw(struct ui_surface *s) {
  const int u = ui_kit_scale();
  layout();
  clamp_scroll();
  ui_surface_round_fill(s, panelX, panelY, panelW, panelH, 12 * u, panel_fill(), 255);
  ui_surface_round_stroke(s, panelX, panelY, panelW, panelH, 12 * u, 2 * u, panel_border(), 255);
  ui_surface_text(s, panelX + panelW / 2, panelY + 12 * u, "PAUSED", 1, 15 * u, text_color(),
                  dark() ? 0x0B0D11 : 0xD6D6CE, 1);
  draw_rows(s);
  if (confirm)
    draw_confirm(s);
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

void pause_ui_shutdown(void) {}

bool pause_ui_active(void) { return open; }

void pause_ui_open(void) {
  build_rows();
  open = true;
  selected = 0;
  confirm = 0;
  confirmSel = 1;
  scrollPx = 0;
  message[0] = 0;
  messageUntil = 0;
}

void pause_ui_close(void) { close_pause(); }

void pause_ui_resize(int width, int height) {
  if (width > 0 && height > 0)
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
    ensure_selected();
  }
  if (back) {
    close_pause();
    return;
  }
  if (accept)
    activate(selected);
}

void pause_ui_drag(int dx, int dy) {
  (void)dx;
  if (!open || confirm || !dy)
    return;
  scrollPx -= dy;
  clamp_scroll();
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
    if (ry + rh < contentTop || ry > contentBottom)
      continue;
    if (x >= rx && x < rx + rw && y >= ry && y < ry + rh) {
      selected = i;
      activate(i);
      return;
    }
  }
  close_pause();
}

void pause_ui_present(SDL_Renderer *renderer, int width, int height) {
  if (!open || !renderer)
    return;
  pause_ui_resize(width, height);
  struct ui_surface *s = ui_kit_frame(width, height);
  if (!s)
    return;
  ui_surface_fill_rect(s, 0, 0, width, height, 0x000000, 150);
  draw(s);
  ui_kit_frame_present(renderer);
}
