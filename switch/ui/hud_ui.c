#include "hud_ui.h"

#include "hud.h"
#include "pd_core_ui.h"
#include "pd_game.h"
#include "pd_map.h"
#include "pd_snapshot.h"
#include "pd_tables.h"
#include "pd_ui.h"
#include "ui_kit.h"

#include <SDL.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#ifdef __SWITCH__
#include <switch.h>
#endif

static int mini(int a, int b) { return a < b ? a : b; }
static int hit[12][5]; // x,y,w,h,id
static int hitN;
static int padHit[10][5], padHitN;
static unsigned padKeys;
static Uint32 padUntil;
static int popup;      // 0 none, else HUD_* target / 100 summary
static int selected_slot = -1;
static uint32_t popupSerial;
static bool nativeOn;
static int statusMode = 1; // 0 OFF, 1 GAME, 2 COMPANION
static int padScale = 100;
static int padAlpha = 120;
static Uint32 lastPresent;
static float fpsShown;

static bool dark(void) {
  const struct pd_settings *s = pd_core_settings();
  return !s || s->darkMode;
}
static uint32_t panel_fill(void) {
  const struct pd_settings *s = pd_core_settings();
  int look = s ? s->hudLook : PD_HUD_GLASS;
  if (look == PD_HUD_WINDOW) return dark() ? 0x242932 : 0xFFFFFF;
  if (look == PD_HUD_WHITE_GLASS) return dark() ? 0xE8ECF4 : 0xF8FAFF;
  if (look == PD_HUD_GLASS) return dark() ? 0x10141C : 0xE8ECF8;
  return dark() ? 0x202830 : 0xE8F0E8;
}
static uint32_t panel_line(void) { return dark() ? 0x6F6FB8 : 0x8C8CCE; }
static uint32_t text_color(void) { return dark() ? 0xE3E6EC : 0x3A3A44; }
static uint32_t muted_color(void) { return dark() ? 0x8F95A3 : 0x7C7C88; }
static uint32_t accent_color(void) { return 0xFFB238; }

static void add_hit(int x, int y, int w, int h, int id) {
  if (hitN < 12) {
    hit[hitN][0] = x;
    hit[hitN][1] = y;
    hit[hitN][2] = w;
    hit[hitN][3] = h;
    hit[hitN][4] = id;
    hitN++;
  }
}

static void panel(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(s, x, y, w, h, 4 * u, panel_fill(), 220);
  ui_surface_round_stroke(s, x, y, w, h, 4 * u, u, panel_line(), 255);
}

static void draw_party(struct ui_surface *s, const struct pd_snapshot *q, int x, int y, int w, int h,
                       const struct pd_game *g) {
  const int u = ui_kit_scale();
  panel(s, x, y, w, h);
  for (int i = 0; i < PD_PARTY_SIZE; i++) {
    int ry = y + 4 * u + i * (h - 8 * u) / 6;
    int rh = (h - 8 * u) / 6 - 2 * u;
    if (i < q->partyCount) {
      char name[32];
      pd_species_name(g, q->party[i].species, name, sizeof name);
      ui_surface_text_fit(s, x + 5 * u, ry + 2 * u, w - 10 * u, name, 0, 8 * u, text_color(), 0);
      char lv[16];
      snprintf(lv, sizeof lv, "L%d", q->party[i].level);
      ui_surface_text(s, x + w - 6 * u - ui_surface_text_width(lv, 0, 7 * u), ry + 3 * u, lv, 0, 7 * u,
                      muted_color(), 0, 0);
      int hpw = w - 10 * u;
      int frac = q->party[i].maxHp > 0 ? q->party[i].hp * 255 / q->party[i].maxHp : 0;
      ui_surface_fill_rect(s, x + 5 * u, ry + rh - 3 * u, hpw, 2 * u, 0x303840, 255);
      ui_surface_fill_rect(s, x + 5 * u, ry + rh - 3 * u, hpw * frac / 255, 2 * u,
                           frac > 127 ? 0x40C860 : frac > 50 ? 0xE8C040 : 0xE04040, 255);
      add_hit(x, ry, w, rh, HUD_SLOT + i);
    } else {
      ui_surface_text(s, x + 5 * u, ry + 2 * u, "-", 0, 8 * u, muted_color(), 0, 0);
    }
  }
}

static void draw_balls(struct ui_surface *s, const struct pd_snapshot *q, int x, int y) {
  const int u = ui_kit_scale();
  int d = 9 * u;
  for (int i = 0; i < PD_PARTY_SIZE; i++) {
    int cx = x + i * (d + 3 * u) + d / 2;
    int cy = y + d / 2;
    uint32_t col = i < q->partyCount ? 0xE04040 : 0x606870;
    ui_surface_fill_circle(s, cx, cy, d / 2, col, 255);
    ui_surface_fill_circle(s, cx, cy + d / 4, d / 3, 0xF8F8F8, 255);
    ui_surface_line(s, cx - d / 2, cy, cx + d / 2, cy, u, 0x202020, 255);
  }
}

static void draw_map(struct ui_surface *s, const struct pd_snapshot *q, const struct pd_game *g, int x, int y, int w,
                     int h) {
  const int u = ui_kit_scale();
  panel(s, x, y, w, h);
  const char *place = q && g ? pd_mapsec_name(g, q->mapsec) : "";
  ui_surface_text_fit(s, x + 5 * u, y + 4 * u, w - 10 * u, place && *place ? place : "MAP", 0, 8 * u, text_color(), 0);
  for (int gy = 0; gy < 4; gy++)
    for (int gx = 0; gx < 6; gx++) {
      uint32_t c = ((gx + gy) & 1) ? 0x4A6A48 : 0x5C7C58;
      ui_surface_fill_rect(s, x + 6 * u + gx * (w - 12 * u) / 6, y + 18 * u + gy * (h - 24 * u) / 4,
                           (w - 12 * u) / 6 - u, (h - 24 * u) / 4 - u, c, 255);
    }
  add_hit(x, y, w, h, HUD_MAP);
}

static void draw_button(struct ui_surface *s, int x, int y, int w, int h, const char *label, int id) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(s, x, y, w, h, 4 * u, panel_fill(), 235);
  ui_surface_round_stroke(s, x, y, w, h, 4 * u, u, panel_line(), 255);
  ui_surface_text(s, x + w / 2, y + (h - 8 * u) / 2, label, 0, 8 * u, text_color(), 0, 1);
  add_hit(x, y, w, h, id);
}

static int hud_type_eff(const struct pd_game *g, int move, int t1, int t2) {
  if (!g || !move || t1 < 0)
    return 10;
  int mt = pd_move_type(g, move);
  const struct pd_type_pair *ch = pd_type_chart;
  int n = pd_type_chart_count;
  if (g->cfg && g->cfg->text && g->cfg->text->typeChart) {
    ch = g->cfg->text->typeChart;
    n = g->cfg->text->typeChartCount;
  }
  int pct = 10;
  for (int i = 0; i < n; i++)
    if (ch[i].atk == mt && (ch[i].def == t1 || ch[i].def == t2))
      pct = pct * ch[i].pct / 10;
  return pct;
}
static void draw_move_advice(struct ui_surface *s, const struct pd_snapshot *q, const struct pd_game *g, int x, int y,
                             int w) {
  if (!q || !q->inBattle || !g)
    return;
  const int u = ui_kit_scale();
  panel(s, x, y, w, 38 * u);
  ui_surface_text(s, x + 6 * u, y + 4 * u, "MOVE ADVICE", 0, 8 * u, accent_color(), 0, 0);
  const struct pd_battle_mon *me = &q->battlers[0];
  const struct pd_battle_mon *foe = &q->battlers[1];
  int best = -1, bestE = -1;
  for (int i = 0; i < PD_NUM_MOVES && me->moves[i]; i++) {
    int e = hud_type_eff(g, me->moves[i], foe->type1, foe->type2);
    if (e > bestE) { bestE = e; best = i; }
  }
  if (best >= 0) {
    char mv[48];
    pd_move_name(g, me->moves[best], mv, sizeof mv);
    char line[80];
    snprintf(line, sizeof line, "%s  x%d.%d", mv, bestE / 10, bestE % 10);
    ui_surface_text_fit(s, x + 6 * u, y + 18 * u, w - 12 * u, line, 0, 8 * u, text_color(), 0);
  }
  add_hit(x, y, w, 38 * u, HUD_MAP_BUTTON);
}

static void draw_status(struct ui_surface *s, int W, int x, int y, int w, const struct pd_snapshot *q,
                        const struct pd_game *g) {
  const int u = ui_kit_scale();
  panel(s, x, y, w, 20 * u);
  char line[160];
  const char *place = q && g ? pd_mapsec_name(g, q->mapsec) : "";
  char money[32] = "";
  if (q && q->money >= 0)
    pd_ui_format_money(q->money, money, sizeof money);
  time_t now = time(NULL);
  struct tm *tm = localtime(&now);
  int pct = -1;
#ifdef __SWITCH__
  u32 bat = 0;
  if (R_SUCCEEDED(psmGetBatteryChargePercentage(&bat)))
    pct = (int)bat;
#endif
  if (tm)
    snprintf(line, sizeof line, "%s   %s   %s   %02d:%02d   %s%d%%", g && g->title ? g->title : "",
             place ? place : "", money, tm->tm_hour, tm->tm_min, pct >= 0 ? "BAT " : "", pct >= 0 ? pct : 0);
  else
    snprintf(line, sizeof line, "%s   %s   %s", g && g->title ? g->title : "", place ? place : "", money);
  ui_surface_text_fit(s, x + 6 * u, y + 5 * u, w - 12 * u, line, 0, 7 * u, text_color(), 0);
  (void)W;
}

static void draw_popup(struct ui_surface *s, const struct pd_snapshot *q, const struct pd_game *g, int x, int y, int w,
                       int h) {
  const int u = ui_kit_scale();
  int pw = w * 3 / 4, ph = h * 3 / 5;
  int px = x + (w - pw) / 2, py = y + (h - ph) / 2;
  ui_surface_round_fill(s, px + 3 * u, py + 4 * u, pw, ph, 8 * u, 0x000000, 255);
  ui_surface_round_fill(s, px, py, pw, ph, 8 * u, panel_fill(), 255);
  ui_surface_round_stroke(s, px, py, pw, ph, 8 * u, 2 * u, panel_line(), 255);
  const char *title = popup == HUD_MAP ? "MAP" : popup == HUD_BAG ? "BAG" : popup == HUD_WILD ? "WILD" : "SUMMARY";
  ui_surface_text(s, px + pw / 2, py + 8 * u, title, 0, 12 * u, text_color(), 0, 1);
  if (popup == HUD_MAP) {
    const char *place = q && g ? pd_mapsec_name(g, q->mapsec) : "";
    ui_surface_text_fit(s, px + 12 * u, py + 30 * u, pw - 24 * u, place ? place : "UNKNOWN", 0, 10 * u,
                        text_color(), 0);
    ui_surface_text(s, px + pw / 2, py + ph - 18 * u, "B CLOSE", 0, 7 * u, muted_color(), 0, 1);
  } else if (popup == HUD_BAG) {
    char money[32] = "";
    if (q && q->money >= 0)
      pd_ui_format_money(q->money, money, sizeof money);
    ui_surface_text(s, px + 12 * u, py + 30 * u, "BAG", 0, 10 * u, text_color(), 0, 0);
    ui_surface_text(s, px + 12 * u, py + 48 * u, money, 0, 9 * u, muted_color(), 0, 0);
    ui_surface_text(s, px + pw / 2, py + ph - 18 * u, "B CLOSE", 0, 7 * u, muted_color(), 0, 1);
  } else if (popup == HUD_WILD) {
    const struct pd_settings *st = pd_core_settings();
    ui_surface_text(s, px + 12 * u, py + 30 * u, st && st->wildOff ? "WILD ENCOUNTERS: OFF" : "WILD ENCOUNTERS: ON",
                    0, 9 * u, text_color(), 0, 0);
    ui_surface_text(s, px + pw / 2, py + ph - 18 * u, "A TOGGLE   B CLOSE", 0, 7 * u, muted_color(), 0, 1);
  } else {
    int slot = selected_slot;
    if (slot >= 0 && slot < q->partyCount) {
      char name[32];
      pd_species_name(g, q->party[slot].species, name, sizeof name);
      ui_surface_text(s, px + 12 * u, py + 30 * u, name, 0, 10 * u, text_color(), 0, 0);
      char lv[32];
      snprintf(lv, sizeof lv, "L%d   HP %d/%d", q->party[slot].level, q->party[slot].hp, q->party[slot].maxHp);
      ui_surface_text(s, px + 12 * u, py + 48 * u, lv, 0, 9 * u, muted_color(), 0, 0);
    }
    ui_surface_text(s, px + pw / 2, py + ph - 18 * u, "B CLOSE", 0, 7 * u, muted_color(), 0, 1);
  }
}

static void pad_hit_add(int x, int y, int w, int h, unsigned key) {
  if (padHitN < 10) {
    padHit[padHitN][0] = x;
    padHit[padHitN][1] = y;
    padHit[padHitN][2] = w;
    padHit[padHitN][3] = h;
    padHit[padHitN][4] = (int)key;
    padHitN++;
  }
}

static void draw_touch_pad(struct ui_surface *s, SDL_Rect frame) {
  const int u = ui_kit_scale();
  int cx = frame.x + 64 * u, cy = frame.y + frame.h - 64 * u;
  int d = (22 * u * padScale) / 100;
  int gap = 4 * u;
  uint32_t face = dark() ? 0xE6E8F0 : 0x202830;
  uint32_t ink = dark() ? 0x202830 : 0xE6E8F0;
  padHitN = 0;
  // D-pad: a cross of four round buttons, the Switch's own touch layout.
  struct { int x, y; unsigned key; } buttons[] = {
      {0, -d - gap, 4}, {0, d + gap, 5}, {-d - gap, 0, 6}, {d + gap, 0, 7},
      {frame.x + frame.w - 96 * u, frame.y + frame.h - 56 * u, 8}, // A
      {frame.x + frame.w - 48 * u, frame.y + frame.h - 56 * u, 0}, // B
  };
  for (int i = 0; i < 6; i++) {
    int x = (i < 4 ? cx : buttons[i].x) - d / 2;
    int y = (i < 4 ? cy + buttons[i].y : buttons[i].y) - d / 2;
    int w = d, h = d;
    ui_surface_fill_circle(s, x + d / 2, y + d / 2, d / 2, face, padAlpha);
    ui_surface_stroke_circle(s, x + d / 2, y + d / 2, d / 2, u, ink, padAlpha + 70 > 255 ? 255 : padAlpha + 70);
    const char *label = i == 0 ? "UP" : i == 1 ? "DOWN" : i == 2 ? "LEFT" : i == 3 ? "RIGHT" : i == 4 ? "A" : "B";
    ui_surface_text(s, x + d / 2, y + (d - 7 * u) / 2, label, 0, 7 * u, ink, 0, 1);
    pad_hit_add(x, y, w, h, buttons[i].key);
  }
}

unsigned hud_ui_virtual_keys(void) {
  if (!padKeys)
    return 0;
  if (SDL_GetTicks() > padUntil) {
    padKeys = 0;
    return 0;
  }
  unsigned bits = 0;
  for (int i = 0; i < 6; i++)
    if (padKeys & (1u << i))
      bits |= 1u << (i == 0 ? 4 : i == 1 ? 5 : i == 2 ? 6 : i == 3 ? 7 : i == 4 ? 8 : 0);
  return bits;
}

bool hud_ui_available(void) {
  const struct pd_settings *s = pd_core_settings();
  const struct pd_snapshot *q = pd_core_snapshot();
  return s && s->hud && q && q->valid;
}
int hud_ui_status_mode(void) { return statusMode; }
const char *hud_ui_status_name(void) {
  return statusMode == 0 ? "OFF" : statusMode == 2 ? "COMPANION" : "GAME";
}
void hud_ui_status_next(void) { statusMode = (statusMode + 1) % 3; }
int hud_ui_pad_size(void) { return padScale; }
int hud_ui_pad_opacity(void) { return padAlpha; }
void hud_ui_pad_size_next(void) { padScale = padScale >= 120 ? 80 : padScale + 20; }
void hud_ui_pad_opacity_next(void) { padAlpha = padAlpha >= 180 ? 60 : padAlpha + 40; }

void hud_ui_present(SDL_Renderer *renderer, int width, int height, SDL_Rect frame) {
  if (!renderer || width <= 0 || height <= 0)
    return;
  const struct pd_settings *s = pd_core_settings();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  if (!s || !q || !q->valid || !g)
    return;
  nativeOn = s->hud;
  if (!s->hud && !q->inBattle)
    return;
  if (!ui_kit_active() && !ui_kit_init())
    return;
  struct ui_surface *sf = ui_kit_frame(width, height);
  if (!sf)
    return;
  const int u = ui_kit_scale();
  hitN = 0;
  int x0 = frame.x, y0 = frame.y, ww = frame.w, hh = frame.h;
  int statusH = statusMode != 0 ? 20 * u : 0;
  if (statusMode != 0)
    draw_status(sf, width, x0 + 8 * u, y0 + 6 * u, ww - 16 * u, q, g);
  if (s->showPerf) {
    Uint32 now = SDL_GetTicks();
    if (lastPresent && now > lastPresent) {
      float inst = 1000.0f / (float)(now - lastPresent);
      fpsShown = fpsShown ? fpsShown * 0.9f + inst * 0.1f : inst;
    }
    lastPresent = now;
    char perf[64];
    snprintf(perf, sizeof perf, "FPS %.0f   FRAME %.1fms", fpsShown, fpsShown > 0 ? 1000.0f / fpsShown : 0.0f);
    ui_surface_text(sf, x0 + ww - 12 * u, y0 + 8 * u, perf, 0, 7 * u, accent_color(), 0, 2);
  }
  int top = y0 + statusH + 10 * u;
  int layout = s->hudLayout;
  int pw = mini(150 * u, ww / 3), ph = mini(120 * u, hh / 2);
  int mx = x0 + ww - pw - 10 * u, my = top;
  int bx = x0 + 10 * u, by = y0 + hh - 46 * u;
  if (layout == PD_HUD_RAILS) {
    draw_party(sf, q, x0 + 8 * u, top, pw, mini(140 * u, hh - top - 20 * u), g);
    draw_map(sf, q, g, mx, top, pw, ph);
  } else if (layout == PD_HUD_DOCK) {
    draw_party(sf, q, x0 + 8 * u, by, pw * 2, 40 * u, g);
    draw_map(sf, q, g, mx, top, pw, ph);
  } else {
    draw_party(sf, q, x0 + 8 * u, top, pw, mini(120 * u, hh / 2), g);
    draw_map(sf, q, g, mx, top, pw, ph);
  }
  if (!(s->hudHidden & (1 << PD_HUD_BALLS)))
    draw_balls(sf, q, x0 + 10 * u, y0 + hh - 34 * u);
  if (!(s->hudHidden & (1 << PD_HUD_REPEL)))
    draw_button(sf, x0 + 10 * u + 86 * u, y0 + hh - 38 * u, 72 * u, 20 * u, "REPEL", HUD_REPEL);
  if (!(s->hudHidden & (1 << PD_HUD_PC)))
    draw_button(sf, x0 + ww - 220 * u, by, 48 * u, 20 * u, "PC", HUD_PC);
  if (!(s->hudHidden & (1 << PD_HUD_BAG)))
    draw_button(sf, x0 + ww - 168 * u, by, 48 * u, 20 * u, "BAG", HUD_BAG);
  if (!(s->hudHidden & (1 << PD_HUD_WILD)))
    draw_button(sf, x0 + ww - 116 * u, by, 48 * u, 20 * u, "WILD", HUD_WILD);
  draw_button(sf, x0 + ww - 64 * u, by, 54 * u, 20 * u, "MENU", HUD_COMPANION);
  if (!(s->hudHidden & (1 << PD_HUD_MAP)))
    add_hit(mx, my, pw, ph, HUD_MAP);
  if (q->inBattle)
    draw_move_advice(sf, q, g, x0 + ww / 2 - 90 * u, top, 180 * u);
  draw_touch_pad(sf, frame);
  if (popup)
    draw_popup(sf, q, g, x0, y0, ww, hh);
  ui_kit_frame_present(renderer);
  (void)nativeOn;
}

bool hud_ui_pointer(int x, int y, bool click) {
  if (!click || !hud_ui_available())
    return false;
  if (popup) {
    if (popup == HUD_WILD) {
      struct pd_settings *s = pd_core_settings();
      if (s) { s->wildOff = !s->wildOff; pd_core_settings_apply(); }
      return true;
    }
    popup = 0;
    return true;
  }
  for (int i = 0; i < padHitN; i++)
    if (x >= padHit[i][0] && x < padHit[i][0] + padHit[i][2] && y >= padHit[i][1] &&
        y < padHit[i][1] + padHit[i][3]) {
      padKeys |= 1u << i;
      padUntil = SDL_GetTicks() + 150;
      return true;
    }
  for (int i = 0; i < hitN; i++)
    if (x >= hit[i][0] && x < hit[i][0] + hit[i][2] && y >= hit[i][1] && y < hit[i][1] + hit[i][3]) {
      int id = hit[i][4];
      if (id >= HUD_SLOT && id < HUD_SLOT + 6) {
        selected_slot = id - HUD_SLOT;
        popup = HUD_MAP + 99; // summary
      } else if (id == HUD_MAP || id == HUD_BAG || id == HUD_WILD) {
        popup = id;
      } else if (id == HUD_COMPANION) {
        popup = 0;
      }
      return true;
    }
  return false;
}
