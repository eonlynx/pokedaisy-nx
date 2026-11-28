#include "companion_ui.h"

#include "companion_party.h"
#include "companion_settings.h"
#include "pd_canvas.h"
#include "pd_core_ui.h"
#include "pd_game.h"
#include "pd_snapshot.h"
#include "pd_ui.h"
#include "ui_kit.h"

#include <SDL.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The Android Companion's ten tabs, in CompanionScreen's order. SETTINGS is
 * the gear beside the bar; BATTLE joins the front only while a battle runs. */
enum {
  TAB_PARTY = PD_TAB_PARTY,
  TAB_DEX = PD_TAB_DEX,
  TAB_MAP = PD_TAB_MAP,
  TAB_ITEMS = PD_TAB_BAG,
  TAB_BOXES = PD_TAB_BOXES,
  TAB_GUIDE = PD_TAB_GUIDE,
  TAB_NUZLOCKE = PD_TAB_NUZLOCKE,
  TAB_CARD = PD_TAB_CARD,
  TAB_STATES = PD_TAB_STATES,
  TAB_ACHIEVEMENTS = PD_TAB_ACHIEVEMENTS,
  TAB_COUNT_REAL = 10,
  TAB_SETTINGS = 100,
};
static const int TAB_ORDER[TAB_COUNT_REAL] = {TAB_PARTY, TAB_DEX, TAB_MAP, TAB_ITEMS, TAB_BOXES,
                                              TAB_GUIDE, TAB_NUZLOCKE, TAB_CARD, TAB_STATES, TAB_ACHIEVEMENTS};
static const char *const TAB_LABEL[TAB_COUNT_REAL] = {"PARTY", "DEX", "MAP", "ITEMS", "BOXES",
                                                      "GUIDE", "NUZ", "CARD", "STATES", "CHEEVOS"};
static const char *const TAB_LONG[TAB_COUNT_REAL] = {"PARTY", "POKEDEX", "MAP", "ITEMS", "BOXES",
                                                     "GUIDE", "NUZLOCKE", "CARD", "STATES", "ACHIEVEMENTS"};

static bool open;
static int tab;
static int W, H;
static int wx, wy, ww, wh;
static int contentX, contentY, contentW, contentH;
static int tabX[8], tabY, tabW[8], tabH, tabCount;
static int moreX, moreY, moreW, moreH;
static int gearX, gearY, gearS;
static int closeX, closeY, closeS;
static int lhX, lhY, lhW, rhX, rhY, rhW;
static bool moreOpen;
static int moreSel;
static int moreHit[12][4], moreHitTab[12], moreN;
static int barTabs[6], barN;
static bool battleOn;
static uint32_t pdPx[PD_UI_WIDTH * PD_UI_HEIGHT];
static struct pd_canvas pdCanvas;
static bool pdReady;
static int lastPointerX = -1, lastPointerY = -1;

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

static int tab_label_index(int t) {
  for (int i = 0; i < TAB_COUNT_REAL; i++)
    if (TAB_ORDER[i] == t)
      return i;
  return -1;
}
static const char *tab_label(int t) {
  int i = tab_label_index(t);
  return i >= 0 ? TAB_LABEL[i] : (t == PD_TAB_BATTLE ? "BATTLE" : "SETTINGS");
}
static const char *tab_long(int t) {
  int i = tab_label_index(t);
  return i >= 0 ? TAB_LONG[i] : (t == PD_TAB_BATTLE ? "BATTLE" : "SETTINGS");
}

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
  gearS = 24 * u;
  gearX = rhX - gearS - 8 * u;
  gearY = wy + 10 * u;
  moreH = tabH;
  moreY = tabY;
  moreW = 54 * u;
  moreX = gearX - moreW - 8 * u;
}

static void build_bar(void) {
  const struct pd_settings *s = pd_core_settings();
  const struct pd_snapshot *q = pd_core_snapshot();
  battleOn = q && q->inBattle;
  barN = 0;
  if (battleOn)
    barTabs[barN++] = PD_TAB_BATTLE;
  int bits = s && s->tabBar ? s->tabBar : PD_TAB_BAR_DEFAULT;
  for (int i = 0; i < TAB_COUNT_REAL && barN < 5; i++)
    if ((bits >> TAB_ORDER[i]) & 1)
      barTabs[barN++] = TAB_ORDER[i];
  int cur = tab;
  if (cur != TAB_SETTINGS && cur != PD_TAB_BATTLE && tab_label_index(cur) >= 0 && barN < 5) {
    bool have = false;
    for (int i = 0; i < barN; i++)
      if (barTabs[i] == cur)
        have = true;
    if (!have)
      barTabs[barN++] = cur;
  }
  bool hasMore = false;
  for (int i = 0; i < TAB_COUNT_REAL; i++) {
    bool in = false;
    for (int j = 0; j < barN; j++)
      if (barTabs[j] == TAB_ORDER[i])
        in = true;
    if (!in)
      hasMore = true;
  }
  if (!hasMore)
    moreW = 0;
  else if (moreW == 0)
    moreW = 54 * ui_kit_scale();
  const int u = ui_kit_scale();
  int x = lhX + lhW + 10 * u;
  int avail = moreW ? moreX : gearX;
  avail -= x + 6 * u;
  int bw = barN ? (avail - (barN - 1) * 5 * u) / barN : 0;
  if (bw > 102 * u)
    bw = 102 * u;
  if (bw < 38 * u)
    bw = 38 * u;
  for (int i = 0; i < barN; i++) {
    tabX[i] = x;
    tabW[i] = bw;
    x += bw + 5 * u;
  }
  tabCount = barN;
}

static void gear(struct ui_surface *c, int cx, int cy, int r, uint32_t col) {
  const int u = ui_kit_scale();
  ui_surface_stroke_circle(c, cx, cy, r, 2 * u, col, 255);
  ui_surface_fill_circle(c, cx, cy, r / 3, col, 255);
  for (int i = 0; i < 8; i++) {
    const float a = (float)i * 3.14159265f / 4.0f;
    ui_surface_line(c, cx + (int)(cosf(a) * (r - u)), cy + (int)(sinf(a) * (r - u)),
                    cx + (int)(cosf(a) * (r + 2 * u)), cy + (int)(sinf(a) * (r + 2 * u)), 2 * u, col, 255);
  }
}

static void tab_chip(struct ui_surface *c, int i) {
  const int u = ui_kit_scale();
  const int t = barTabs[i];
  const bool on = t == tab;
  const int x = tabX[i], y = tabY, w = tabW[i], h = tabH;
  ui_surface_round_fill(c, x, y, w, h, 4 * u, on ? c_panel() : c_panel_alt(), 255);
  ui_surface_round_stroke(c, x, y, w, h, 4 * u, 2 * u, on ? c_accent() : c_frame(), 255);
  ui_surface_text_fit(c, x + 4 * u, y + (h - 9 * u) / 2, w - 8 * u, tab_label(t), 0, 9 * u,
                      on ? c_accent() : c_text(), c_shadow());
}
static void more_chip(struct ui_surface *c) {
  const int u = ui_kit_scale();
  if (!moreW)
    return;
  ui_surface_round_fill(c, moreX, moreY, moreW, moreH, 4 * u, c_panel_alt(), 255);
  ui_surface_round_stroke(c, moreX, moreY, moreW, moreH, 4 * u, 2 * u, c_frame(), 255);
  ui_surface_text(c, moreX + moreW / 2, moreY + (moreH - 9 * u) / 2, "MORE", 0, 9 * u, c_text(), c_shadow(), 1);
}
static void hint_chip(struct ui_surface *c, int x, int y, int w, const char *label) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(c, x, y, w, w, w / 2, c_panel_alt(), 255);
  ui_surface_round_stroke(c, x, y, w, w, w / 2, 1 * u, c_frame(), 255);
  ui_surface_text(c, x + w / 2, y + (w - 9 * u) / 2, label, 0, 9 * u, c_text(), c_shadow(), 1);
}
static void close_button(struct ui_surface *c) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(c, closeX, closeY, closeS, closeS, 4 * u, c_panel(), 255);
  ui_surface_round_stroke(c, closeX, closeY, closeS, closeS, 4 * u, 2 * u, c_frame(), 255);
  const int in = 7 * u;
  ui_surface_line(c, closeX + in, closeY + in, closeX + closeS - in, closeY + closeS - in, 2 * u, c_text(), 255);
  ui_surface_line(c, closeX + closeS - in, closeY + in, closeX + in, closeY + closeS - in, 2 * u, c_text(), 255);
}

static void pd_init(void) {
  if (!pdReady) {
    pd_canvas_init(&pdCanvas, PD_UI_WIDTH, PD_UI_HEIGHT, pdPx);
    pdReady = true;
  }
}

static void pd_handle_action(void) {
  struct pd_ui *ui = pd_core_ui();
  if (!ui)
    return;
  switch (pd_ui_take_action(ui)) {
  case PD_ACTION_SETTINGS_CHANGED: pd_core_settings_apply(); break;
  case PD_ACTION_SAVE_STATE: pd_core_state_save(); break;
  case PD_ACTION_LOAD_STATE: pd_core_state_load(); break;
  case PD_ACTION_LEAVE_GAME: pd_core_leave_game(); companion_ui_close(); break;
  case PD_ACTION_PARTY_SWAP: pd_core_party_swap(ui->switchFrom, ui->switchTo); break;
  default: break;
  }
}

static void draw_pd_tab(struct ui_surface *c) {
  const int u = ui_kit_scale();
  pd_init();
  struct pd_ui *ui = pd_core_ui();
  const struct pd_game *g = pd_core_game();
  const struct pd_snapshot *q = pd_core_snapshot();
  if (!ui || !g || !q || !q->valid) {
    ui_surface_round_fill(c, contentX, contentY, contentW, contentH, 4 * u, c_panel(), 255);
    ui_surface_text(c, contentX + contentW / 2, contentY + contentH / 2, "START A GAME TO USE THE COMPANION",
                    0, 11 * u, c_muted(), c_shadow(), 1);
    return;
  }
  enum pd_tab target = (enum pd_tab)tab;
  if (tab == PD_TAB_BATTLE)
    target = PD_TAB_BATTLE;
  if (ui->tab != target)
    pd_ui_set_tab(ui, target);
  ui->keyFocus = true;
  pd_ui_draw(ui, &pdCanvas, g, q, pd_core_host_info());
  /* pd_ui's own tab bar is at the bottom; the Android bar is in the shell. */
  int srcH = PD_UI_HEIGHT - 30;
  if (srcH > PD_UI_HEIGHT)
    srcH = PD_UI_HEIGHT;
  for (int y = 0; y < contentH; y++) {
    int sy = y * srcH / (contentH > 0 ? contentH : 1);
    if (sy >= srcH) sy = srcH - 1;
    for (int x = 0; x < contentW; x++) {
      int sx = x * PD_UI_WIDTH / (contentW > 0 ? contentW : 1);
      if (sx >= PD_UI_WIDTH) sx = PD_UI_WIDTH - 1;
      c->px[(contentY + y) * c->w + contentX + x] = 0xFF000000u | (pdPx[sy * PD_UI_WIDTH + sx] & 0xFFFFFF);
    }
  }
  pd_handle_action();
}

static void draw_achievements_empty(struct ui_surface *c) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(c, contentX, contentY, contentW, contentH, 4 * u, c_panel(), 255);
  ui_surface_text(c, contentX + contentW / 2, contentY + contentH / 2 - 10 * u,
                  "RETROACHIEVEMENTS", 0, 12 * u, c_text(), c_shadow(), 1);
  ui_surface_text(c, contentX + contentW / 2, contentY + contentH / 2 + 8 * u,
                  "NOT CONNECTED ON SWITCH YET", 0, 9 * u, c_muted(), c_shadow(), 1);
}

static void draw_more(struct ui_surface *c) {
  if (!moreOpen)
    return;
  const int u = ui_kit_scale();
  int cols = 2, rows = 5;
  int w = contentW * 2 / 3, h = rows * 32 * u + 40 * u;
  int x = contentX + (contentW - w) / 2, y = contentY + (contentH - h) / 2;
  ui_surface_round_fill(c, x + 3 * u, y + 4 * u, w, h, 6 * u, 0x000000, 255);
  ui_surface_round_fill(c, x, y, w, h, 6 * u, c_panel(), 255);
  ui_surface_round_stroke(c, x, y, w, h, 6 * u, 2 * u, c_frame(), 255);
  ui_surface_text(c, x + 14 * u, y + 10 * u, "MORE", 1, 13 * u, c_text(), c_shadow(), 0);
  moreN = 0;
  for (int i = 0; i < TAB_COUNT_REAL; i++) {
    int cx = x + 14 * u + (i % cols) * (w / 2 - 16 * u);
    int cy = y + 36 * u + (i / cols) * 30 * u;
    bool on = i == moreSel;
    if (on)
      ui_surface_round_fill(c, cx - 4 * u, cy - 3 * u, w / 2 - 8 * u, 26 * u, 3 * u, c_selected(), 255);
    ui_surface_text(c, cx, cy, TAB_LONG[i], 0, 9 * u, on ? c_accent() : c_text(), c_shadow(), 0);
    moreHit[moreN][0] = cx - 4 * u;
    moreHit[moreN][1] = cy - 3 * u;
    moreHit[moreN][2] = w / 2 - 8 * u;
    moreHit[moreN][3] = 26 * u;
    moreHitTab[moreN++] = TAB_ORDER[i];
  }
  (void)rows;
}

static void draw_shell(struct ui_surface *c) {
  const int u = ui_kit_scale();
  window_geometry();
  build_bar();
  ui_surface_round_fill(c, wx + 3 * u, wy + 4 * u, ww, wh, 5 * u, dark() ? 0x050608 : 0x30343C, 255);
  ui_surface_round_fill(c, wx, wy, ww, wh, 5 * u, c_fill(), 255);
  ui_surface_round_stroke(c, wx, wy, ww, wh, 5 * u, 3 * u, c_frame(), 255);
  ui_surface_round_stroke(c, wx + 3 * u, wy + 3 * u, ww - 6 * u, wh - 6 * u, 4 * u, 1 * u, c_gold(), 255);
  hint_chip(c, lhX, lhY, lhW, "L");
  hint_chip(c, rhX, rhY, rhW, "R");
  for (int i = 0; i < tabCount; i++)
    tab_chip(c, i);
  more_chip(c);
  ui_surface_round_fill(c, gearX, gearY, gearS, gearS, 4 * u, c_panel(), 255);
  ui_surface_round_stroke(c, gearX, gearY, gearS, gearS, 4 * u, 2 * u, c_frame(), 255);
  gear(c, gearX + gearS / 2, gearY + gearS / 2, 7 * u, c_text());
  close_button(c);
  if (tab == TAB_SETTINGS)
    companion_settings_draw(c, contentX, contentY, contentW, contentH);
  else if (tab == TAB_PARTY)
    companion_party_draw(c, contentX, contentY, contentW, contentH);
  else if (tab == TAB_ACHIEVEMENTS)
    draw_achievements_empty(c);
  else
    draw_pd_tab(c);
  draw_more(c);
}

static void switch_tab(int t) {
  if (t == TAB_SETTINGS) {
    tab = TAB_SETTINGS;
    moreOpen = false;
    companion_settings_open();
    struct pd_ui *ui = pd_core_ui();
    if (ui)
      pd_ui_set_tab(ui, PD_TAB_SETTINGS);
    return;
  }
  if (t != PD_TAB_BATTLE && tab_label_index(t) < 0)
    return;
  if (tab == t && !moreOpen)
    return;
  tab = t;
  moreOpen = false;
  struct pd_ui *ui = pd_core_ui();
  if (t == PD_TAB_PARTY) {
    if (ui)
      pd_ui_set_tab(ui, PD_TAB_PARTY);
    companion_party_close();
    companion_party_open();
  } else if (t == PD_TAB_BATTLE) {
    if (ui)
      pd_ui_set_tab(ui, PD_TAB_BATTLE);
  } else {
    companion_party_close();
    if (ui)
      pd_ui_set_tab(ui, (enum pd_tab)t);
  }
  if (t != TAB_SETTINGS)
    companion_settings_close();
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

void companion_ui_shutdown(void) { open = false; }

bool companion_ui_active(void) { return open; }

void companion_ui_open(int t) {
  if (!ui_kit_active() && !companion_ui_init())
    return;
  tab = t == PD_TAB_SETTINGS ? TAB_SETTINGS : t;
  if (tab_label_index(tab) < 0 && tab != PD_TAB_BATTLE)
    tab = TAB_PARTY;
  open = true;
  moreOpen = false;
  pd_core_native_overlay(true);
  struct pd_ui *ui = pd_core_ui();
  if (ui)
    pd_ui_set_tab(ui, tab == TAB_SETTINGS ? PD_TAB_SETTINGS : (enum pd_tab)tab);
  if (tab == TAB_SETTINGS)
    companion_settings_open();
  else if (tab == TAB_PARTY)
    companion_party_open();
  fprintf(stderr, "[companion] open %s\n", tab_long(tab));
}

void companion_ui_close(void) {
  if (!open)
    return;
  open = false;
  moreOpen = false;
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
  if (moreOpen) {
    if (back) {
      moreOpen = false;
      return;
    }
    if (dx || dy) {
      moreSel += (dy ? dy : dx) * (dy ? 2 : 1);
      if (moreSel < 0) moreSel = TAB_COUNT_REAL - 1;
      if (moreSel >= TAB_COUNT_REAL) moreSel = 0;
    }
    if (accept && moreSel >= 0 && moreSel < TAB_COUNT_REAL)
      switch_tab(TAB_ORDER[moreSel]);
    return;
  }
  if (prev || next) {
    int at = tab_label_index(tab);
    if (at < 0) at = 0;
    at = (at + (next ? 1 : -1) + TAB_COUNT_REAL) % TAB_COUNT_REAL;
    switch_tab(TAB_ORDER[at]);
    return;
  }
  if (tab == TAB_SETTINGS) {
    if (companion_settings_keys(dx, dy, accept, back))
      return;
    if (back)
      companion_ui_close();
    return;
  }
  if (tab == TAB_PARTY) {
    if (!companion_party_keys(dx, dy, accept, back) && back)
      companion_ui_close();
    return;
  }
  if (tab == TAB_ACHIEVEMENTS) {
    if (back)
      companion_ui_close();
    return;
  }
  struct pd_ui *ui = pd_core_ui();
  if (!ui) {
    if (back)
      companion_ui_close();
    return;
  }
  ui->keyFocus = true;
  if (dx || dy) {
    int dir = dy < 0 ? 0 : dy > 0 ? 1 : dx < 0 ? 2 : 3;
    pd_ui_focus_move(ui, dir);
  } else if (accept) {
    pd_ui_focus_press(ui);
  } else if (back) {
    if (!pd_ui_back(ui))
      companion_ui_close();
  }
  pd_handle_action();
}

void companion_ui_drag(int dx, int dy) {
  if (!open)
    return;
  if (moreOpen)
    return;
  if (tab == TAB_PARTY) {
    companion_party_drag(dx, dy);
    return;
  }
  if (tab == TAB_SETTINGS) {
    companion_settings_drag(dx, dy);
    return;
  }
  struct pd_ui *ui = pd_core_ui();
  if (!ui || !lastPointerX)
    return;
  int x = (lastPointerX - contentX) * PD_UI_WIDTH / (contentW > 0 ? contentW : 1);
  int y = (lastPointerY - contentY) * (PD_UI_HEIGHT - 30) / (contentH > 0 ? contentH : 1);
  lastPointerX += dx;
  lastPointerY += dy;
  pd_ui_touch(ui, x, y, true);
  pd_handle_action();
}

void companion_ui_pointer(int x, int y, bool click) {
  if (!open || !click)
    return;
  window_geometry();
  if (x < wx || y < wy || x >= wx + ww || y >= wy + wh) {
    companion_ui_close();
    return;
  }
  if (moreOpen) {
    for (int i = 0; i < moreN; i++)
      if (x >= moreHit[i][0] && x < moreHit[i][0] + moreHit[i][2] &&
          y >= moreHit[i][1] && y < moreHit[i][1] + moreHit[i][3]) {
        switch_tab(moreHitTab[i]);
        return;
      }
    moreOpen = false;
    return;
  }
  if (x >= closeX && x < closeX + closeS && y >= closeY && y < closeY + closeS) {
    companion_ui_close();
    return;
  }
  if (x >= gearX && x < gearX + gearS && y >= gearY && y < gearY + gearS) {
    switch_tab(TAB_SETTINGS);
    return;
  }
  if (moreW && x >= moreX && x < moreX + moreW && y >= moreY && y < moreY + moreH) {
    moreOpen = true;
    moreSel = 0;
    return;
  }
  for (int i = 0; i < tabCount; i++)
    if (x >= tabX[i] && x < tabX[i] + tabW[i] && y >= tabY && y < tabY + tabH) {
      switch_tab(barTabs[i]);
      return;
    }
  if (x < contentX || y < contentY || x >= contentX + contentW || y >= contentY + contentH)
    return;
  lastPointerX = x;
  lastPointerY = y;
  if (tab == TAB_SETTINGS) {
    companion_settings_pointer(x, y, true);
    return;
  }
  if (tab == TAB_PARTY) {
    companion_party_pointer(x, y, true);
    return;
  }
  if (tab == TAB_ACHIEVEMENTS)
    return;
  struct pd_ui *ui = pd_core_ui();
  if (!ui)
    return;
  int cx = (x - contentX) * PD_UI_WIDTH / (contentW > 0 ? contentW : 1);
  int cy = (y - contentY) * (PD_UI_HEIGHT - 30) / (contentH > 0 ? contentH : 1);
  if (cx < 0) cx = 0;
  if (cy < 0) cy = 0;
  if (cx >= PD_UI_WIDTH) cx = PD_UI_WIDTH - 1;
  if (cy >= PD_UI_HEIGHT) cy = PD_UI_HEIGHT - 1;
  pd_ui_touch(ui, cx, cy, true);
  pd_ui_touch(ui, cx, cy, false);
  pd_handle_action();
}

void companion_ui_present(SDL_Renderer *renderer, int width, int height) {
  if (!open || !renderer)
    return;
  companion_ui_resize(width, height);
  struct ui_surface *s = ui_kit_frame(width, height);
  if (!s)
    return;
  ui_surface_fill_rect(s, 0, 0, width, height, 0x000000, 0x8C);
  draw_shell(s);
  ui_kit_frame_present(renderer);
}
