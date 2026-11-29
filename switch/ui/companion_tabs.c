#include "companion_tabs.h"

#include "pd_boxes.h"
#include "pd_card.h"
#include "pd_core_ui.h"
#include "pd_dex.h"
#include "pd_game.h"
#include "pd_guide.h"
#include "pd_items.h"
#include "pd_map.h"
#include "pd_nuzlocke.h"
#include "pd_snapshot.h"
#include "pd_tables.h"
#include "pd_ui.h"
#include "ui_kit.h"

#include <SDL.h>
#include <stdio.h>
#include <string.h>

struct tab_state {
  int sel, scroll, filter, detail, page;
};
static struct tab_state st[16];
static int hit[48][5];
static int hitN;
static int boxHits[32][2];
static int boxHitN;
static int stateHits[10][2];
static int stateHitN;
static int guideHits[32][2];
static int guideHitN;
static char msg[96];
static Uint32 msgUntil;
static int itemPick = -1; // USE / GIVE's target picker, -1 = closed
static bool itemGivePick;
static int itemPickItem;
static struct pd_party_targets itemTargets;
static int flyPick = -1;
static int flyFirst;
static const char *flyRows[32];
static int flyN;

static bool dark(void) {
  const struct pd_settings *s = pd_core_settings();
  return !s || s->darkMode;
}
static uint32_t fill(void) { return dark() ? 0x1D2128 : 0xFFFFFF; }
static uint32_t fill2(void) { return dark() ? 0x2D333E : 0xE8E8F0; }
static uint32_t line(void) { return dark() ? 0x465061 : 0xC8C4D8; }
static uint32_t text(void) { return dark() ? 0xE3E6EC : 0x30303A; }
static uint32_t muted(void) { return dark() ? 0x8F95A3 : 0x7C7C88; }
static uint32_t accent(void) { return 0xFFB238; }
static uint32_t red(void) { return 0xE04040; }
static uint32_t green(void) { return 0x30A050; }

static void add_hit(int x, int y, int w, int h, int id) {
  if (hitN < 48) {
    hit[hitN][0] = x; hit[hitN][1] = y; hit[hitN][2] = w; hit[hitN][3] = h; hit[hitN][4] = id;
    hitN++;
  }
}
static void panel(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(s, x, y, w, h, 4 * u, fill(), 245);
  ui_surface_round_stroke(s, x, y, w, h, 4 * u, u, line(), 255);
}
static void title(struct ui_surface *s, int x, int y, int w, const char *t) {
  const int u = ui_kit_scale();
  ui_surface_text_fit(s, x + 8 * u, y + 5 * u, w - 16 * u, t, 1, 13 * u, text(), dark() ? 0x0B0D11 : 0xD6D6CE);
}
static void say(const char *m) {
  snprintf(msg, sizeof msg, "%s", m);
  msgUntil = SDL_GetTicks() + 2500;
}
static void draw_msg(struct ui_surface *s, int x, int y, int w) {
  if (!msg[0] || SDL_GetTicks() > msgUntil)
    return;
  const int u = ui_kit_scale();
  ui_surface_text_fit(s, x + 8 * u, y, w - 16 * u, msg, 0, 8 * u, muted(), 0);
}

/* ---- ITEMS ------------------------------------------------------------------------------- */
static int items_pocket(int *pockets, int max) {
  const struct pd_snapshot *q = pd_core_snapshot();
  int n = 0;
  if (!q || !q->bagOk)
    return 0;
  for (int p = 0; p < PD_POCKET_COUNT && n < max; p++)
    if (q->bag[p].count > 0)
      pockets[n++] = p;
  return n;
}
static int item_selected_id(void) {
  const struct pd_snapshot *q = pd_core_snapshot();
  if (!q || !q->bagOk)
    return 0;
  int filter = st[PD_TAB_BAG].filter;
  int p = filter ? filter - 1 : 0;
  int k = st[PD_TAB_BAG].sel;
  while (p < PD_POCKET_COUNT && k >= q->bag[p].count) {
    k -= q->bag[p].count;
    p++;
    if (!filter)
      continue;
    p = PD_POCKET_COUNT;
  }
  return p < PD_POCKET_COUNT ? q->bag[p].items[k].id : 0;
}
static void item_open_pick(bool give) {
  const struct pd_game *g = pd_core_game();
  int item = item_selected_id();
  const char *why = NULL;
  if (!item) {
    say("Pick an item first");
    return;
  }
  if (!pd_core_item_targets(item, give, &itemTargets, &why)) {
    say(why ? why : "That item can't be used here");
    return;
  }
  itemPick = 0;
  itemGivePick = give;
  itemPickItem = item;
  char line[96];
  snprintf(line, sizeof line, "%s %s: pick a POKEMON", give ? "GIVE" : "USE", pd_item_name(g, item));
  say(line);
}
static void item_apply_pick(int slot) {
  if (slot < 0 || slot >= itemTargets.count)
    return;
  const struct pd_party_target *t = &itemTargets.slots[slot];
  if (t->verdict != PD_SLOT_OK) {
    say(t->verdict == PD_SLOT_EGG ? "An EGG can't hold or use that" : "It wouldn't have any effect");
    return;
  }
  int move = 0;
  if (!itemGivePick)
    for (int m = 0; m < 4; m++)
      if (t->moves[m]) { move = m; break; }
  const char *out = pd_core_item_apply(itemPickItem, itemGivePick, slot, t->personality, move);
  say(out ? out : "Done");
  itemPick = -1;
}
static void draw_item_picker(struct ui_surface *s, int x, int y, int w, int h) {
  if (itemPick < 0)
    return;
  const int u = ui_kit_scale();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  const int pw = w * 4 / 5, ph = h * 4 / 5;
  const int px = x + (w - pw) / 2, py = y + (h - ph) / 2;
  ui_surface_round_fill(s, px + 3 * u, py + 4 * u, pw, ph, 6 * u, 0x000000, 180);
  panel(s, px, py, pw, ph);
  char head[96];
  snprintf(head, sizeof head, "%s %s", itemGivePick ? "GIVE" : "USE", pd_item_name(g, itemPickItem));
  ui_surface_text_fit(s, px + 10 * u, py + 8 * u, pw - 20 * u, head, 0, 11 * u, accent(), 0);
  if (itemPick >= itemTargets.count)
    itemPick = itemTargets.count - 1;
  for (int i = 0; i < itemTargets.count && i < PD_PARTY_SIZE; i++) {
    const int ry = py + 34 * u + i * 22 * u;
    const bool on = i == itemPick;
    const bool ok = itemTargets.slots[i].verdict == PD_SLOT_OK;
    if (on)
      ui_surface_round_fill(s, px + 6 * u, ry - 2 * u, pw - 12 * u, 20 * u, 3 * u, 0xFFF0C0, 255);
    char name[64], species[40];
    const char *shown = "?";
    if (q && i < q->partyCount) {
      shown = q->party[i].nickname[0] ? q->party[i].nickname
                                     : pd_species_name(g, q->party[i].species, species, sizeof species);
    }
    snprintf(name, sizeof name, "%s", shown);
    ui_surface_text_fit(s, px + 12 * u, ry, pw - 80 * u, name, 0, 10 * u, on ? 0x30303A : ok ? text() : muted(), 0);
    ui_surface_text(s, px + pw - 60 * u, ry, ok ? "OK" : "NO EFFECT", 0, 8 * u, ok ? green() : muted(), 0, 0);
    add_hit(px + 6 * u, ry - 2 * u, pw - 12 * u, 20 * u, 310 + i);
  }
  ui_surface_text(s, px + 10 * u, py + ph - 16 * u, "A PICK   B CANCEL", 0, 8 * u, muted(), 0, 0);
}
static void draw_items(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  static int pockets[PD_POCKET_COUNT];
  int pn = items_pocket(pockets, PD_POCKET_COUNT);
  panel(s, x, y, w, h);
  title(s, x, y, w, "ITEMS");
  if (!q || !q->bagOk) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "BAG NOT READ YET", 0, 10 * u, muted(), 0, 0);
    return;
  }
  int top = y + 30 * u;
  int tabW = (w - 16 * u) / (pn + 1);
  ui_surface_text(s, x + 8 * u, top, "ALL", 0, 9 * u, st[PD_TAB_BAG].filter == 0 ? accent() : text(), 0, 0);
  add_hit(x + 8 * u, top - 3 * u, tabW, 16 * u, 100);
  for (int i = 0; i < pn; i++) {
    int tx = x + 8 * u + (i + 1) * tabW;
    ui_surface_text_fit(s, tx, top, tabW - 4 * u, pd_pocket_name(pockets[i]), 0, 9 * u,
                        st[PD_TAB_BAG].filter == pockets[i] + 1 ? accent() : text(), 0);
    add_hit(tx, top - 3 * u, tabW, 16 * u, 101 + i);
  }
  int listY = top + 20 * u;
  int rowH = 18 * u;
  int count = 0;
  int idx = 0;
  int filter = st[PD_TAB_BAG].filter;
  for (int p = 0; p < PD_POCKET_COUNT; p++) {
    if (filter && p != filter - 1)
      continue;
    count += q->bag[p].count;
  }
  if (st[PD_TAB_BAG].sel >= count)
    st[PD_TAB_BAG].sel = count ? count - 1 : 0;
  int first = st[PD_TAB_BAG].scroll / rowH;
  int shown = (h - (listY - y) - 64 * u) / rowH;
  if (st[PD_TAB_BAG].sel < st[PD_TAB_BAG].scroll / rowH)
    st[PD_TAB_BAG].scroll = st[PD_TAB_BAG].sel * rowH;
  if (st[PD_TAB_BAG].sel >= st[PD_TAB_BAG].scroll / rowH + shown)
    st[PD_TAB_BAG].scroll = (st[PD_TAB_BAG].sel - shown + 1) * rowH;
  int drawn = 0;
  for (int p = 0; p < PD_POCKET_COUNT && filter && p != filter - 1; p++)
    ;
  for (int p = 0; p < PD_POCKET_COUNT; p++) {
    if (filter && p != filter - 1)
      continue;
    for (int k = 0; k < q->bag[p].count; k++, idx++) {
      if (idx < first || drawn >= shown)
        continue;
      int ry = listY + drawn * rowH;
      bool on = idx == st[PD_TAB_BAG].sel;
      if (on)
        ui_surface_round_fill(s, x + 4 * u, ry - 2 * u, w - 8 * u, rowH - 2 * u, 3 * u, 0xFFF0C0, 255);
      char name[64];
      snprintf(name, sizeof name, "%s", pd_item_name(g, q->bag[p].items[k].id));
      ui_surface_text_fit(s, x + 10 * u, ry, w - 80 * u, name, 0, 9 * u, on ? 0x30303A : text(), 0);
      char qty[16];
      snprintf(qty, sizeof qty, "x%d", q->bag[p].items[k].quantity);
      ui_surface_text(s, x + w - 10 * u - ui_surface_text_width(qty, 0, 9 * u), ry, qty, 0, 9 * u,
                      on ? 0x30303A : muted(), 0, 0);
      add_hit(x + 4 * u, ry - 2 * u, w - 8 * u, rowH - 2 * u, 200 + idx);
      drawn++;
    }
  }
  if (!count)
    ui_surface_text(s, x + 12 * u, listY + 10 * u, "EMPTY", 0, 10 * u, muted(), 0, 0);
  // The selected item's description and actions.
  if (count && st[PD_TAB_BAG].sel < count) {
    int p = filter ? filter - 1 : 0;
    int k = st[PD_TAB_BAG].sel;
    while (p < PD_POCKET_COUNT && k >= q->bag[p].count) {
      k -= q->bag[p].count;
      p++;
      if (!filter)
        continue;
      p = PD_POCKET_COUNT;
    }
    if (p < PD_POCKET_COUNT) {
      int dy = y + h - 60 * u;
      ui_surface_fill_rect(s, x + 6 * u, dy - 2 * u, w - 12 * u, u, line(), 255);
      ui_surface_text_fit(s, x + 10 * u, dy + 4 * u, w - 20 * u, pd_item_description(g, q->bag[p].items[k].id), 0,
                          8 * u, muted(), 0);
      ui_surface_text(s, x + 10 * u, dy + 34 * u, "USE", 0, 10 * u, accent(), 0, 0);
      ui_surface_text(s, x + 110 * u, dy + 34 * u, "GIVE", 0, 10 * u, accent(), 0, 0);
      add_hit(x + 6 * u, dy + 30 * u, 90 * u, 20 * u, 300);
      add_hit(x + 106 * u, dy + 30 * u, 90 * u, 20 * u, 301);
    }
  }
  draw_msg(s, x, y + h - 16 * u, w);
}

/* ---- DEX --------------------------------------------------------------------------------- */
static bool dex_pass(const struct pd_snapshot *q, int species, int filter) {
  if (filter == 1 && !pd_dex_seen(q, species))
    return false;
  if (filter == 2 && !pd_dex_caught(q, species))
    return false;
  return true;
}
static void draw_dex(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  panel(s, x, y, w, h);
  title(s, x, y, w, "POKEDEX");
  if (!q || !q->dexOk) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "DEX NOT READ YET", 0, 10 * u, muted(), 0, 0);
    return;
  }
  static const char *const filt[3] = {"ALL", "SEEN", "CAUGHT"};
  for (int i = 0; i < 3; i++) {
    int bw = 76 * u;
    int bx = x + 8 * u + i * (bw + 4 * u);
    bool on = st[PD_TAB_DEX].filter == i;
    ui_surface_round_fill(s, bx, y + 28 * u, bw, 18 * u, 3 * u, on ? 0xFFF0C0 : fill2(), 255);
    ui_surface_text(s, bx + bw / 2, y + 33 * u, filt[i], 0, 8 * u, on ? 0x30303A : text(), 0, 1);
    add_hit(bx, y + 28 * u, bw, 18 * u, 10 + i);
  }
  int listX = x + 6 * u, listY = y + 52 * u, listW = w * 40 / 100;
  int rowH = 17 * u;
  int first = st[PD_TAB_DEX].scroll / rowH;
  int shown = (h - (listY - y) - 8 * u) / rowH;
  if (st[PD_TAB_DEX].sel < st[PD_TAB_DEX].scroll / rowH)
    st[PD_TAB_DEX].scroll = st[PD_TAB_DEX].sel * rowH;
  if (st[PD_TAB_DEX].sel >= st[PD_TAB_DEX].scroll / rowH + shown)
    st[PD_TAB_DEX].scroll = (st[PD_TAB_DEX].sel - shown + 1) * rowH;
  int idx = 0, drawn = 0;
  for (int sp = 1; sp <= q->dexCount; sp++) {
    if (!dex_pass(q, sp, st[PD_TAB_DEX].filter))
      continue;
    if (idx < first) {
      idx++;
      continue;
    }
    if (drawn >= shown)
      break;
    int ry = listY + drawn * rowH;
    bool on = idx == st[PD_TAB_DEX].sel;
    if (on)
      ui_surface_round_fill(s, listX, ry - 2 * u, listW - 4 * u, rowH - 2 * u, 3 * u, 0xFFF0C0, 255);
    char name[48];
    pd_species_name(g, sp, name, sizeof name);
    char num[12];
    snprintf(num, sizeof num, "%03d", sp);
    ui_surface_text(s, listX + 4 * u, ry, num, 0, 8 * u, on ? 0x30303A : muted(), 0, 0);
    ui_surface_text_fit(s, listX + 34 * u, ry, listW - 40 * u, name, 0, 9 * u, on ? 0x30303A : text(), 0);
    if (pd_dex_caught(q, sp))
      ui_surface_text(s, listX + listW - 16 * u, ry, "*", 0, 9 * u, green(), 0, 0);
    add_hit(listX, ry - 2 * u, listW - 4 * u, rowH - 2 * u, 40 + idx);
    idx++;
    drawn++;
  }
  int px = x + w * 44 / 100;
  int pw = w - (px - x) - 6 * u;
  panel(s, px, listY, pw, h - (listY - y) - 8 * u);
  int sp = st[PD_TAB_DEX].detail;
  if (sp > 0 && sp <= q->dexCount) {
    char name[48];
    pd_species_name(g, sp, name, sizeof name);
    ui_surface_text_fit(s, px + 8 * u, listY + 6 * u, pw - 16 * u, name, 1, 12 * u, text(), 0);
    int t1 = 0, t2 = 0;
    pd_species_type_pair(g, sp, &t1, &t2);
    char types[80];
    if (t2 > 0 && t2 != t1)
      snprintf(types, sizeof types, "%s / %s", pd_type_name(g, t1), pd_type_name(g, t2));
    else
      snprintf(types, sizeof types, "%s", pd_type_name(g, t1));
    ui_surface_text(s, px + 8 * u, listY + 24 * u, types, 0, 9 * u, accent(), 0, 0);
    ui_surface_text(s, px + 8 * u, listY + 42 * u, pd_dex_caught(q, sp) ? "CAUGHT" : pd_dex_seen(q, sp) ? "SEEN" : "UNKNOWN",
                    0, 9 * u, muted(), 0, 0);
    struct pd_dex_evolution evo[6];
    int en = pd_dex_evolutions(g, sp, evo, 6);
    int ty = listY + 58 * u;
    ui_surface_text(s, px + 8 * u, ty, "EVOLVE", 0, 8 * u, accent(), 0, 0);
    ty += 12 * u;
    for (int i = 0; i < en && i < 3 && ty < listY + 100 * u; i++) {
      char n2[48];
      pd_species_name(g, evo[i].to, n2, sizeof n2);
      ui_surface_text_fit(s, px + 12 * u, ty, pw - 20 * u, n2, 0, 8 * u, text(), 0);
      ty += 11 * u;
    }
    struct pd_level_move lm[6];
    int mn = pd_dex_level_moves(g, sp, lm, 6);
    ty += 2 * u;
    ui_surface_text(s, px + 8 * u, ty, "MOVES", 0, 8 * u, accent(), 0, 0);
    ty += 12 * u;
    for (int i = 0; i < mn && i < 4 && ty < listY + 150 * u; i++) {
      char mv[48];
      pd_move_name(g, lm[i].move, mv, sizeof mv);
      char row[80];
      snprintf(row, sizeof row, "L%d %s", lm[i].level, mv);
      ui_surface_text_fit(s, px + 12 * u, ty, pw - 20 * u, row, 0, 7 * u, text(), 0);
      ty += 10 * u;
    }
    ui_surface_text(s, px + 8 * u, listY + 164 * u, "AREA: current map only", 0, 7 * u, muted(), 0, 0);
  } else
    ui_surface_text(s, px + 8 * u, listY + 8 * u, "SELECT A SPECIES", 0, 9 * u, muted(), 0, 0);
}

/* ---- MAP --------------------------------------------------------------------------------- */
static void map_fly_open(void) {
  const char *why = NULL;
  flyN = pd_core_fly_places(flyRows, 32, &why);
  if (flyN <= 0) {
    say(why ? why : "No places to FLY to yet");
    return;
  }
  flyPick = 0;
}
static void draw_fly_picker(struct ui_surface *s, int x, int y, int w, int h) {
  if (flyPick < 0 || flyN <= 0)
    return;
  const int u = ui_kit_scale();
  const int pw = w * 4 / 5, ph = h * 4 / 5;
  const int px = x + (w - pw) / 2, py = y + (h - ph) / 2;
  ui_surface_round_fill(s, px + 3 * u, py + 4 * u, pw, ph, 6 * u, 0x000000, 180);
  panel(s, px, py, pw, ph);
  ui_surface_text(s, px + 10 * u, py + 8 * u, "FLY TO", 0, 11 * u, accent(), 0, 0);
  if (flyPick >= flyN)
    flyPick = flyN - 1;
  int vis = flyN > 8 ? 8 : flyN;
  flyFirst = flyPick - vis / 2;
  if (flyFirst < 0)
    flyFirst = 0;
  if (flyFirst > flyN - vis)
    flyFirst = flyN - vis;
  for (int i = 0; i < vis; i++) {
    int row = flyFirst + i;
    const int ry = py + 34 * u + i * 22 * u;
    const bool on = row == flyPick;
    if (on)
      ui_surface_round_fill(s, px + 6 * u, ry - 2 * u, pw - 12 * u, 20 * u, 3 * u, 0xFFF0C0, 255);
    ui_surface_text_fit(s, px + 12 * u, ry, pw - 24 * u, flyRows[row], 0, 10 * u, on ? 0x30303A : text(), 0);
    add_hit(px + 6 * u, ry - 2 * u, pw - 12 * u, 20 * u, 420 + row);
  }
  ui_surface_text(s, px + 10 * u, py + ph - 16 * u, "A FLY   B CANCEL", 0, 8 * u, muted(), 0, 0);
}
static void draw_map(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  panel(s, x, y, w, h);
  title(s, x, y, w, "MAP");
  const char *place = q && g ? pd_mapsec_name(g, q->mapsec) : "";
  ui_surface_text_fit(s, x + 10 * u, y + 30 * u, w - 20 * u, place && *place ? place : "UNKNOWN", 0, 11 * u,
                      text(), 0);
  int mapY = y + 54 * u, mapH = h - 100 * u;
  ui_surface_round_fill(s, x + 10 * u, mapY, w - 20 * u, mapH, 3 * u, dark() ? 0x223A24 : 0xBCD8B0, 255);
  const struct pd_map_art *art = g ? pd_map_art(g) : NULL;
  int page = 0, tx = -1, ty = -1;
  if (q && g)
    pd_map_player_tile(g, q, &page, &tx, &ty);
  if (art && art->ok && page >= 0 && page < art->pages) {
    int dw = w - 20 * u, dh = mapH;
    for (int yy = 0; yy < dh; yy++) {
      int sy = yy * art->h / dh;
      for (int xx = 0; xx < dw; xx++) {
        int sx = xx * art->w / dw;
        uint32_t p = art->page[page][sy * art->w + sx];
        if (p != PD_MAP_CLEAR)
          ui_surface_fill_rect(s, x + 10 * u + xx, mapY + yy, 1, 1, p & 0xFFFFFF, 255);
      }
    }
  } else {
    for (int gy = 0; gy < 5; gy++)
      for (int gx = 0; gx < 9; gx++) {
        int cw = (w - 20 * u) / 9, chh = mapH / 5;
        uint32_t c = ((gx + gy) & 1) ? (dark() ? 0x2C4A2E : 0xA8C89C) : (dark() ? 0x365838 : 0xC4DEB8);
        ui_surface_fill_rect(s, x + 10 * u + gx * cw, mapY + gy * chh, cw - u, chh - u, c, 255);
      }
  }
  int cx = x + 10 * u + (w - 20 * u) / 2, cy = mapY + mapH / 2;
  if (art && art->ok && tx >= 0 && ty >= 0) {
    int cw = (w - 20 * u) / 30, chh = mapH / 20;
    cx = x + 10 * u + tx * cw + cw / 2;
    cy = mapY + ty * chh + chh / 2;
  }
  ui_surface_fill_circle(s, cx, cy, 4 * u, red(), 255);
  ui_surface_text(s, x + 10 * u, mapY + mapH - 14 * u, "PLACES", 0, 8 * u, muted(), 0, 0);
  int by = y + h - 38 * u;
  ui_surface_text(s, x + 10 * u, by, "FLY", 0, 10 * u, accent(), 0, 0);
  ui_surface_text(s, x + 90 * u, by, "TAKE OFF", 0, 10 * u, accent(), 0, 0);
  ui_surface_text(s, x + 210 * u, by, "PLACES", 0, 10 * u, accent(), 0, 0);
  add_hit(x + 6 * u, by - 3 * u, 76 * u, 20 * u, 400);
  add_hit(x + 86 * u, by - 3 * u, 110 * u, 20 * u, 401);
  add_hit(x + 206 * u, by - 3 * u, 90 * u, 20 * u, 402);
  draw_msg(s, x, y + h - 16 * u, w);
}

/* ---- GUIDE ------------------------------------------------------------------------------- */
static void draw_guide(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_game *g = pd_core_game();
  const struct pd_guide *gd = g ? pd_guide_for(g) : NULL;
  panel(s, x, y, w, h);
  title(s, x, y, w, "GUIDE");
  if (!gd || gd->pageCount <= 0) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "NO GUIDE FOR THIS GAME", 0, 10 * u, muted(), 0, 0);
    return;
  }
  int listX = x + 8 * u, listY = y + 30 * u, listW = w * 30 / 100;
  int rowH = 18 * u;
  int first = st[PD_TAB_GUIDE].scroll / rowH;
  int shown = (h - 40 * u) / rowH;
  if (st[PD_TAB_GUIDE].sel < st[PD_TAB_GUIDE].scroll / rowH)
    st[PD_TAB_GUIDE].scroll = st[PD_TAB_GUIDE].sel * rowH;
  if (st[PD_TAB_GUIDE].sel >= st[PD_TAB_GUIDE].scroll / rowH + shown)
    st[PD_TAB_GUIDE].scroll = (st[PD_TAB_GUIDE].sel - shown + 1) * rowH;
  int drawn = 0;
  for (int i = 0; i < gd->pageCount && drawn < shown; i++) {
    if (i < first) {
      drawn++;
      continue;
    }
    int ry = listY + (drawn - first) * rowH;
    bool on = i == st[PD_TAB_GUIDE].sel;
    if (on)
      ui_surface_round_fill(s, listX, ry - 2 * u, listW, rowH - 2 * u, 3 * u, 0xFFF0C0, 255);
    ui_surface_text_fit(s, listX + 4 * u, ry, listW - 8 * u, gd->pages[i].title, 0, 8 * u,
                        on ? 0x30303A : text(), 0);
    add_hit(listX, ry - 2 * u, listW, rowH - 2 * u, 500 + i);
    drawn++;
  }
  int px = x + w * 34 / 100;
  int pw = w - (px - x) - 8 * u;
  panel(s, px, listY, pw, h - (listY - y) - 8 * u);
  int page = st[PD_TAB_GUIDE].detail;
  if (page >= 0 && page < gd->pageCount) {
    const struct pd_guide_page *p = &gd->pages[page];
    ui_surface_text_fit(s, px + 8 * u, listY + 6 * u, pw - 16 * u, p->title, 1, 11 * u, text(), 0);
    int ty = listY + 26 * u;
    for (int si = 0; si < p->count && ty < y + h - 24 * u; si++) {
      const struct pd_guide_section *sec = &p->sections[si];
      ui_surface_text_fit(s, px + 8 * u, ty, pw - 16 * u, sec->heading, 0, 9 * u, accent(), 0);
      ty += 14 * u;
      for (int ei = 0; ei < sec->count && ty < y + h - 24 * u; ei++) {
        const struct pd_guide_entry *e = &sec->entries[ei];
        bool have = pd_guide_has(g, pd_core_snapshot(), e);
        ui_surface_text_fit(s, px + 10 * u, ty, pw - 20 * u, e->title, 0, 8 * u, have ? green() : text(), 0);
        ty += 12 * u;
        if (e->hint && ty < y + h - 20 * u) {
          ui_surface_text_fit(s, px + 16 * u, ty, pw - 28 * u, e->hint, 2, 7 * u, muted(), 0);
          ty += 9 * u;
        }
      }
      ty += 3 * u;
    }
  } else
    ui_surface_text(s, px + 8 * u, listY + 8 * u, "SELECT A PAGE", 0, 9 * u, muted(), 0, 0);
}

/* ---- BATTLE ------------------------------------------------------------------------------ */
static int type_effect(const struct pd_game *g, int move, int t1, int t2) {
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
  for (int i = 0; i < n; i++) {
    if (ch[i].atk != mt || (ch[i].def != t1 && ch[i].def != t2))
      continue;
    pct = pct * ch[i].pct / 10;
  }
  return pct;
}
static void draw_battle(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  panel(s, x, y, w, h);
  title(s, x, y, w, "BATTLE");
  if (!q || !q->inBattle) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "NO BATTLE", 0, 10 * u, muted(), 0, 0);
    return;
  }
  int cardW = (w - 24 * u) / 2;
  for (int i = 0; i < 2; i++) {
    const struct pd_battle_mon *b = &q->battlers[i];
    int bx = x + 8 * u + i * (cardW + 8 * u);
    panel(s, bx, y + 28 * u, cardW, 84 * u);
    if (b->species) {
      char name[48];
      pd_species_name(g, b->species, name, sizeof name);
      ui_surface_text_fit(s, bx + 6 * u, y + 33 * u, cardW - 12 * u, name, 0, 10 * u, text(), 0);
      char lv[32];
      snprintf(lv, sizeof lv, "L%d  HP %d/%d", b->level, b->hp, b->maxHp);
      ui_surface_text(s, bx + 6 * u, y + 48 * u, lv, 0, 8 * u, muted(), 0, 0);
      int frac = b->maxHp > 0 ? b->hp * 255 / b->maxHp : 0;
      ui_surface_fill_rect(s, bx + 6 * u, y + 60 * u, cardW - 12 * u, 4 * u, 0x303840, 255);
      ui_surface_fill_rect(s, bx + 6 * u, y + 60 * u, (cardW - 12 * u) * frac / 255, 4 * u,
                           frac > 127 ? green() : frac > 50 ? 0xE8C040 : red(), 255);
      ui_surface_text(s, bx + 6 * u, y + 70 * u, pd_type_name(g, b->type1), 0, 8 * u, accent(), 0, 0);
    } else
      ui_surface_text(s, bx + 6 * u, y + 40 * u, "-", 0, 10 * u, muted(), 0, 0);
  }
  const struct pd_battle_mon *me = &q->battlers[0];
  const struct pd_battle_mon *foe = &q->battlers[1];
  int my = y + 120 * u;
  ui_surface_text(s, x + 10 * u, my, "MOVES", 0, 9 * u, accent(), 0, 0);
  my += 16 * u;
  for (int i = 0; i < PD_NUM_MOVES && me->moves[i]; i++) {
    char mv[48];
    pd_move_name(g, me->moves[i], mv, sizeof mv);
    ui_surface_text_fit(s, x + 12 * u, my, w - 80 * u, mv, 0, 9 * u, text(), 0);
    int e = type_effect(g, me->moves[i], foe->type1, foe->type2);
    char eff[16];
    snprintf(eff, sizeof eff, "x%d.%d", e / 10, e % 10);
    ui_surface_text(s, x + w - 60 * u, my, eff, 0, 8 * u, e > 10 ? green() : e < 10 ? red() : muted(), 0, 0);
    my += 16 * u;
  }
  ui_surface_text(s, x + 10 * u, y + h - 40 * u, "INFO", 0, 9 * u, accent(), 0, 0);
  ui_surface_text(s, x + 80 * u, y + h - 40 * u, "SUGGESTIONS", 0, 9 * u, accent(), 0, 0);
  add_hit(x + 6 * u, y + h - 44 * u, 68 * u, 20 * u, 600);
  add_hit(x + 76 * u, y + h - 44 * u, 120 * u, 20 * u, 601);
}

/* ---- BOXES / CARD / STATES / NUZLOCKE ----------------------------------------------------- */
static void draw_boxes(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  struct pd_ui *ui = pd_core_ui();
  const struct pd_boxes *b = ui ? ui->boxes : NULL;
  panel(s, x, y, w, h);
  title(s, x, y, w, "BOXES");
  if (!b || !b->ok) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "PC BOXES NOT READ YET", 0, 10 * u, muted(), 0, 0);
    return;
  }
  int box = ui->boxShown;
  if (box < 0 || box >= b->boxCount) box = 0;
  ui_surface_text(s, x + 10 * u, y + 30 * u, b->names[box], 0, 10 * u, text(), 0, 0);
  int gridY = y + 50 * u, cols = 6, rows = 5;
  int cw = (w - 20 * u) / cols, ch = (h - 80 * u) / rows;
  for (int i = 0; i < rows * cols; i++) {
    int gx = x + 10 * u + (i % cols) * cw, gy = gridY + (i / cols) * ch;
    ui_surface_round_fill(s, gx, gy, cw - 2 * u, ch - 2 * u, 2 * u, fill2(), 255);
    if (i < PD_BOX_SLOTS && b->has[i]) {
      char name[32];
      pd_species_name(pd_core_game(), b->mons[i].species, name, sizeof name);
      ui_surface_text_fit(s, gx + 3 * u, gy + 4 * u, cw - 6 * u, name, 0, 7 * u, text(), 0);
    }
    boxHits[i][0] = gx;
    boxHits[i][1] = gy;
  }
  boxHitN = rows * cols;
}

static void draw_card(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_game *g = pd_core_game();
  struct pd_card_info c;
  panel(s, x, y, w, h);
  title(s, x, y, w, "TRAINER CARD");
  if (!pd_card_info(g, pd_core_snapshot(), &c)) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "NO CARD FOR THIS GAME", 0, 10 * u, muted(), 0, 0);
    return;
  }
  char name[32];
  int n = c.nameLen < 8 ? c.nameLen : 8;
  for (int i = 0; i < n; i++) name[i] = (char)c.name[i];
  name[n] = 0;
  ui_surface_text_fit(s, x + 12 * u, y + 32 * u, w - 24 * u, name, 1, 12 * u, text(), 0);
  char line[128];
  snprintf(line, sizeof line, "ID %05d   %02d:%02d   $%ld", c.trainerId, c.hours, c.minutes, c.money);
  ui_surface_text_fit(s, x + 12 * u, y + 52 * u, w - 24 * u, line, 0, 9 * u, muted(), 0);
  snprintf(line, sizeof line, "BADGES %d/8   STARS %d   DEX %d", __builtin_popcount((unsigned)c.badges), c.stars,
           c.dexCaught);
  ui_surface_text_fit(s, x + 12 * u, y + 70 * u, w - 24 * u, line, 0, 9 * u, muted(), 0);
  snprintf(line, sizeof line, "LINK %d-%d   TRADES %d   BATTLE POINTS %d", c.linkWins, c.linkLosses, c.trades,
           c.battlePoints);
  ui_surface_text_fit(s, x + 12 * u, y + 88 * u, w - 24 * u, line, 0, 9 * u, muted(), 0);
}

static void draw_states(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_host_info *host = pd_core_host_info();
  panel(s, x, y, w, h);
  title(s, x, y, w, "STATES");
  if (!host || !host->hasStates) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "SAVE STATES NOT AVAILABLE", 0, 10 * u, muted(), 0, 0);
    return;
  }
  for (int i = 0; i < PD_STATE_SLOTS; i++) {
    int col = i % 5, row = i / 5;
    int sw = (w - 24 * u) / 5, sh = (h - 40 * u) / 2;
    int sx = x + 8 * u + col * sw, sy = y + 30 * u + row * sh;
    bool used = host->slots[i].used;
    ui_surface_round_fill(s, sx, sy, sw - 4 * u, sh - 6 * u, 3 * u, used ? fill2() : fill(), 255);
    char label[32];
    snprintf(label, sizeof label, "SLOT %d", i + 1);
    ui_surface_text(s, sx + 4 * u, sy + 2 * u, label, 0, 8 * u, used ? text() : muted(), 0, 0);
    if (used) {
      ui_surface_text(s, sx + 4 * u, sy + 14 * u, host->slots[i].when, 0, 7 * u, muted(), 0, 0);
      if (host->slots[i].thumb) {
        int tw = sw - 10 * u, th = tw * 2 / 3;
        for (int yy = 0; yy < th; yy++)
          for (int xx = 0; xx < tw; xx++) {
            int tx = xx * PD_STATE_THUMB_W / tw, ty = yy * PD_STATE_THUMB_H / th;
            uint32_t p = host->slots[i].thumb[ty * PD_STATE_THUMB_W + tx] & 0xFFFFFF;
            ui_surface_fill_rect(s, sx + 4 * u + xx, sy + 24 * u + yy, 1, 1, p, 255);
          }
      }
    }
    stateHits[i][0] = sx;
    stateHits[i][1] = sy;
  }
  stateHitN = PD_STATE_SLOTS;
}

static void draw_nuzlocke(struct ui_surface *s, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_host_info *host = pd_core_host_info();
  panel(s, x, y, w, h);
  title(s, x, y, w, "NUZLOCKE");
  if (!host || !host->nuzlockeSupported || !host->nuzRun) {
    ui_surface_text(s, x + 12 * u, y + 34 * u, "NUZLOCKE IS OFF", 0, 10 * u, muted(), 0, 0);
    return;
  }
  const struct pd_nuz_run *r = host->nuzRun;
  ui_surface_text(s, x + 10 * u, y + 30 * u, host->nuzAreaName, 0, 10 * u, accent(), 0, 0);
  char line[64];
  snprintf(line, sizeof line, "ALIVE %d   DEAD %d   AREAS %d", pd_nuz_alive(r), pd_nuz_dead(r), r->encCount);
  ui_surface_text(s, x + 10 * u, y + 46 * u, line, 0, 9 * u, muted(), 0, 0);
  int ry = y + 68 * u;
  for (int i = 0; i < r->encCount && i < 12 && ry < y + h - 16 * u; i++) {
    const struct pd_nuz_encounter *e = &r->enc[i];
    snprintf(line, sizeof line, "%s  %s", e->areaName, e->outcome == PD_NUZ_CAUGHT ? "CAUGHT" : e->outcome == PD_NUZ_MISSED ? "MISSED" : "OPEN");
    ui_surface_text_fit(s, x + 12 * u, ry, w - 24 * u, line, 0, 9 * u,
                        e->outcome == PD_NUZ_CAUGHT ? green() : e->outcome == PD_NUZ_MISSED ? red() : text(), 0);
    ry += 15 * u;
  }
}

void companion_tabs_open(int tab) {
  (void)tab;
  msg[0] = 0;
  msgUntil = 0;
}
void companion_tabs_drag(int dy) {
  if (!dy)
    return;
  int tab = 0;
  (void)tab;
}

void companion_tabs_draw(struct ui_surface *s, int tab, int x, int y, int w, int h) {
  hitN = 0;
  boxHitN = stateHitN = guideHitN = 0;
  if (tab == PD_TAB_BAG)
    draw_items(s, x, y, w, h);
  else if (tab == PD_TAB_DEX)
    draw_dex(s, x, y, w, h);
  else if (tab == PD_TAB_MAP)
    draw_map(s, x, y, w, h);
  else if (tab == PD_TAB_GUIDE)
    draw_guide(s, x, y, w, h);
  else if (tab == PD_TAB_BATTLE)
    draw_battle(s, x, y, w, h);
  else if (tab == PD_TAB_BOXES)
    draw_boxes(s, x, y, w, h);
  else if (tab == PD_TAB_CARD)
    draw_card(s, x, y, w, h);
  else if (tab == PD_TAB_STATES)
    draw_states(s, x, y, w, h);
  else if (tab == PD_TAB_NUZLOCKE)
    draw_nuzlocke(s, x, y, w, h);
  draw_item_picker(s, x, y, w, h);
  if (tab == PD_TAB_MAP)
    draw_fly_picker(s, x, y, w, h);
}

bool companion_tabs_keys(int tab, int dir, bool accept, bool back) {
  if (flyPick >= 0) {
    if (back) {
      flyPick = -1;
      return true;
    }
    if (dir) {
      flyPick = (flyPick + dir + flyN) % (flyN ? flyN : 1);
      return true;
    }
    if (accept) {
      if (pd_core_fly_to(flyPick)) {
        say("Flying...");
        flyPick = -1;
      } else {
        say("That place can't be flown to now");
      }
      return true;
    }
    return true;
  }
  if (itemPick >= 0) {
    if (back) {
      itemPick = -1;
      return true;
    }
    if (dir) {
      itemPick = (itemPick + dir + itemTargets.count) % (itemTargets.count ? itemTargets.count : 1);
      return true;
    }
    if (accept) {
      item_apply_pick(itemPick);
      return true;
    }
    return true;
  }
  if (back)
    return false;
  if (tab == PD_TAB_BAG || tab == PD_TAB_DEX || tab == PD_TAB_GUIDE) {
    struct tab_state *t = &st[tab];
    const struct pd_snapshot *q = pd_core_snapshot();
    int n = 1;
    if (tab == PD_TAB_DEX && q)
      n = q->dexCount;
    else if (tab == PD_TAB_GUIDE) {
      const struct pd_game *g = pd_core_game();
      const struct pd_guide *gd = g ? pd_guide_for(g) : NULL;
      n = gd ? gd->pageCount : 1;
    } else if (tab == PD_TAB_BAG && q) {
      n = 0;
      for (int p = 0; p < PD_POCKET_COUNT; p++)
        n += q->bag[p].count;
    }
    if (dir) {
      t->sel = (t->sel + dir + n) % (n ? n : 1);
      if (tab == PD_TAB_DEX || tab == PD_TAB_GUIDE)
        t->detail = t->sel;
    }
    if (accept && (tab == PD_TAB_DEX || tab == PD_TAB_GUIDE))
      t->detail = t->sel;
    return true;
  }
  if (tab == PD_TAB_BATTLE) {
    if (accept)
      say("Battle pane toggled");
    return true;
  }
  return false;
}

bool companion_tabs_pointer(int tab, int x, int y, bool click) {
  if (!click)
    return false;
  for (int i = 0; i < hitN; i++)
    if (x >= hit[i][0] && x < hit[i][0] + hit[i][2] && y >= hit[i][1] && y < hit[i][1] + hit[i][3]) {
      int id = hit[i][4];
      if (id >= 420 && id < 452) {
        flyPick = id - 420;
        if (pd_core_fly_to(flyPick)) {
          say("Flying...");
          flyPick = -1;
        } else {
          say("That place can't be flown to now");
        }
        return true;
      }
      if (id >= 310 && id < 310 + PD_PARTY_SIZE) {
        itemPick = id - 310;
        item_apply_pick(itemPick);
        return true;
      }
      if (id == 300) item_open_pick(false);
      else if (id == 301) item_open_pick(true);
      else if (id >= 10 && id < 13) st[PD_TAB_DEX].filter = id - 10;
      else if (id >= 100 && id < 101) st[PD_TAB_BAG].filter = 0;
      else if (id >= 200 && id < 300) st[PD_TAB_BAG].sel = id - 200;
      else if (id >= 40 && id < 200) {
        st[PD_TAB_DEX].sel = id - 40;
        st[PD_TAB_DEX].detail = st[PD_TAB_DEX].sel;
      } else if (id == 400) map_fly_open();
      else if (id == 401) say(pd_core_take_off() ? "Taking off..." : "TAKE OFF is not available here");
      else if (id == 402) say("PLACES: use FLY to pick a destination");
      else if (id >= 500 && id < 600) {
        st[PD_TAB_GUIDE].sel = id - 500;
        st[PD_TAB_GUIDE].detail = st[PD_TAB_GUIDE].sel;
      } else if (id == 600 || id == 601) say("Battle pane toggled");
      return true;
    }
  if (tab == PD_TAB_BOXES)
    for (int i = 0; i < boxHitN; i++)
      if (x >= boxHits[i][0] && x < boxHits[i][0] + 40 * ui_kit_scale() && y >= boxHits[i][1] &&
          y < boxHits[i][1] + 30 * ui_kit_scale())
        return true;
  if (tab == PD_TAB_STATES)
    for (int i = 0; i < stateHitN; i++)
      if (x >= stateHits[i][0] && x < stateHits[i][0] + 100 * ui_kit_scale() && y >= stateHits[i][1] &&
          y < stateHits[i][1] + 60 * ui_kit_scale()) {
        say("STATE slot selected");
        return true;
      }
  return false;
}
