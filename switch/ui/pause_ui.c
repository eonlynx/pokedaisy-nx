#include "pause_ui.h"

#include "companion_ui.h"
#include "pd_core_ui.h"
#include "pd_game.h"
#include "pd_snapshot.h"
#include "pd_tables.h"
#include "quick_menu.h"
#include "ui_kit.h"

#include <SDL.h>

#include <math.h>
#include <stdio.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
static int mini(int a, int b) { return a < b ? a : b; }

/* QuickMenu.kt's QuickAction order. HEAL, ROD, TURBO A and TOUCH SCREEN have
 * no Switch action yet: they stay visible with Android's blocked reason. */
struct qa {
  int action;
  const struct quick_item *core;
  const char *label;
  const char *why;
  bool off, lit;
  bool submenu;
};
static struct qa act[15];
static int actN;
static int selected;
static bool open;
static bool turboA;
static int submenu; // 0 none, 1 FLY, 2 REPEL, 3 HEAL
static int subSel;
static const char *flyRows[32];
static int flyN;
static int repelItems[3];
static const char *repelRows[3];
static int repelN;
static char message[96];
static Uint32 messageUntil;
static int hit[15][4];
static int subHit[8][4];
static int subN;
static int subFirst, subVis;
static int panelX, panelY, panelW, panelH;
static int tileW, tileH;
static int centerX, centerY, radius;

static bool dark(void) {
  const struct pd_settings *s = pd_core_settings();
  return !s || s->darkMode;
}
static uint32_t panel_fill(void) {
  const struct pd_settings *s = pd_core_settings();
  int look = s ? s->hudLook : 0;
  if (look == PD_HUD_WINDOW) return dark() ? 0x242932 : 0xFFFFFF;
  if (look == PD_HUD_WHITE_GLASS) return dark() ? 0xDFE4EC : 0xF8FAFF;
  if (look == PD_HUD_GLASS) return dark() ? 0x10141C : 0xE8ECF8;
  return dark() ? 0x1D2128 : 0xFFFFFF;
}
static uint32_t panel_line(void) { return dark() ? 0x6F6FB8 : 0x8C8CCE; }
static uint32_t text_color(void) { return dark() ? 0xE3E6EC : 0x3A3A44; }
static uint32_t muted_color(void) { return dark() ? 0x8F95A3 : 0x7C7C88; }
static uint32_t accent_color(void) { return 0xFFB238; }
static uint32_t selected_fill(void) { return dark() ? 0x3A2F1A : 0xFFF0C0; }

static const struct quick_item *find_core(const struct quick_item *q, int n, int action) {
  for (int i = 0; i < n; i++)
    if (q[i].action == action)
      return &q[i];
  return NULL;
}
static int core_index(const struct quick_item *q, int n, int action) {
  for (int i = 0; i < n; i++)
    if (q[i].action == action)
      return i;
  return -1;
}

static void add_action(int action, const char *label, const char *why) {
  if (actN >= 15)
    return;
  const struct quick_item *q = NULL;
  int n = 0;
  const struct quick_item *all = NULL;
  n = pd_core_quick_items(&all);
  q = find_core(all, n, action);
  struct qa *a = &act[actN++];
  a->action = action;
  a->core = q;
  a->label = label;
  a->why = q ? q->why : why;
  a->off = q ? q->off : false;
  a->lit = q ? q->lit : false;
  a->submenu = action == QUICK_FLY || action == QUICK_REPEL;
}

static void build_actions(void) {
  actN = 0;
  add_action(QUICK_PC, "PC", NULL);
  add_action(QUICK_HEAL, "HEAL", "HEAL is not connected on Switch yet");
  add_action(QUICK_FLY, "FLY", NULL);
  add_action(QUICK_FLIGHT, "TAKE OFF", NULL);
  add_action(QUICK_FLASH, "FLASH", NULL);
  add_action(QUICK_REPEL, "REPEL", NULL);
  add_action(QUICK_BIKE, "BIKE", NULL);
  add_action(QUICK_ROD, "ROD", "ROD is not connected on Switch yet");
  add_action(QUICK_WILD, "WILD", NULL);
  add_action(QUICK_SAVE_STATE, "SAVE STATE", NULL);
  add_action(QUICK_LOAD_STATE, "LOAD STATE", NULL);
  add_action(QUICK_FF, "FF", NULL);
  add_action(QUICK_TURBO, "TURBO A", NULL);
  add_action(QUICK_TOUCH_SCREEN, "TOUCH SCREEN", "TOUCH SCREEN needs a DS game");
  add_action(QUICK_COMPANION, "COMPANION", NULL);
  if (selected >= actN)
    selected = actN ? actN - 1 : 0;
  if (selected < 0)
    selected = 0;
}

static void layout(void) {
  const int u = ui_kit_scale();
  int W = ui_kit_width(), H = ui_kit_height();
  const struct pd_settings *s = pd_core_settings();
  bool grid = s && s->quickGrid;
  tileW = 44 * u;
  tileH = 34 * u;
  panelW = mini(W - 24 * u, 1180 * u / 2);
  panelH = mini(H - 24 * u, 620 * u / 2);
  panelX = (W - panelW) / 2;
  panelY = (H - panelH) / 2;
  centerX = W / 2;
  centerY = H / 2;
  radius = mini(W, H) * 35 / 100;
  if (grid) {
    int cols = 5, rows = 3, gap = 5 * u;
    int gw = cols * tileW + (cols - 1) * gap;
    int gh = rows * tileH + (rows - 1) * gap;
    int gx = (W - gw) / 2, gy = (H - gh) / 2;
    for (int i = 0; i < actN; i++) {
      hit[i][0] = gx + (i % cols) * (tileW + gap);
      hit[i][1] = gy + (i / cols) * (tileH + gap);
      hit[i][2] = tileW;
      hit[i][3] = tileH;
    }
  } else {
    for (int i = 0; i < actN; i++) {
      double a = -M_PI / 2.0 + 2.0 * M_PI * i / (actN ? actN : 1);
      int x = centerX + (int)(cos(a) * radius) - tileW / 2;
      int y = centerY + (int)(sin(a) * radius * 0.82) - tileH / 2;
      hit[i][0] = x;
      hit[i][1] = y;
      hit[i][2] = tileW;
      hit[i][3] = tileH;
    }
  }
}

static void draw_tile(struct ui_surface *s, int i, bool on) {
  const int u = ui_kit_scale();
  const struct qa *a = &act[i];
  int x = hit[i][0], y = hit[i][1], w = hit[i][2], h = hit[i][3];
  ui_surface_round_fill(s, x, y, w, h, 5 * u, on ? selected_fill() : panel_fill(), 235);
  ui_surface_round_stroke(s, x, y, w, h, 5 * u, on ? 3 * u : u, on ? accent_color() : panel_line(), 255);
  uint32_t col = a->why ? muted_color() : a->off ? muted_color() : text_color();
  const char *label = a->label;
  if (a->action == QUICK_BIKE && a->core && a->core->label)
    label = a->core->label;
  ui_surface_text_fit(s, x + 5 * u, y + 6 * u, w - 10 * u, label, 0, 9 * u, col, dark() ? 0x0B0D11 : 0xD6D6CE);
  if (a->off) {
    ui_surface_text(s, x + w - 5 * u, y + h - 10 * u, "OFF", 0, 7 * u, accent_color(), 0x000000, 2);
  }
  if (a->lit) {
    ui_surface_text(s, x + w - 5 * u, y + h - 10 * u, "ON", 0, 7 * u, accent_color(), 0x000000, 2);
  }
}

static void draw_submenu(struct ui_surface *s) {
  const int u = ui_kit_scale();
  static const char *const healRows[2] = {"HEAL YOUR PARTY", "CANCEL"};
  const char *const *rows = submenu == 1 ? flyRows : submenu == 2 ? repelRows : healRows;
  subN = submenu == 1 ? flyN : submenu == 2 ? repelN : 2;
  if (subN <= 0)
    return;
  subVis = subN > 8 ? 8 : subN;
  subFirst = subSel - subVis / 2;
  if (subFirst < 0)
    subFirst = 0;
  if (subFirst > subN - subVis)
    subFirst = subN - subVis;
  int w = 420 * u, h = (subVis * 20 + 36) * u;
  int x = (ui_kit_width() - w) / 2, y = (ui_kit_height() - h) / 2;
  ui_surface_round_fill(s, x, y, w, h, 8 * u, panel_fill(), 250);
  ui_surface_round_stroke(s, x, y, w, h, 8 * u, 2 * u, panel_line(), 255);
  const char *title = submenu == 1 ? "FLY" : submenu == 2 ? "REPEL" : "HEAL";
  ui_surface_text(s, x + w / 2, y + 7 * u, title, 0, 11 * u, text_color(), dark() ? 0x0B0D11 : 0xD6D6CE, 1);
  for (int i = 0; i < subVis; i++) {
    int row = subFirst + i;
    int ry = y + 26 * u + i * 20 * u;
    if (row == subSel)
      ui_surface_round_fill(s, x + 8 * u, ry - 2 * u, w - 16 * u, 17 * u, 3 * u, selected_fill(), 255);
    ui_surface_text(s, x + 16 * u, ry, rows[row], 0, 9 * u, row == subSel ? accent_color() : text_color(),
                    dark() ? 0x0B0D11 : 0xD6D6CE, 0);
    subHit[i][0] = x + 8 * u;
    subHit[i][1] = ry - 2 * u;
    subHit[i][2] = w - 16 * u;
    subHit[i][3] = 17 * u;
  }
}

static void draw(struct ui_surface *s) {
  const int u = ui_kit_scale();
  layout();
  const struct pd_settings *sst = pd_core_settings();
  const struct qa *cur = selected >= 0 && selected < actN ? &act[selected] : NULL;
  if (!sst || !sst->quickGrid) {
    int cx = centerX, cy = centerY;
    int dx = cx - ui_kit_width() / 2, dy = cy - ui_kit_height() / 2;
    (void)dx;
    (void)dy;
  } else {
    (void)u;
  }
  for (int i = 0; i < actN; i++)
    draw_tile(s, i, i == selected);
  // The hint in the middle / below the grid.
  if (cur) {
    int hw = mini(panelW - 20 * u, 360 * u);
    int hh = cur->why ? 42 * u : 26 * u;
    int hx = (ui_kit_width() - hw) / 2;
    int hy = (ui_kit_height() / 2) - hh / 2 + (sst && sst->quickGrid ? 210 * u / 2 : 0);
    if (sst && sst->quickGrid)
      hy = mini(ui_kit_height() - hh - 16 * u, (ui_kit_height() + 3 * (tileH + 5 * u)) / 2);
    ui_surface_round_fill(s, hx, hy, hw, hh, 5 * u, panel_fill(), 242);
    ui_surface_round_stroke(s, hx, hy, hw, hh, 5 * u, u, panel_line(), 255);
    ui_surface_text(s, hx + hw / 2, hy + 5 * u, cur->label, 0, 10 * u, text_color(),
                    dark() ? 0x0B0D11 : 0xD6D6CE, 1);
    if (cur->why)
      ui_surface_text_fit(s, hx + 8 * u, hy + 20 * u, hw - 16 * u, cur->why, 0, 7 * u, muted_color(),
                          dark() ? 0x0B0D11 : 0xD6D6CE);
  }
  const char *foot = message[0] && SDL_GetTicks() < messageUntil ? message : NULL;
  ui_surface_text(s, ui_kit_width() / 2, ui_kit_height() - 16 * u,
                  foot ? foot : "A USE   B CLOSE   TOUCH A TILE",
                  0, 7 * u, foot ? muted_color() : accent_color(), dark() ? 0x0B0D11 : 0xD6D6CE, 1);
  if (submenu)
    draw_submenu(s);
}

static void say(const char *text) {
  snprintf(message, sizeof message, "%s", text);
  messageUntil = SDL_GetTicks() + 2500;
}

static void close_menu(void) {
  open = false;
  submenu = 0;
}

static void activate(int i) {
  if (i < 0 || i >= actN)
    return;
  struct qa *a = &act[i];
  if (a->why) {
    say(a->why);
    return;
  }
  if (a->action == QUICK_FLY) {
    const char *why = NULL;
    flyN = pd_core_fly_places(flyRows, 32, &why);
    if (flyN <= 0) {
      say(why ? why : "No places to FLY to yet");
      return;
    }
    submenu = 1;
    subSel = 0;
    return;
  }
  if (a->action == QUICK_REPEL) {
    const char *why = NULL;
    repelN = pd_core_repel_items(repelItems, repelRows, 3, &why);
    if (repelN <= 0) {
      say(why ? why : "No REPEL in your bag");
      return;
    }
    submenu = 2;
    subSel = repelN - 1;
    return;
  }
  if (a->action == QUICK_HEAL) {
    submenu = 3;
    subSel = 0;
    return;
  }
  if (a->action == QUICK_TURBO) {
    turboA = !turboA;
    say(turboA ? "TURBO A ON" : "TURBO A OFF");
    return;
  }
  if (a->action == QUICK_TOUCH_SCREEN) {
    say(a->label);
    return;
  }
  if (a->action == QUICK_COMPANION) {
    companion_ui_open(PD_TAB_PARTY);
    if (!companion_ui_active())
      pd_core_open_companion(PD_TAB_PARTY);
    close_menu();
    return;
  }
  int n = 0;
  const struct quick_item *all = NULL;
  n = pd_core_quick_items(&all);
  int ci = core_index(all, n, a->action);
  if (ci >= 0) {
    pd_core_quick_activate(ci);
    close_menu();
  } else
    say(a->why ? a->why : "That action is not available now");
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
bool pause_ui_turbo(void) { return turboA; }

void pause_ui_open(void) {
  build_actions();
  open = true;
  selected = 0;
  submenu = 0;
  subSel = 0;
  message[0] = 0;
  messageUntil = 0;
}
void pause_ui_close(void) { close_menu(); }
void pause_ui_resize(int width, int height) {
  if (width > 0 && height > 0)
    ui_kit_resize(width, height);
}

void pause_ui_keys(int dir, bool accept, bool back) {
  if (!open)
    return;
  if (submenu) {
    if (back) {
      submenu = 0;
      return;
    }
    if (dir) {
      subSel = (subSel + dir + subN) % subN;
      return;
    }
    if (accept) {
      if (submenu == 3) {
        if (subSel == 0)
          say("HEAL is not connected on Switch yet");
        else
          submenu = 0;
      } else if (submenu == 2) {
        if (subSel >= 0 && subSel < repelN) {
          say(pd_core_repel_use(repelItems[subSel]));
          close_menu();
        }
      } else {
        if (pd_core_fly_to(subSel)) {
          say("Flying...");
          close_menu();
        } else {
          say("That place can't be flown to now");
        }
      }
      if (submenu == 3)
        submenu = 0;
    }
    return;
  }
  if (dir) {
    selected = (selected + dir + actN) % actN;
    return;
  }
  if (back) {
    close_menu();
    return;
  }
  if (accept)
    activate(selected);
}

void pause_ui_drag(int dx, int dy) { (void)dx; (void)dy; }

void pause_ui_pointer(int x, int y, bool click) {
  if (!open || !click)
    return;
  if (submenu) {
    for (int i = 0; i < subVis; i++)
      if (x >= subHit[i][0] && x < subHit[i][0] + subHit[i][2] && y >= subHit[i][1] &&
          y < subHit[i][1] + subHit[i][3]) {
        subSel = subFirst + i;
        pause_ui_keys(0, true, false);
        return;
      }
    submenu = 0;
    return;
  }
  for (int i = 0; i < actN; i++)
    if (x >= hit[i][0] && x < hit[i][0] + hit[i][2] && y >= hit[i][1] && y < hit[i][1] + hit[i][3]) {
      selected = i;
      activate(i);
      return;
    }
  close_menu();
}

void pause_ui_present(SDL_Renderer *renderer, int width, int height) {
  if (!open || !renderer)
    return;
  pause_ui_resize(width, height);
  struct ui_surface *s = ui_kit_frame(width, height);
  if (!s)
    return;
  ui_surface_fill_rect(s, 0, 0, width, height, 0x000000, 0x55);
  draw(s);
  ui_kit_frame_present(renderer);
}
