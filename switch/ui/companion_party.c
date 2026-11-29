#include "companion_party.h"

#include "pd_core_ui.h"
#include "pd_canvas.h"
#include "pd_dex.h"
#include "pd_experience.h"
#include "pd_game.h"
#include "pd_icon.h"
#include "pd_snapshot.h"
#include "pd_stats.h"
#include "pd_tables.h"
#include "pd_ui.h"
#include "ui_kit.h"

#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int cx, cy, cw, ch;
static int selected;
static int summaryFocus; // 0 content, 1 footer chips
static int chipSel;
static int learnScroll;
static bool switching;
static int slotHit[PD_PARTY_SIZE][4];
static int chipHit[8][4];
static int chipCount;
static int chipKind[8]; // 0 page, 1 SWITCH, 2 TAKE, 3 EVOLVE
static bool takeAvail, evoAvail;
static char note[96];
static Uint32 noteUntil;
static int backHit[4];

static void party_say(const char *text) {
  snprintf(note, sizeof note, "%s", text ? text : "");
  noteUntil = SDL_GetTicks() + 3000;
}

static void build_chips(bool refresh) {
  const struct pd_host_info *host = pd_core_host_info();
  const struct pd_ui *ui = pd_core_ui();
  const struct pd_snapshot *s = pd_core_snapshot();
  chipCount = 0;
  if (refresh) {
    takeAvail = evoAvail = false;
    if (s && ui && ui->summarySlot >= 0 && ui->summarySlot < s->partyCount) {
      takeAvail = pd_core_party_can_take(ui->summarySlot);
      int to = 0;
      evoAvail = pd_core_party_evolve_target(ui->summarySlot, &to);
    }
  }
  for (int i = 0; i < 4; i++) { chipKind[chipCount] = 0; chipCount++; }
  if (takeAvail) chipKind[chipCount++] = 2;
  if (evoAvail) chipKind[chipCount++] = 3;
  if (host && host->canSwitchParty) chipKind[chipCount++] = 1;
}

static bool dark(void) {
  const struct pd_settings *s = pd_core_settings();
  return !s || s->darkMode;
}
static uint32_t col_text(void) { return dark() ? 0xE3E6EC : 0x404850; }
static uint32_t col_muted(void) { return dark() ? 0x8F95A3 : 0x8890A0; }
static uint32_t col_shadow(void) { return dark() ? 0x0B0D11 : 0xD6D6CE; }
static uint32_t col_accent(void) { return dark() ? 0xFF6A5C : 0xCB0707; }
static uint32_t col_panel(void) { return dark() ? 0x242932 : 0xFFFFFF; }
static uint32_t col_panel_alt(void) { return dark() ? 0x2D333E : 0xE0DFDF; }
static uint32_t col_line(void) { return dark() ? 0x465061 : 0x63737B; }

static const struct pd_party_source_palette *party_palette(void) {
  const struct pd_ui *ui = pd_core_ui();
  return ui && ui->partySource ? ui->partySource->palette : NULL;
}

static bool hit(int x, int y, const int r[4]) {
  return x >= r[0] && x < r[0] + r[2] && y >= r[1] && y < r[1] + r[3];
}

static int summary_page(const struct pd_ui *ui) {
  return ui && ui->summaryInfo ? 3 : ui && ui->summaryLearn ? 2 : ui && ui->summaryStats ? 1 : 0;
}

static void summary_set_page(struct pd_ui *ui, int page) {
  if (!ui)
    return;
  ui->summaryStats = page == 1;
  ui->summaryLearn = page == 2;
  ui->summaryInfo = page == 3;
}

static void put_rect(int r[4], int x, int y, int w, int h) {
  r[0] = x;
  r[1] = y;
  r[2] = w;
  r[3] = h;
}

static void bar(struct ui_surface *c, int x, int y, int w, int h, int frac, uint32_t fill, uint32_t fill2) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(c, x, y, w, h, h / 2, 0x000000, 255);
  if (frac < 0)
    frac = 0;
  if (frac > 255)
    frac = 255;
  const int fw = w * frac / 255;
  if (fw > 0) {
    ui_surface_round_fill(c, x + u, y + u, fw - 2 * u > 0 ? fw - 2 * u : 1, h - 2 * u, (h - 2 * u) / 2, fill, 255);
    ui_surface_round_fill(c, x + u, y + u, fw - 2 * u > 0 ? fw - 2 * u : 1, (h - 2 * u) / 2, (h - 2 * u) / 2, fill2, 255);
  }
}

static void draw_empty_slot(struct ui_surface *c, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  ui_surface_round_fill(c, x, y, w, h, 5 * u, col_panel_alt(), 255);
  ui_surface_round_stroke(c, x, y, w, h, 5 * u, 2 * u, col_line(), 255);
}

/* pd_icon draws into a pd_canvas; translate it once to the alpha surface. */
static bool mon_icon(struct ui_surface *c, const struct pd_game *g, int species, int x, int y, int scale, bool faded) {
  const int n = PD_ICON * (scale < 1 ? 1 : scale);
  uint32_t *tmp = malloc((size_t)n * n * sizeof *tmp);
  if (!tmp)
    return false;
  for (int i = 0; i < n * n; i++)
    tmp[i] = 0xFF000000u;
  struct pd_canvas pc;
  pd_canvas_init(&pc, n, n, tmp);
  const bool ok = pd_draw_mon_icon_scaled(&pc, g, species, 0, 0, scale, faded);
  if (ok)
    for (int yy = 0; yy < n; yy++)
      for (int xx = 0; xx < n; xx++) {
        const uint32_t p = tmp[yy * n + xx];
        if (p != 0xFF000000u)
          ui_surface_blend(c, x + xx, y + yy, p & 0xFFFFFFu, 255);
      }
  free(tmp);
  return ok;
}

static void draw_slot(struct ui_surface *c, int i, int x, int y, int w, int h) {
  const int u = ui_kit_scale();
  const struct pd_snapshot *s = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  if (!s || i >= s->partyCount) {
    draw_empty_slot(c, x, y, w, h);
    return;
  }
  const struct pd_mon *m = &s->party[i];
  const struct pd_ui *ui = pd_core_ui();
  const bool on = i == selected && (switching || !ui || ui->summarySlot < 0);
  const bool faint = m->hp <= 0;
  const struct pd_party_source_palette *pal = party_palette();
  uint32_t outline = on ? 0xFF7331 : 0x4A4A63;
  uint32_t light = faint ? 0xD6A521 : on ? 0xADEFFF : 0x84C6DE;
  uint32_t fill = faint ? 0xC66B10 : on ? 0x7BD6EF : 0x3994DE;
  uint32_t shade = faint ? 0xA54A00 : on ? 0x4AADCE : 0x297BB5;
  if (pal) {
    const struct pd_party_slot_colors *pc = faint ? (on ? &pal->selectedFainted : &pal->fainted)
                                                  : (on ? &pal->selected : &pal->normal);
    outline = pc->outline;
    light = pc->light;
    fill = pc->fill;
    shade = pc->shade;
  }
  ui_surface_round_fill(c, x, y, w, h, 6 * u, fill, 255);
  ui_surface_round_stroke(c, x, y, w, h, 6 * u, 3 * u, outline, 255);
  ui_surface_round_stroke(c, x + 2 * u, y + 2 * u, w - 4 * u, h - 4 * u, 4 * u, 1 * u, light, 255);
  ui_surface_round_fill(c, x + 4 * u, y + h - 10 * u, w - 8 * u, 6 * u, 3 * u, shade, 255);
  // The Poke Ball badge on the top-left corner.
  ui_surface_fill_circle(c, x + 8 * u, y + 8 * u, 5 * u, 0xE84A5F, 255);
  ui_surface_fill_circle(c, x + 8 * u, y + 8 * u, 2 * u, 0xFFFFFF, 255);
  // The icon: 32 pixels at whole scale, then the text.
  const int iconScale = u;
  const int iconSize = PD_ICON * iconScale;
  const int ix = x + 9 * u, iy = y + (h - iconSize) / 2;
  if (!mon_icon(c, g, m->species, ix, iy, iconScale, faint))
    ui_surface_fill_circle(c, ix + iconSize / 2, iy + iconSize / 2, iconSize / 3, 0xFFFFFF, 120);
  char name[48], buf[48];
  if (m->nickname[0])
    snprintf(name, sizeof name, "%s", m->nickname);
  else
    snprintf(name, sizeof name, "%s", pd_species_name(g, m->species, buf, sizeof buf));
  const int tx = ix + iconSize + 8 * u;
  ui_surface_text_fit(c, tx, y + 10 * u, x + w - tx - 10 * u, name, 0, 11 * u, col_text(), col_shadow());
  snprintf(buf, sizeof buf, "Lv %d", m->level);
  ui_surface_text(c, x + w - 10 * u - ui_surface_text_width(buf, 0, 9 * u), y + 26 * u, buf, 0, 9 * u,
                   col_text(), col_shadow(), 0);
  if (m->gender == PD_GENDER_MALE)
    ui_surface_text(c, tx, y + 26 * u, "M", 0, 8 * u, 0x3D7BD6, col_shadow(), 0);
  else if (m->gender == PD_GENDER_FEMALE)
    ui_surface_text(c, tx, y + 26 * u, "F", 0, 8 * u, 0xE0508A, col_shadow(), 0);
  const int barY = y + h - 38 * u, barW = w - (tx - x) - 10 * u;
  const int frac = m->maxHp > 0 ? m->hp * 255 / m->maxHp : 0;
  const uint32_t hp1 = frac > 128 ? 0x73FFAD : frac > 51 ? 0xFFFF39 : 0xFF7331;
  const uint32_t hp2 = frac > 128 ? 0x5AD684 : frac > 51 ? 0xCEAD08 : 0xC63900;
  uint32_t hpTop = hp1, hpMain = hp2;
  if (pal) {
    const struct pd_hp_band *band = frac > 128 ? &pal->hpGreen : frac > 51 ? &pal->hpYellow : frac > 0 ? &pal->hpRed : &pal->hpEmpty;
    hpTop = band->top;
    hpMain = band->main;
  }
  ui_surface_text(c, tx, barY - 2 * u, "HP", 0, 8 * u, 0xFFFFD652, 0x000000, 0);
  bar(c, tx + 18 * u, barY, barW - 18 * u, 10 * u, frac, hpMain, hpTop);
  snprintf(buf, sizeof buf, "%d/%d", m->hp, m->maxHp);
  ui_surface_text(c, x + w - 10 * u - ui_surface_text_width(buf, 0, 8 * u), y + h - 24 * u, buf, 0, 8 * u,
                   col_text(), col_shadow(), 0);
  const char *st = pd_status_label(m->status);
  if (st && *st)
    ui_surface_text(c, tx, y + h - 24 * u, st, 0, 8 * u, 0xFFFFD652, 0x000000, 0);
  if (m->hasHeldItem && m->heldItem) {
    char item[48];
    snprintf(item, sizeof item, "HOLD: %s", pd_item_name(g, m->heldItem));
    ui_surface_text_fit(c, tx, y + h - 48 * u, w - (tx - x) - 10 * u, item, 0, 7 * u, col_text(), col_shadow());
  }
}

static void draw_grid(struct ui_surface *c) {
  const int u = ui_kit_scale();
  const struct pd_snapshot *s = pd_core_snapshot();
  if (!s || !s->valid || s->partyCount <= 0) {
    ui_surface_text(c, cx + cw / 2, cy + ch / 2 - 10 * u, "No party data yet", 1, 13 * u, col_muted(), col_shadow(), 1);
    return;
  }
  const int gap = 8 * u;
  const int w = (cw - gap) / 2;
  const int h = (ch - 2 * gap) / 3;
  for (int i = 0; i < PD_PARTY_SIZE; i++) {
    const int x = cx + (i % 2) * (w + gap);
    const int y = cy + (i / 2) * (h + gap);
    put_rect(slotHit[i], x, y, w, h);
    draw_slot(c, i, x, y, w, h);
  }
  if (switching) {
    ui_surface_text(c, cx + cw / 2, cy + ch - 12 * u, "SWITCH: pick a Pok\u00e9mon, B cancels", 0, 9 * u,
                     col_accent(), col_shadow(), 1);
  }
}

static void draw_summary(struct ui_surface *c) {
  const int u = ui_kit_scale();
  struct pd_ui *ui = pd_core_ui();
  const struct pd_snapshot *s = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  if (!ui || !s || ui->summarySlot < 0 || ui->summarySlot >= s->partyCount) {
    if (ui)
      ui->summarySlot = -1;
    draw_grid(c);
    return;
  }
  const int slot = ui->summarySlot;
  const struct pd_mon *m = &s->party[slot];
  char buf[64], name[48];
  if (m->nickname[0])
    snprintf(name, sizeof name, "%s", m->nickname);
  else
    snprintf(name, sizeof name, "%s", pd_species_name(g, m->species, buf, sizeof buf));
  const int headerH = 100 * u;
  ui_surface_round_fill(c, cx, cy, cw, headerH, 5 * u, col_panel(), 255);
  ui_surface_round_stroke(c, cx, cy, cw, headerH, 5 * u, 2 * u, col_line(), 255);
  const int iconScale = u;
  const int iconSize = PD_ICON * iconScale;
  mon_icon(c, g, m->species, cx + 10 * u, cy + (headerH - iconSize) / 2, iconScale, m->hp <= 0);
  const int tx = cx + iconSize + 22 * u;
  ui_surface_text(c, tx, cy + 8 * u, name, 1, 15 * u, col_text(), col_shadow(), 0);
  snprintf(buf, sizeof buf, "Lv %d", m->level);
  ui_surface_text(c, tx, cy + 30 * u, buf, 0, 10 * u, col_text(), col_shadow(), 0);
  int t1 = 0, t2 = 0;
  pd_species_type_pair(g, m->species, &t1, &t2);
  snprintf(buf, sizeof buf, "%s%s%s", pd_type_name(g, t1), t2 && t2 != t1 ? " / " : "", t2 && t2 != t1 ? pd_type_name(g, t2) : "");
  ui_surface_text(c, tx + 60 * u, cy + 30 * u, buf, 0, 9 * u, col_muted(), col_shadow(), 0);
  const int hbW = cw / 2 - 14 * u;
  const int frac = m->maxHp > 0 ? m->hp * 255 / m->maxHp : 0;
  const struct pd_party_source_palette *pal = party_palette();
  uint32_t hpTop = frac > 128 ? 0x73FFAD : frac > 51 ? 0xFFFF39 : 0xFF7331;
  uint32_t hpMain = frac > 128 ? 0x5AD684 : frac > 51 ? 0xCEAD08 : 0xC63900;
  if (pal) {
    const struct pd_hp_band *band = frac > 128 ? &pal->hpGreen : frac > 51 ? &pal->hpYellow : frac > 0 ? &pal->hpRed : &pal->hpEmpty;
    hpTop = band->top;
    hpMain = band->main;
  }
  ui_surface_text(c, tx, cy + 48 * u, "HP", 0, 8 * u, 0xFFFFD652, 0x000000, 0);
  bar(c, tx + 20 * u, cy + 49 * u, hbW, 10 * u, frac, hpMain, hpTop);
  snprintf(buf, sizeof buf, "%d/%d", m->hp, m->maxHp);
  ui_surface_text(c, tx + hbW + 24 * u, cy + 48 * u, buf, 0, 8 * u, col_text(), col_shadow(), 0);
  if (m->hasHeldItem && m->heldItem) {
    snprintf(buf, sizeof buf, "HOLD: %s", pd_item_name(g, m->heldItem));
    ui_surface_text_fit(c, tx, cy + 66 * u, cw - (tx - cx) - 12 * u, buf, 0, 8 * u, col_text(), col_shadow());
  }

  if (m->hasExperience) {
    struct pd_exp xp;
    if (g && !g->hackMaps && pd_retail_exp_progress(m->species, m->level, m->experience, 100, &xp)) {
      ui_surface_text(c, tx, cy + 82 * u, "EXP", 0, 8 * u, 0xFFFFD652, 0x000000, 0);
      bar(c, tx + 24 * u, cy + 83 * u, hbW, 8 * u, xp.filled, 0x4A90D9, 0x9BD4FF);
      snprintf(buf, sizeof buf, "%lu", (unsigned long)m->experience);
      ui_surface_text(c, tx + hbW + 28 * u, cy + 82 * u, buf, 0, 8 * u, col_text(), col_shadow(), 0);
    } else {
      snprintf(buf, sizeof buf, "EXP %lu", (unsigned long)m->experience);
      ui_surface_text_fit(c, tx, cy + 82 * u, cw - (tx - cx) - 12 * u, buf, 0, 8 * u, col_text(), col_shadow());
    }
  }

  const int footerH = 30 * u;
  const int bodyY = cy + headerH + 6 * u;
  const int bodyH = ch - headerH - footerH - 10 * u;
  build_chips(false);
  static const char *labels[8] = {"MOVES", "STATS", "LEARN", "INFO", "TAKE", "EVOLVE", "SWITCH", ""};
  static const int labelFor[4] = {0, 1, 2, 3};
  int chipW = (cw - (chipCount - 1) * 5 * u) / chipCount;
  for (int i = 0; i < chipCount; i++) {
    const int x = cx + i * (chipW + 5 * u), y = cy + ch - footerH;
    put_rect(chipHit[i], x, y, chipW, footerH);
    const bool on = summaryFocus == 1 && i == chipSel;
    ui_surface_round_fill(c, x, y, chipW, footerH - 4 * u, 4 * u, on ? col_panel() : col_panel_alt(), 255);
    ui_surface_round_stroke(c, x, y, chipW, footerH - 4 * u, 4 * u, 2 * u, on ? col_accent() : col_line(), 255);
    const char *label = chipKind[i] == 0 ? labels[labelFor[i]] : chipKind[i] == 1 ? "SWITCH" : chipKind[i] == 2 ? "TAKE" : "EVOLVE";
    ui_surface_text(c, x + chipW / 2, y + 7 * u, label, 0, 9 * u, on ? col_accent() : col_text(),
                     col_shadow(), 1);
  }
  if (note[0] && SDL_GetTicks() < noteUntil)
    ui_surface_text_fit(c, cx + 8 * u, cy + ch - footerH - 15 * u, cw - 16 * u, note, 0, 8 * u, col_accent(), col_shadow());

  if (ui->summaryInfo) {
    const int rowH = 17 * u;
    int row = 0;
    char species[40];
    snprintf(buf, sizeof buf, "SPECIES  %s", pd_species_name(g, m->species, species, sizeof species));
    ui_surface_text_fit(c, cx + 8 * u, bodyY + row++ * rowH, cw - 16 * u, buf, 0, 9 * u, col_text(), col_shadow());
    if (m->stats.hasNature && m->stats.nature >= 0 && m->stats.nature < 25) {
      snprintf(buf, sizeof buf, "NATURE  %s", pd_nature_names[m->stats.nature]);
      ui_surface_text_fit(c, cx + 8 * u, bodyY + row++ * rowH, cw - 16 * u, buf, 0, 9 * u, col_text(), col_shadow());
    }
    snprintf(buf, sizeof buf, "HELD ITEM  %s", m->hasHeldItem ? (m->heldItem ? pd_item_name(g, m->heldItem) : "NONE") : "-");
    ui_surface_text_fit(c, cx + 8 * u, bodyY + row++ * rowH, cw - 16 * u, buf, 0, 9 * u, col_text(), col_shadow());
    if (m->hasFriendship) {
      snprintf(buf, sizeof buf, "FRIENDSHIP  %d", m->friendship);
      ui_surface_text_fit(c, cx + 8 * u, bodyY + row++ * rowH, cw - 16 * u, buf, 0, 9 * u, col_text(), col_shadow());
    }
    if (m->hasExperience) {
      snprintf(buf, sizeof buf, "EXPERIENCE  %lu", (unsigned long)m->experience);
      ui_surface_text_fit(c, cx + 8 * u, bodyY + row++ * rowH, cw - 16 * u, buf, 0, 9 * u, col_text(), col_shadow());
    }
    snprintf(buf, sizeof buf, "STATUS  %s", m->hp <= 0 ? "FAINTED" : (*pd_status_label(m->status) ? pd_status_label(m->status) : "OK"));
    ui_surface_text_fit(c, cx + 8 * u, bodyY + row++ * rowH, cw - 16 * u, buf, 0, 9 * u, col_text(), col_shadow());
  } else if (ui->summaryLearn) {
    static struct pd_level_move moves[40];
    int n = g ? pd_dex_level_moves(g, m->species, moves, 40) : -1;
    if (n < 0)
      n = 0;
    const int rowH = 13 * u;
    const int visible = bodyH / rowH;
    if (learnScroll > n - visible)
      learnScroll = n - visible > 0 ? n - visible : 0;
    for (int i = 0; i < visible && learnScroll + i < n; i++) {
      const struct pd_level_move *lm = &moves[learnScroll + i];
      char mn[40];
      snprintf(buf, sizeof buf, "Lv %d", lm->level);
      ui_surface_text(c, cx + 8 * u, bodyY + i * rowH, buf, 0, 8 * u, col_muted(), col_shadow(), 0);
      ui_surface_text_fit(c, cx + 54 * u, bodyY + i * rowH, cw - 60 * u, pd_move_name(g, lm->move, mn, sizeof mn),
                      0, 9 * u, col_text(), col_shadow());
    }
    if (!n)
      ui_surface_text(c, cx + 8 * u, bodyY, "No learnset data for this game", 0, 10 * u, col_muted(), col_shadow(), 0);
  } else if (ui->summaryStats) {
    static const char *const names[6] = {"HP", "ATK", "DEF", "SP. ATK", "SP. DEF", "SPEED"};
    const int rowH = 17 * u;
    for (int i = 0; i < 6; i++) {
      const int x = cx + 8 * u + (i % 2) * (cw / 2);
      const int y = bodyY + (i / 2) * rowH;
      ui_surface_text(c, x, y, names[i], 0, 8 * u, col_muted(), col_shadow(), 0);
      if (m->stats.valid)
        snprintf(buf, sizeof buf, "%d", m->stats.values[i]);
      else
        snprintf(buf, sizeof buf, "-");
      ui_surface_text(c, x + cw / 2 - 16 * u - ui_surface_text_width(buf, 0, 9 * u), y, buf, 0, 9 * u,
                       col_text(), col_shadow(), 0);
      if (m->stats.valid && m->stats.hasIvs) {
        snprintf(buf, sizeof buf, "IV %d", m->stats.ivs[i]);
        ui_surface_text(c, x + cw / 2 - 70 * u, y, buf, 0, 7 * u, col_muted(), col_shadow(), 0);
      }
    }
    if (!m->stats.valid)
      ui_surface_text(c, cx + 8 * u, bodyY + 4 * rowH, "Stats not available for this game", 0, 9 * u,
                       col_muted(), col_shadow(), 0);
  } else {
    const int rowH = 17 * u;
    for (int i = 0; i < PD_NUM_MOVES; i++) {
      const int y = bodyY + i * rowH;
      if (!m->moves[i]) {
        ui_surface_text(c, cx + 8 * u, y, "-", 0, 8 * u, col_muted(), col_shadow(), 0);
        continue;
      }
      char mn[40];
      snprintf(buf, sizeof buf, "%s", pd_move_name(g, m->moves[i], mn, sizeof mn));
      ui_surface_text_fit(c, cx + 8 * u, y, cw / 2, buf, 0, 10 * u, col_text(), col_shadow());
      const int ty = pd_move_type(g, m->moves[i]);
      snprintf(buf, sizeof buf, "%s", pd_type_name(g, ty));
      ui_surface_text(c, cx + cw / 2 + 8 * u, y, buf, 0, 8 * u, col_muted(), col_shadow(), 0);
      snprintf(buf, sizeof buf, "PP %d", m->pp[i]);
      ui_surface_text(c, cx + cw - 8 * u - ui_surface_text_width(buf, 0, 8 * u), y, buf, 0, 8 * u, col_text(),
                       col_shadow(), 0);
    }
  }
  if (switching && s) {
    // The switch target grid takes the body; draw it as an overlay.
    const int gap = 6 * u;
    const int sw = (cw - gap) / 2, sh = (bodyH - 2 * gap) / 3;
    for (int i = 0; i < s->partyCount && i < PD_PARTY_SIZE; i++) {
      const int x = cx + (i % 2) * (sw + gap), y = bodyY + (i / 2) * (sh + gap);
      put_rect(slotHit[i], x, y, sw, sh);
      const bool on = i == selected;
      ui_surface_round_fill(c, x, y, sw, sh, 4 * u, on ? 0x7BD6EF : col_panel_alt(), 235);
      ui_surface_round_stroke(c, x, y, sw, sh, 4 * u, 2 * u, on ? 0xFF7331 : col_line(), 235);
      char nm[48];
      snprintf(nm, sizeof nm, "%s", s->party[i].nickname[0] ? s->party[i].nickname : pd_species_name(g, s->party[i].species, buf, sizeof buf));
      ui_surface_text_fit(c, x + 8 * u, y + 8 * u, sw - 16 * u, nm, 0, 9 * u, col_text(), col_shadow());
      snprintf(buf, sizeof buf, "Lv %d", s->party[i].level);
      ui_surface_text(c, x + 8 * u, y + 24 * u, buf, 0, 8 * u, col_text(), col_shadow(), 0);
    }
  }
}

void companion_party_open(void) {
  const struct pd_ui *ui = pd_core_ui();
  selected = ui && ui->summarySlot >= 0 ? ui->summarySlot : 0;
  if (selected < 0 || selected >= PD_PARTY_SIZE)
    selected = 0;
  summaryFocus = 1;
  chipSel = ui ? summary_page(ui) : 0;
  if (chipSel < 0 || chipSel > 3)
    chipSel = 0;
  learnScroll = 0;
  switching = false;
  note[0] = 0;
  build_chips(true);
}

void companion_party_close(void) {
  struct pd_ui *ui = pd_core_ui();
  if (ui)
    ui->summarySlot = -1;
  switching = false;
}

void companion_party_draw(struct ui_surface *c, int x, int y, int w, int h) {
  cx = x;
  cy = y;
  cw = w;
  ch = h;
  struct pd_ui *ui = pd_core_ui();
  if (ui && ui->summarySlot >= 0)
    draw_summary(c);
  else
    draw_grid(c);
}

bool companion_party_keys(int dx, int dy, bool accept, bool back) {
  struct pd_ui *ui = pd_core_ui();
  const struct pd_snapshot *s = pd_core_snapshot();
  if (!ui || !s)
    return false;
  build_chips(false);
  if (back) {
    if (switching) {
      switching = false;
      return true;
    }
    if (ui->summarySlot >= 0) {
      ui->summarySlot = -1;
      summaryFocus = 0;
      return true;
    }
    return false;
  }
  if (ui->summarySlot < 0) {
    if (dx || dy) {
      const int col = selected % 2, row = selected / 2;
      int nc = col, nr = row;
      if (dx > 0) nc = 1;
      if (dx < 0) nc = 0;
      if (dy > 0) nr = row < 2 ? row + 1 : 0;
      if (dy < 0) nr = row > 0 ? row - 1 : 2;
      selected = nr * 2 + nc;
      if (selected >= s->partyCount)
        selected = s->partyCount > 0 ? s->partyCount - 1 : 0;
    }
    if (accept && s->partyCount > 0) {
      ui->summarySlot = selected;
      ui->summaryStats = ui->summaryLearn = ui->summaryInfo = false;
      summaryFocus = 1;
      chipSel = 0;
      learnScroll = 0;
      build_chips(true);
      return true;
    }
    return true;
  }
  if (switching) {
    if (dx || dy) {
      const int col = selected % 2, row = selected / 2;
      int nc = col, nr = row;
      if (dx > 0) nc = 1;
      if (dx < 0) nc = 0;
      if (dy > 0) nr = row < 2 ? row + 1 : 0;
      if (dy < 0) nr = row > 0 ? row - 1 : 2;
      selected = nr * 2 + nc;
      if (selected >= s->partyCount)
        selected = s->partyCount > 0 ? s->partyCount - 1 : 0;
    }
    if (accept && selected != ui->summarySlot) {
      if (pd_core_party_swap(ui->summarySlot, selected)) {
        ui->summarySlot = selected;
        ui->summaryStats = ui->summaryLearn = ui->summaryInfo = false;
      }
      switching = false;
      return true;
    }
    return true;
  }
  if (summaryFocus == 1) {
    if (dx) {
      chipSel += dx > 0 ? 1 : -1;
      if (chipSel < 0) chipSel = chipCount - 1;
      if (chipSel >= chipCount) chipSel = 0;
      if (chipKind[chipSel] == 0) {
        summary_set_page(ui, chipSel);
        if (ui->summaryLearn)
          learnScroll = 0;
      }
    } else if (dy > 0) {
      summaryFocus = 0;
    } else if (accept) {
      if (chipKind[chipSel] == 1) {
        switching = true;
        selected = ui->summarySlot;
      } else if (chipKind[chipSel] == 2) {
        party_say(pd_core_item_take(ui->summarySlot));
        build_chips(true);
      } else if (chipKind[chipSel] == 3) {
        party_say(pd_core_party_evolve(ui->summarySlot));
        build_chips(true);
      } else {
        summary_set_page(ui, chipSel);
        if (ui->summaryLearn)
          learnScroll = 0;
      }
    }
    return true;
  }
  // Content focus: up goes to the chips; otherwise the LEARN list scrolls.
  if (dy < 0) {
    summaryFocus = 1;
    return true;
  }
  if (ui->summaryLearn && dy) {
    learnScroll += dy;
    if (learnScroll < 0)
      learnScroll = 0;
  }
  if (accept) {
    summaryFocus = 1;
    return true;
  }
  return true;
}

bool companion_party_pointer(int x, int y, bool click) {
  if (!click)
    return false;
  struct pd_ui *ui = pd_core_ui();
  const struct pd_snapshot *s = pd_core_snapshot();
  if (!ui || !s)
    return false;
  if (ui->summarySlot < 0 || switching) {
    for (int i = 0; i < s->partyCount && i < PD_PARTY_SIZE; i++)
      if (hit(x, y, slotHit[i])) {
        selected = i;
        if (switching) {
          if (i != ui->summarySlot && pd_core_party_swap(ui->summarySlot, i))
            ui->summarySlot = i;
          switching = false;
        } else {
          ui->summarySlot = i;
          ui->summaryStats = ui->summaryLearn = ui->summaryInfo = false;
          summaryFocus = 1;
          chipSel = 0;
          build_chips(true);
        }
        return true;
      }
    return false;
  }
  build_chips(false);
  for (int i = 0; i < chipCount; i++)
    if (hit(x, y, chipHit[i])) {
      chipSel = i;
      if (chipKind[i] == 1) {
        switching = true;
        selected = ui->summarySlot;
      } else if (chipKind[i] == 2) {
        party_say(pd_core_item_take(ui->summarySlot));
        build_chips(true);
      } else if (chipKind[i] == 3) {
        party_say(pd_core_party_evolve(ui->summarySlot));
        build_chips(true);
      } else {
        summary_set_page(ui, i);
        summaryFocus = 1;
      }
      return true;
    }
  if (x >= cx && x < cx + cw && y >= cy && y < cy + ch) {
    summaryFocus = 0;
    return true;
  }
  return false;
}

void companion_party_drag(int dx, int dy) {
  (void)dx;
  const struct pd_ui *ui = pd_core_ui();
  if (!ui || ui->summarySlot < 0 || !ui->summaryLearn || !dy)
    return;
  const int rowH = 13 * ui_kit_scale();
  learnScroll -= dy / (rowH > 0 ? rowH : 1);
  if (learnScroll < 0)
    learnScroll = 0;
}
