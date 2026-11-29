#include "companion_settings.h"

#include "cheat_prompt.h"
#include "hud_ui.h"
#include "pd_cheats.h"
#include "pd_core_ui.h"
#include "pd_game.h"
#include "pd_snapshot.h"
#include "pd_style.h"
#include "pd_tables.h"
#include "pd_tr.h"
#include "pd_ui.h"
#include "pd_ui_internal.h"
#include "switch_host.h"
#include "ui_kit.h"

#include <stdio.h>
#include <string.h>

enum sid {
  S_NONE = 0,
  S_PLACE, S_MONEY,
  S_FF, S_FF_SPEED, S_FF_MODE, S_GAME_SPEED, S_SCENE0, S_SCENE1, S_SCENE2, S_SCENE3, S_SCENE4, S_REWIND,
  S_VOLUME, S_MUTE,
  S_WILD, S_AUTORUN, S_RUNINDOORS, S_REUSABLE_TMS, S_INSTANT_TEXT, S_TRADE_EVOS, S_NUZLOCKE, S_CHEATS,
  S_VIEW, S_AUTO_ZOOM, S_HUD, S_HUD_LAYOUT, S_HUD_LOOK, S_HUD_SIZE, S_HUD_SHOW, S_PERF, S_STATUS_BAR, S_PAD_SIZE, S_PAD_OPACITY, S_FILTER, S_QUICK_MENU, S_FONT,
  S_DARK, S_THEME,
  S_BATTLE_INFO, S_HINTS, S_BATTLE_VIEW, S_ONE_TAP, S_BATTLE_STYLE,
  S_FLY_STYLE, S_FLIGHT_AREA, S_FLY_ON,
  S_TAB_BAR, S_LANGUAGE, S_RESET,
  S_OPEN_PAGE = 200,
  S_CHEAT_BUILTIN = 300, S_CHEAT_CUSTOM = 400, S_CHEAT_TYPE = 500, S_CHEAT_CODE, S_CHEAT_NAME,
  S_CHEAT_COMMIT, S_CHEAT_CANCEL,
  S_COUNT = 600
};

enum cpage {
  CP_HOME, CP_TAB_BAR, CP_GAME_BUTTONS, CP_HOTKEYS, CP_SHADERS, CP_HUD, CP_QUICK_MENU, CP_TOUCH,
  CP_SPEED, CP_DISPLAY, CP_CHEATS, CP_ADD_CODE, CP_TWEAKS, CP_PARTNERS, CP_HELP, CP_COUNT
};
static const char *const PAGE_NAMES[CP_COUNT] = {
  "SETTINGS", "TAB BAR", "GAME BUTTONS", "HOTKEYS", "SHADERS", "HUD", "QUICK MENU", "TOUCH CONTROLS",
  "SPEED OPTIONS", "DISPLAY OPTIONS", "CHEATS", "ADD CODE", "TWEAKS", "PARTNERS", "HELP"
};
static int page;

struct row { int id; const char *group; const char *label; };
static struct row rows[96];
static int rowCount, selected, scroll;
static bool userScrolled;
static int cx, cy, cw, ch;
static int rowHit[96][4];
static int tabHit[8][4], tabCount;
static int modalHit[16][4];
static int cheatType;
static char cheatCode[PD_CHEAT_CODE];
static char cheatName[PD_CHEAT_NAME];
static char sheetMessage[96];

enum modal_kind { MODAL_NONE, MODAL_PICK, MODAL_TABS, MODAL_HUD, MODAL_CONFIRM };
static int modal;
static int modalId, modalSel;
static char modalTitle[48];
static const char *pickText[24];
static int pickValue[24];
static int pickCount;
static char pickBuf[24][40];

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
static uint32_t col_selected(void) { return dark() ? 0x353C49 : 0xFFFFFF; }

static bool *bool_of(int id, struct pd_settings *s) {
  switch (id) {
  case S_REWIND: return &s->rewind;
  case S_MUTE: return &s->gameMuted;
  case S_WILD: return &s->wildOff;
  case S_AUTORUN: return &s->autoRun;
  case S_RUNINDOORS: return &s->runIndoors;
  case S_REUSABLE_TMS: return &s->reusableTms;
  case S_INSTANT_TEXT: return &s->instantText;
  case S_TRADE_EVOS: return &s->tradeEvos;
  case S_CHEATS: return &s->cheats;
  case S_AUTO_ZOOM: return &s->autoZoom;
  case S_HUD: return &s->hud;
  case S_PERF: return &s->showPerf;
  case S_FILTER: return &s->lcdFilter;
  case S_QUICK_MENU: return &s->quickGrid;
  case S_DARK: return &s->darkMode;
  case S_BATTLE_INFO: return &s->noBattleInfo;
  case S_HINTS: return &s->hideHints;
  case S_BATTLE_VIEW: return &s->battleInfoFirst;
  case S_ONE_TAP: return &s->oneTapMoves;
  case S_BATTLE_STYLE: return &s->battleGen5;
  case S_FLY_STYLE: return &s->flyClassic;
  case S_FLIGHT_AREA: return &s->flightAnywhere;
  case S_FF_MODE: return &s->ffNormal;
  default: return NULL;
  }
}

static void add_row(int id, const char *group, const char *label) {
  if (rowCount < (int)(sizeof rows / sizeof rows[0]))
    rows[rowCount++] = (struct row){id, group, label};
}

static bool first_of_group(int i) {
  return i == 0 || strcmp(rows[i].group, rows[i - 1].group) != 0;
}

static void add_page(int cp) {
  add_row(S_OPEN_PAGE + cp, "SETTINGS", PAGE_NAMES[cp]);
}

static void build_rows(void) {
  const struct pd_settings *s = pd_core_settings();
  const struct pd_host_info *h = pd_core_host_info();
  rowCount = 0;
  if (page == CP_HOME) {
    add_row(S_PLACE, "GAME", "PLACE");
    add_row(S_MONEY, "GAME", "MONEY");
    add_page(CP_TAB_BAR);
    add_page(CP_GAME_BUTTONS);
    add_page(CP_HOTKEYS);
    add_page(CP_SHADERS);
    add_page(CP_HUD);
    add_page(CP_QUICK_MENU);
    add_page(CP_TOUCH);
    add_page(CP_SPEED);
    add_page(CP_DISPLAY);
    add_page(CP_CHEATS);
    add_page(CP_ADD_CODE);
    add_page(CP_TWEAKS);
    add_page(CP_PARTNERS);
    add_page(CP_HELP);
  } else if (page == CP_TAB_BAR) {
    add_row(S_TAB_BAR, "TAB BAR", "TAB BAR");
    add_row(S_LANGUAGE, "TAB BAR", "LANGUAGE");
  } else if (page == CP_GAME_BUTTONS) {
    static const char *const names[] = {"A", "B", "L", "R", "START", "SELECT", "D-PAD", "L2", "R2"};
    for (int i = 0; i < 9; i++)
      add_row(S_NONE, "GAME BUTTONS", names[i]);
  } else if (page == CP_HOTKEYS) {
    static const char *const names[] = {"SAVE STATE", "LOAD STATE", "UNDO SAVE", "UNDO LOAD", "SLOT NEXT", "SLOT PREV",
      "FF HOLD", "FF TOGGLE", "SPEED CYCLE", "SLOWMO HOLD", "REWIND HOLD", "ZOOM", "SOFT RESET", "EXIT GAME",
      "QUICK MENU", "COMPANION", "MUTE", "FREE FLIGHT"};
    for (int i = 0; i < 18; i++)
      add_row(S_NONE, "HOTKEYS", names[i]);
  } else if (page == CP_SHADERS) {
    add_row(S_FILTER, "SHADERS", "FILTER");
    add_row(S_DARK, "SHADERS", "DARK MODE");
  } else if (page == CP_HUD && h && h->hasHud) {
    add_row(S_HUD, "HUD", "HUD");
    add_row(S_HUD_LAYOUT, "HUD", "LAYOUT");
    add_row(S_HUD_LOOK, "HUD", "LOOK");
    add_row(S_HUD_SIZE, "HUD", "SIZE");
    add_row(S_HUD_SHOW, "HUD", "SHOW");
  } else if (page == CP_QUICK_MENU) {
    if (h && h->hasQuickMenu)
      add_row(S_QUICK_MENU, "QUICK MENU", "STYLE");
    add_row(S_NONE, "QUICK MENU", "ACTIONS");
  } else if (page == CP_TOUCH) {
    static const char *const names[] = {"SHOW", "LAYOUT", "SIZE", "LOOK", "OPACITY", "HAPTICS", "EDIT LAYOUT"};
    for (int i = 0; i < 7; i++)
      add_row(S_NONE, "TOUCH CONTROLS", names[i]);
    add_row(S_PAD_SIZE, "TOUCH CONTROLS", "PAD SIZE");
    add_row(S_PAD_OPACITY, "TOUCH CONTROLS", "PAD OPACITY");
  } else if (page == CP_SPEED) {
    add_row(S_FF, "FF / SPEED", "FF");
    add_row(S_FF_SPEED, "FF / SPEED", "FF SPEED");
    add_row(S_FF_MODE, "FF / SPEED", "FF MODE");
    add_row(S_REWIND, "FF / SPEED", "REWIND");
    add_row(S_GAME_SPEED, "SPEED", "GAME SPEED");
    add_row(S_SCENE0, "SCENE SPEEDS", "BATTLE");
    add_row(S_SCENE1, "SCENE SPEEDS", "TEXT");
    add_row(S_SCENE2, "SCENE SPEEDS", "MENU");
    add_row(S_SCENE3, "SCENE SPEEDS", "BIKE");
    add_row(S_SCENE4, "SCENE SPEEDS", "SURF");
  } else if (page == CP_DISPLAY) {
    if (h && h->hasExpand) add_row(S_VIEW, "SCREEN", "VIEW");
    if (h && h->hasExpand) add_row(S_AUTO_ZOOM, "SCREEN", "AUTO ZOOM IN");
    add_row(S_PERF, "SCREEN", "FPS / CPU");
    add_row(S_FONT, "SCREEN", "FONT");
    add_row(S_STATUS_BAR, "SCREEN", "STATUS BAR");
    if (h && h->hasDisplayFilter) add_row(S_FILTER, "SCREEN", "FILTER");
    add_row(S_THEME, "SCREEN", "THEME");
    add_row(S_DARK, "SCREEN", "DARK MODE");
  } else if (page == CP_CHEATS) {
    add_row(S_CHEATS, "CHEATS", "MASTER SWITCH");
    if (!pd_cheats_gba()) {
      add_row(S_NONE, "CHEATS", "START A GBA GAME");
    } else {
      for (int i = 0; i < pd_cheats_builtin_count(); i++)
        if (pd_cheats_builtin_available(i))
          add_row(S_CHEAT_BUILTIN + i, "BUILT-IN", pd_cheats_builtin_name(i));
      for (int i = 0; i < pd_cheats_count() && rowCount < 90; i++)
        add_row(S_CHEAT_CUSTOM + i, "CODES", pd_cheats_name(i));
      if (!pd_cheats_count())
        add_row(S_NONE, "CODES", "NO CODES YET");
    }
    add_page(CP_ADD_CODE);
  } else if (page == CP_ADD_CODE) {
    add_row(S_CHEAT_TYPE, "ADD CODE", "TYPE");
    add_row(S_CHEAT_CODE, "ADD CODE", "CODE");
    add_row(S_CHEAT_NAME, "ADD CODE", "NAME");
    add_row(S_CHEAT_COMMIT, "ADD CODE", "ADD CODE");
    add_row(S_CHEAT_CANCEL, "ADD CODE", "CANCEL");
  } else if (page == CP_TWEAKS) {
    if (h && h->wildSupported) add_row(S_WILD, "GAMEPLAY", "WILD ENCOUNTERS");
    add_row(S_AUTORUN, "GAMEPLAY", "AUTO-RUN");
    add_row(S_RUNINDOORS, "GAMEPLAY", "RUN INDOORS");
    add_row(S_REUSABLE_TMS, "GAMEPLAY", "REUSABLE TMS");
    add_row(S_INSTANT_TEXT, "GAMEPLAY", "INSTANT TEXT");
    add_row(S_TRADE_EVOS, "GAMEPLAY", "TRADE EVOS");
    add_row(S_NUZLOCKE, "GAMEPLAY", "NUZLOCKE");
    add_row(S_CHEATS, "GAMEPLAY", "CHEATS");
  } else if (page == CP_PARTNERS) {
    add_row(S_NONE, "PARTNERS", "PAIR");
    add_row(S_NONE, "PARTNERS", "PARTNERS");
    add_row(S_NONE, "PARTNERS", "RELAY");
  } else if (page == CP_HELP) {
    add_row(S_NONE, "HELP", "DOCSREADER");
    add_row(S_NONE, "HELP", "CONTROLS");
  }
  if (selected >= rowCount)
    selected = rowCount - 1;
  if (selected < 0)
    selected = 0;
  (void)s;
}

static void value_of(int id, char *out, size_t n) {
  struct pd_settings *s = pd_core_settings();
  const struct pd_host_info *h = pd_core_host_info();
  const struct pd_snapshot *q = pd_core_snapshot();
  const struct pd_game *g = pd_core_game();
  out[0] = 0;
  if (id == S_NONE) {
    snprintf(out, n, "N/A");
    return;
  }
  if (id >= S_OPEN_PAGE && id < S_OPEN_PAGE + CP_COUNT) {
    if (!s)
      return;
    switch (id - S_OPEN_PAGE) {
    case CP_TAB_BAR: snprintf(out, n, "EDIT"); break;
    case CP_GAME_BUTTONS: case CP_HOTKEYS: case CP_PARTNERS: case CP_HELP: break;
    case CP_ADD_CODE: snprintf(out, n, "OPEN"); break;
    case CP_SHADERS: snprintf(out, n, "%s", switch_host_lcd() ? "LCD" : "OFF"); break;
    case CP_HUD: snprintf(out, n, "%s", s->hud ? "ON" : "OFF"); break;
    case CP_QUICK_MENU: snprintf(out, n, "%s", s->quickGrid ? "GRID" : "RING"); break;
    case CP_TOUCH: snprintf(out, n, "AUTO"); break;
    case CP_SPEED: snprintf(out, n, "%s", PD_GAME_SPEEDS[s->gameSpeed]); break;
    case CP_DISPLAY: snprintf(out, n, "%s", pd_view_name(pd_view_of(s, h && h->expandGame))); break;
    case CP_CHEATS: snprintf(out, n, "%s", pd_cheats_master() ? "ON" : "OFF"); break;
    case CP_TWEAKS: snprintf(out, n, "%s", s->autoRun ? "ON" : "OFF"); break;
    default: break;
    }
    return;
  }
  if (id >= S_CHEAT_BUILTIN && id < S_CHEAT_BUILTIN + 32) {
    int i = id - S_CHEAT_BUILTIN;
    snprintf(out, n, "%s", pd_cheats_builtin_available(i) ? (pd_cheats_builtin_on(i) ? "ON" : "OFF") : "N/A");
    return;
  }
  if (id >= S_CHEAT_CUSTOM && id < S_CHEAT_CUSTOM + 128) {
    int i = id - S_CHEAT_CUSTOM;
    snprintf(out, n, "%s", pd_cheats_enabled(i) ? "ON" : "OFF");
    return;
  }
  if (id == S_CHEAT_TYPE) {
    static const char *const types[4] = {"AUTO", "GAMESHARK", "ACTION REPLAY", "CODEBREAKER"};
    snprintf(out, n, "%s", types[cheatType < 0 || cheatType > 3 ? 0 : cheatType]);
    return;
  }
  if (id == S_CHEAT_CODE) {
    snprintf(out, n, "%s", cheatCode[0] ? "SET" : "TYPE");
    return;
  }
  if (id == S_CHEAT_NAME) {
    snprintf(out, n, "%s", cheatName[0] ? cheatName : "OPTIONAL");
    return;
  }
  if (!s)
    return;
  switch (id) {
  case S_PLACE: {
    const char *p = q && g ? pd_mapsec_name(g, q->mapsec) : "";
    snprintf(out, n, "%s", p && *p ? p : "-");
    break;
  }
  case S_MONEY:
    if (q && q->money >= 0)
      snprintf(out, n, "$%ld", q->money);
    else
      snprintf(out, n, "-");
    break;
  case S_FF: snprintf(out, n, "%s", pd_core_ff_on() ? "ON" : "OFF"); break;
  case S_FF_SPEED: {
    int v = switch_host_ff_speed();
    static const char *const lab[PD_FF_CHOICES] = {"2x", "3x", "4x", "5x", "6x", "8x", "10x", "MAX"};
    int idx = PD_FF_CHOICES - 1;
    for (int i = 0; i < PD_FF_CHOICES; i++)
      if (PD_FF_SPEEDS[i] == v) idx = i;
    snprintf(out, n, "%s", lab[idx]);
    break;
  }
  case S_FF_MODE: snprintf(out, n, "%s", s->ffNormal ? "NORMAL" : "SMART"); break;
  case S_GAME_SPEED: snprintf(out, n, "%s", PD_GAME_SPEEDS[s->gameSpeed]); break;
  case S_SCENE0: case S_SCENE1: case S_SCENE2: case S_SCENE3: case S_SCENE4:
    snprintf(out, n, "%s", PD_SCENE_SPEEDS[s->sceneSpeed[id - S_SCENE0]]);
    break;
  case S_REWIND: snprintf(out, n, "%s", switch_host_rewind() ? "ON" : "OFF"); break;
  case S_VOLUME: snprintf(out, n, "%d%%", s->gameVolume); break;
  case S_MUTE: snprintf(out, n, "%s", s->gameMuted ? "ON" : "OFF"); break;
  case S_WILD: snprintf(out, n, "%s", s->wildOff ? "OFF" : "ON"); break;
  case S_AUTORUN: snprintf(out, n, "%s", s->autoRun ? "ON" : "OFF"); break;
  case S_RUNINDOORS: snprintf(out, n, "%s", s->runIndoors ? "ON" : "OFF"); break;
  case S_REUSABLE_TMS: snprintf(out, n, "%s", s->reusableTms ? "ON" : "OFF"); break;
  case S_INSTANT_TEXT: snprintf(out, n, "%s", s->instantText ? "ON" : "OFF"); break;
  case S_TRADE_EVOS: snprintf(out, n, "%s", s->tradeEvos ? "ON" : "OFF"); break;
  case S_NUZLOCKE: snprintf(out, n, "%s", h && h->nuzlockeOn ? "ON" : "OFF"); break;
  case S_CHEATS: snprintf(out, n, "%s", pd_cheats_master() ? "ON" : "OFF"); break;
  case S_VIEW: snprintf(out, n, "%s", pd_view_name(pd_view_of(s, h && h->expandGame))); break;
  case S_AUTO_ZOOM: snprintf(out, n, "%s", s->autoZoom ? "ON" : "OFF"); break;
  case S_HUD: snprintf(out, n, "%s", s->hud ? "ON" : "OFF"); break;
  case S_HUD_LAYOUT: snprintf(out, n, "%s", pd_hud_layout_name(s->hudLayout)); break;
  case S_HUD_LOOK: snprintf(out, n, "%s", pd_hud_look_name(s->hudLook)); break;
  case S_HUD_SIZE: snprintf(out, n, "%s", pd_hud_size_name(s->hudSize)); break;
  case S_HUD_SHOW: {
    int shown = PD_HUD_PARTS;
    for (int i = 0; i < PD_HUD_PARTS; i++)
      if (s->hudHidden & (1 << i)) shown--;
    snprintf(out, n, "%d/%d", shown, PD_HUD_PARTS);
    break;
  }
  case S_PERF: snprintf(out, n, "%s", s->showPerf ? "ON" : "OFF"); break;
  case S_STATUS_BAR: snprintf(out, n, "%s", hud_ui_status_name()); break;
  case S_PAD_SIZE: snprintf(out, n, "%d%%", hud_ui_pad_size()); break;
  case S_PAD_OPACITY: snprintf(out, n, "%d%%", hud_ui_pad_opacity()); break;
  case S_FILTER: snprintf(out, n, "%s", switch_host_lcd() ? "LCD" : "OFF"); break;
  case S_FONT: snprintf(out, n, "%s", ui_kit_font_mode() ? "PIXEL OPERATOR" : "PIXEL SMALL"); break;
  case S_QUICK_MENU: snprintf(out, n, "%s", s->quickGrid ? "GRID" : "RING"); break;
  case S_DARK: snprintf(out, n, "%s", s->darkMode ? "ON" : "OFF"); break;
  case S_THEME: {
    const char *name = pd_themes[0].label;
    for (int i = 0; i < pd_theme_count; i++)
      if (pd_themes[i].id == s->theme) name = pd_themes[i].label;
    snprintf(out, n, "%s", name);
    break;
  }
  case S_BATTLE_INFO: snprintf(out, n, "%s", s->noBattleInfo ? "OFF" : "ON"); break;
  case S_HINTS: snprintf(out, n, "%s", s->hideHints ? "OFF" : "ON"); break;
  case S_BATTLE_VIEW: snprintf(out, n, "%s", s->battleInfoFirst ? "INFO" : "BUTTONS"); break;
  case S_ONE_TAP: snprintf(out, n, "%s", s->oneTapMoves ? "ON" : "OFF"); break;
  case S_BATTLE_STYLE: snprintf(out, n, "%s", s->battleGen5 ? "GEN 5" : "GEN 4"); break;
  case S_FLY_STYLE: snprintf(out, n, "%s", s->flyClassic ? "CLASSIC" : "SCENIC"); break;
  case S_FLIGHT_AREA: snprintf(out, n, "%s", s->flightAnywhere ? "ANYWHERE" : "VISITED"); break;
  case S_FLY_ON: {
    static const char *const v[4] = {"BIRD", "AIR BALLOON", "HELICOPTER", "ZEPPELIN"};
    int i = s->flightVehicle;
    if (i < 0 || i > 3) i = 0;
    snprintf(out, n, "%s", v[i]);
    break;
  }
  case S_TAB_BAR: snprintf(out, n, "EDIT"); break;
  case S_LANGUAGE: {
    char tmp[64];
    pd_lang_label(s->language, tmp, sizeof tmp);
    snprintf(out, n, "%s", tmp);
    break;
  }
  case S_RESET: snprintf(out, n, "DEFAULTS"); break;
  default: break;
  }
}

static void open_pick(int id) {
  struct pd_settings *s = pd_core_settings();
  if (!s)
    return;
  modal = MODAL_PICK;
  modalId = id;
  modalSel = 0;
  pickCount = 0;
  switch (id) {
  case S_FF_SPEED: {
    static const char *const lab[PD_FF_CHOICES] = {"2x", "3x", "4x", "5x", "6x", "8x", "10x", "MAX"};
    const int cur = switch_host_ff_speed();
    for (int i = 0; i < PD_FF_CHOICES; i++) {
      pickText[i] = lab[i];
      pickValue[i] = PD_FF_SPEEDS[i];
      if (PD_FF_SPEEDS[i] == cur) modalSel = i;
    }
    pickCount = PD_FF_CHOICES;
    snprintf(modalTitle, sizeof modalTitle, "FF SPEED");
    break;
  }
  case S_GAME_SPEED:
    for (int i = 0; i < PD_GAME_SPEED_COUNT; i++) pickText[i] = PD_GAME_SPEEDS[i];
    pickCount = PD_GAME_SPEED_COUNT;
    modalSel = s->gameSpeed;
    snprintf(modalTitle, sizeof modalTitle, "GAME SPEED");
    break;
  case S_SCENE0: case S_SCENE1: case S_SCENE2: case S_SCENE3: case S_SCENE4: {
    for (int i = 0; i < PD_SCENE_SPEED_COUNT; i++) pickText[i] = PD_SCENE_SPEEDS[i];
    pickCount = PD_SCENE_SPEED_COUNT;
    modalSel = s->sceneSpeed[id - S_SCENE0];
    snprintf(modalTitle, sizeof modalTitle, "SCENE SPEED");
    break;
  }
  case S_VOLUME:
    for (int i = 0; i < 5; i++) {
      snprintf(pickBuf[i], sizeof pickBuf[i], "%d%%", (i + 1) * 20);
      pickText[i] = pickBuf[i];
    }
    pickCount = 5;
    modalSel = s->gameVolume / 20 - 1;
    if (modalSel < 0) modalSel = 0;
    if (modalSel > 4) modalSel = 4;
    snprintf(modalTitle, sizeof modalTitle, "GAME VOLUME");
    break;
  case S_VIEW:
    for (int i = 0, n = pd_view_count(pd_core_host_info() && pd_core_host_info()->expandGame); i < n; i++)
      pickText[i] = pd_view_name(i);
    pickCount = pd_view_count(pd_core_host_info() && pd_core_host_info()->expandGame);
    modalSel = pd_view_of(s, pd_core_host_info() && pd_core_host_info()->expandGame);
    snprintf(modalTitle, sizeof modalTitle, "VIEW");
    break;
  case S_HUD_LAYOUT:
    for (int i = 0; i < PD_HUD_LAYOUTS; i++) pickText[i] = pd_hud_layout_name(i);
    pickCount = PD_HUD_LAYOUTS;
    modalSel = s->hudLayout;
    snprintf(modalTitle, sizeof modalTitle, "HUD LAYOUT");
    break;
  case S_HUD_LOOK:
    for (int i = 0; i < PD_HUD_LOOKS; i++) pickText[i] = pd_hud_look_name(i);
    pickCount = PD_HUD_LOOKS;
    modalSel = s->hudLook;
    snprintf(modalTitle, sizeof modalTitle, "HUD LOOK");
    break;
  case S_HUD_SIZE:
    for (int i = 0; i < PD_HUD_SIZES; i++) pickText[i] = pd_hud_size_name(i);
    pickCount = PD_HUD_SIZES;
    modalSel = s->hudSize;
    snprintf(modalTitle, sizeof modalTitle, "HUD SIZE");
    break;
  case S_THEME: {
    int n = 0;
    for (int i = 0; i < pd_theme_count && n < 20; i++) {
      if (pd_themes[i].seasonal) continue;
      pickText[n] = pd_themes[i].label;
      pickValue[n] = pd_themes[i].id;
      if (pd_themes[i].id == s->theme) modalSel = n;
      n++;
    }
    pickCount = n;
    snprintf(modalTitle, sizeof modalTitle, "THEME");
    break;
  }
  case S_LANGUAGE:
    pickText[0] = "AUTO";
    pickValue[0] = PD_LANG_AUTO;
    for (int i = 0; i < PD_LANGS; i++) {
      pickText[i + 1] = pd_lang_name(i);
      pickValue[i + 1] = i;
    }
    pickCount = PD_LANGS + 1;
    modalSel = s->language < 0 ? 0 : s->language + 1;
    snprintf(modalTitle, sizeof modalTitle, "LANGUAGE");
    break;
  case S_FLY_ON:
    pickText[0] = "BIRD"; pickText[1] = "AIR BALLOON"; pickText[2] = "HELICOPTER"; pickText[3] = "ZEPPELIN";
    pickCount = 4;
    modalSel = s->flightVehicle >= 0 && s->flightVehicle < 4 ? s->flightVehicle : 0;
    snprintf(modalTitle, sizeof modalTitle, "FLY ON");
    break;
  default:
    modal = MODAL_NONE;
    break;
  }
}

static void apply_pick(void) {
  struct pd_settings *s = pd_core_settings();
  if (!s || modalSel < 0 || modalSel >= pickCount)
    return;
  switch (modalId) {
  case S_FF_SPEED: switch_host_set_ff_speed(pickValue[modalSel]); break;
  case S_GAME_SPEED: s->gameSpeed = modalSel; break;
  case S_SCENE0: case S_SCENE1: case S_SCENE2: case S_SCENE3: case S_SCENE4: s->sceneSpeed[modalId - S_SCENE0] = modalSel; break;
  case S_VOLUME: s->gameVolume = (modalSel + 1) * 20; break;
  case S_VIEW: pd_view_set(s, modalSel, pd_core_host_info() && pd_core_host_info()->expandGame); break;
  case S_HUD_LAYOUT: s->hudLayout = modalSel; break;
  case S_HUD_LOOK: s->hudLook = modalSel; break;
  case S_HUD_SIZE: s->hudSize = modalSel; break;
  case S_THEME: s->theme = pickValue[modalSel]; break;
  case S_LANGUAGE: s->language = pickValue[modalSel]; break;
  case S_FLY_ON: s->flightVehicle = modalSel; break;
  default: break;
  }
  pd_core_settings_apply();
}

static void activate(int id) {
  struct pd_settings *s = pd_core_settings();
  const struct pd_host_info *h = pd_core_host_info();
  if (!s)
    return;
  if (id >= S_OPEN_PAGE && id < S_OPEN_PAGE + CP_COUNT) {
    page = id - S_OPEN_PAGE;
    selected = 0;
    scroll = 0;
    userScrolled = false;
    sheetMessage[0] = 0;
    if (page == CP_ADD_CODE)
      cheatCode[0] = cheatName[0] = 0;
    build_rows();
    return;
  }
  if (id >= S_CHEAT_BUILTIN && id < S_CHEAT_BUILTIN + 32) {
    if (pd_cheats_builtin_toggle(NULL, id - S_CHEAT_BUILTIN))
      snprintf(sheetMessage, sizeof sheetMessage, "%s", pd_cheats_builtin_on(id - S_CHEAT_BUILTIN) ? "Cheat on" : "Cheat off");
    return;
  }
  if (id >= S_CHEAT_CUSTOM && id < S_CHEAT_CUSTOM + 128) {
    if (pd_cheats_toggle(NULL, id - S_CHEAT_CUSTOM)) {
      pd_core_cheats_changed();
      snprintf(sheetMessage, sizeof sheetMessage, "Cheat toggled");
    }
    return;
  }
  if (id == S_CHEAT_TYPE) {
    cheatType = (cheatType + 1) % 4;
    return;
  }
  if (id == S_CHEAT_CODE) {
    char got[PD_CHEAT_CODE];
    if (cheat_prompt_text("CHEAT CODE", cheatCode, got, sizeof got)) {
      snprintf(cheatCode, sizeof cheatCode, "%s", got);
      snprintf(sheetMessage, sizeof sheetMessage, "Code set");
    }
    return;
  }
  if (id == S_CHEAT_NAME) {
    char got[PD_CHEAT_NAME];
    if (cheat_prompt_text("CHEAT NAME", cheatName, got, sizeof got)) {
      snprintf(cheatName, sizeof cheatName, "%s", got);
      snprintf(sheetMessage, sizeof sheetMessage, "Name set");
    }
    return;
  }
  if (id == S_CHEAT_COMMIT) {
    if (pd_cheats_add(NULL, cheatName, cheatCode, cheatType)) {
      pd_core_cheats_changed();
      snprintf(sheetMessage, sizeof sheetMessage, "%s", pd_cheats_message());
      cheatCode[0] = cheatName[0] = 0;
      page = CP_CHEATS;
      selected = 0;
      scroll = 0;
      build_rows();
    } else {
      snprintf(sheetMessage, sizeof sheetMessage, "%s", pd_cheats_message());
    }
    return;
  }
  if (id == S_CHEAT_CANCEL) {
    page = CP_CHEATS;
    selected = 0;
    scroll = 0;
    build_rows();
    return;
  }
  if (id == S_FF) {
    pd_core_toggle_ff();
    return;
  }
  if (id == S_REWIND) {
    switch_host_set_rewind(!switch_host_rewind());
    return;
  }
  if (id == S_FILTER) {
    switch_host_set_lcd(!switch_host_lcd());
    return;
  }
  if (id == S_FONT) {
    ui_kit_set_font_mode(!ui_kit_font_mode());
    snprintf(sheetMessage, sizeof sheetMessage, "%s", ui_kit_font_mode() ? "FONT: PIXEL OPERATOR" : "FONT: PIXEL SMALL");
    return;
  }
  if (id == S_TAB_BAR) {
    modal = MODAL_TABS;
    modalSel = 0;
    snprintf(modalTitle, sizeof modalTitle, "TAB BAR");
    return;
  }
  if (id == S_HUD_SHOW) {
    modal = MODAL_HUD;
    modalSel = 0;
    snprintf(modalTitle, sizeof modalTitle, "HUD SHOW");
    return;
  }
  if (id == S_PAD_SIZE) {
    hud_ui_pad_size_next();
    return;
  }
  if (id == S_PAD_OPACITY) {
    hud_ui_pad_opacity_next();
    return;
  }
  if (id == S_STATUS_BAR) {
    hud_ui_status_next();
    return;
  }
  if (id == S_RESET) {
    modal = MODAL_CONFIRM;
    modalSel = 1;
    snprintf(modalTitle, sizeof modalTitle, "RESET SETTINGS?");
    return;
  }
  if (id == S_PLACE || id == S_MONEY)
    return;
  switch (id) {
  case S_FF_SPEED: case S_GAME_SPEED: case S_SCENE0: case S_SCENE1: case S_SCENE2: case S_SCENE3: case S_SCENE4:
  case S_VOLUME: case S_VIEW: case S_HUD_LAYOUT: case S_HUD_LOOK: case S_HUD_SIZE: case S_THEME: case S_LANGUAGE: case S_FLY_ON:
    open_pick(id);
    return;
  default: break;
  }
  bool *b = bool_of(id, s);
  if (b) {
    *b = !*b;
    pd_core_settings_apply();
  }
  (void)h;
}

void companion_settings_open(void) {
  page = CP_HOME;
  build_rows();
  selected = 0;
  scroll = 0;
  userScrolled = false;
  modal = MODAL_NONE;
  modalSel = 0;
}

void companion_settings_close(void) { modal = MODAL_NONE; }

static void draw_modal(struct ui_surface *c) {
  const int u = ui_kit_scale();
  if (modal == MODAL_NONE)
    return;
  const int mw = cw * 3 / 4, mh = ch * 3 / 4;
  const int mx = cx + (cw - mw) / 2, my = cy + (ch - mh) / 2;
  ui_surface_round_fill(c, mx + 3 * u, my + 4 * u, mw, mh, 6 * u, 0x000000, 255);
  ui_surface_round_fill(c, mx, my, mw, mh, 6 * u, col_panel(), 255);
  ui_surface_round_stroke(c, mx, my, mw, mh, 6 * u, 2 * u, col_line(), 255);
  ui_surface_text(c, mx + 12 * u, my + 8 * u, modalTitle, 1, 12 * u, col_text(), col_shadow(), 0);
  if (modal == MODAL_PICK) {
    const int rowH = 16 * u;
    for (int i = 0; i < pickCount && i < 12; i++) {
      const int y = my + 32 * u + i * rowH;
      if (i == modalSel)
        ui_surface_round_fill(c, mx + 8 * u, y - 2 * u, mw - 16 * u, rowH - 2 * u, 3 * u, col_selected(), 255);
      ui_surface_text_fit(c, mx + 16 * u, y, mw - 32 * u, pickText[i], 0, 9 * u,
                      i == modalSel ? col_accent() : col_text(), col_shadow());
    }
  } else if (modal == MODAL_TABS) {
    const int rowH = 15 * u;
    for (int i = 0; i < UI_BAR_CHOICES && i < 10; i++) {
      const enum pd_tab t = UI_BAR_CHOICE[i];
      const bool on = (pd_core_settings()->tabBar >> t) & 1;
      const int y = my + 32 * u + i * rowH;
      if (i == modalSel)
        ui_surface_round_fill(c, mx + 8 * u, y - 2 * u, mw - 16 * u, rowH - 2 * u, 3 * u, col_selected(), 255);
      ui_surface_text(c, mx + 16 * u, y, ui_tab_label(t), 0, 9 * u, col_text(), col_shadow(), 0);
      ui_surface_text(c, mx + mw - 16 * u - 18 * u, y, on ? "ON" : "OFF", 0, 8 * u,
                       on ? col_accent() : col_muted(), col_shadow(), 0);
    }
  } else if (modal == MODAL_HUD) {
    static const char *const labels[PD_HUD_PARTS] = {"PARTY", "MINIMAP", "BALLS", "REPEL STEPS", "PC", "BAG", "WILD"};
    const int rowH = 16 * u;
    for (int i = 0; i < PD_HUD_PARTS; i++) {
      const bool on = !(pd_core_settings()->hudHidden & (1 << i));
      const int y = my + 32 * u + i * rowH;
      if (i == modalSel)
        ui_surface_round_fill(c, mx + 8 * u, y - 2 * u, mw - 16 * u, rowH - 2 * u, 3 * u, col_selected(), 255);
      ui_surface_text(c, mx + 16 * u, y, labels[i], 0, 9 * u, col_text(), col_shadow(), 0);
      ui_surface_text(c, mx + mw - 16 * u - 18 * u, y, on ? "ON" : "OFF", 0, 8 * u,
                       on ? col_accent() : col_muted(), col_shadow(), 0);
    }
  } else if (modal == MODAL_CONFIRM) {
    ui_surface_text(c, mx + 16 * u, my + 40 * u, "Every setting goes back to its default.", 0, 9 * u,
                     col_muted(), col_shadow(), 0);
    const char *opts[2] = {"YES", "CANCEL"};
    for (int i = 0; i < 2; i++) {
      const int y = my + 64 * u + i * 18 * u;
      if (i == modalSel)
        ui_surface_round_fill(c, mx + 12 * u, y - 2 * u, mw - 24 * u, 15 * u, 3 * u, col_selected(), 255);
      ui_surface_text(c, mx + 22 * u, y, opts[i], 0, 9 * u, col_text(), col_shadow(), 0);
    }
  }
  ui_surface_text(c, mx + 12 * u, my + mh - 16 * u, "A SELECT   B BACK", 0, 7 * u, col_muted(), col_shadow(), 0);
}

void companion_settings_draw(struct ui_surface *c, int x, int y, int w, int h) {
  cx = x; cy = y; cw = w; ch = h;
  memset(rowHit, 0, sizeof rowHit);
  build_rows();
  const int u = ui_kit_scale();
  const int rowH = 18 * u, headH = 16 * u, titleH = 20 * u;
  const int topY = cy + titleH;
  ui_surface_text(c, cx + 2 * u, cy + 2 * u, PAGE_NAMES[page], 1, 12 * u, col_text(), col_shadow(), 0);
  if (page != CP_HOME)
    ui_surface_text(c, cx + cw - 2 * u, cy + 3 * u, "B BACK", 0, 8 * u, col_muted(), col_shadow(), 2);
  const int visible = (ch - titleH) / rowH;
  if (!userScrolled) {
    if (selected < scroll)
      scroll = selected;
    if (selected >= scroll + visible)
      scroll = selected - visible + 1;
  }
  if (scroll < 0)
    scroll = 0;
  if (scroll >= rowCount && rowCount > 0)
    scroll = rowCount - 1;
  int yy = topY;
  int drawn = 0;
  for (int i = scroll; i < rowCount; i++) {
    if (first_of_group(i)) {
      if (yy + headH + rowH > cy + ch)
        break;
      ui_surface_text(c, cx + 4 * u, yy + 3 * u, rows[i].group, 0, 8 * u, col_accent(), col_shadow(), 0);
      yy += headH;
    }
    if (yy + rowH > cy + ch)
      break;
    const bool on = i == selected;
    if (on)
      ui_surface_round_fill(c, cx, yy, cw, rowH - 2 * u, 3 * u, col_selected(), 255);
    ui_surface_text_fit(c, cx + 10 * u, yy + 3 * u, cw * 55 / 100, rows[i].label, 0, 9 * u,
                    on ? col_accent() : col_text(), col_shadow());
    char value[64];
    value_of(rows[i].id, value, sizeof value);
    if (value[0])
      ui_surface_text(c, cx + cw - 10 * u - ui_surface_text_width(value, 0, 8 * u), yy + 3 * u, value, 0, 8 * u,
                       on ? col_accent() : col_muted(), col_shadow(), 0);
    rowHit[i][0] = cx; rowHit[i][1] = yy; rowHit[i][2] = cw; rowHit[i][3] = rowH - 2 * u;
    yy += rowH;
    drawn++;
    if (drawn > visible + 2)
      break;
  }
  if (rowCount == 0)
    ui_surface_text(c, cx + 8 * u, topY + 8 * u, "No settings available", 0, 10 * u, col_muted(), col_shadow(), 0);
  if (sheetMessage[0])
    ui_surface_text_fit(c, cx + 6 * u, cy + ch - 14 * u, cw - 12 * u, sheetMessage, 0, 8 * u, col_accent(), col_shadow());
  draw_modal(c);
}

bool companion_settings_keys(int dx, int dy, bool accept, bool back) {
  if (modal == MODAL_NONE) {
    if (back) {
      if (page != CP_HOME) {
        page = CP_HOME;
        selected = 0;
        scroll = 0;
        userScrolled = false;
        build_rows();
        return true;
      }
      return false;
    }
    if (dy) {
      selected += dy;
      if (selected < 0) selected = 0;
      if (selected >= rowCount) selected = rowCount > 0 ? rowCount - 1 : 0;
      userScrolled = false;
    }
    if (accept && rowCount > 0)
      activate(rows[selected].id);
    return true;
  }
  if (back) {
    modal = MODAL_NONE;
    return true;
  }
  if (modal == MODAL_PICK) {
    if (dy) {
      modalSel += dy;
      if (modalSel < 0) modalSel = pickCount - 1;
      if (modalSel >= pickCount) modalSel = 0;
    }
    if (accept) {
      apply_pick();
      modal = MODAL_NONE;
    }
    return true;
  }
  if (modal == MODAL_TABS) {
    if (dy) {
      modalSel += dy;
      if (modalSel < 0) modalSel = UI_BAR_CHOICES - 1;
      if (modalSel >= UI_BAR_CHOICES) modalSel = 0;
    }
    if (accept) {
      struct pd_settings *s = pd_core_settings();
      const enum pd_tab t = UI_BAR_CHOICE[modalSel];
      s->tabBar ^= 1 << t;
      if (!s->tabBar) s->tabBar = 1 << t;
      pd_core_settings_apply();
    }
    return true;
  }
  if (modal == MODAL_HUD) {
    if (dy) {
      modalSel += dy;
      if (modalSel < 0) modalSel = PD_HUD_PARTS - 1;
      if (modalSel >= PD_HUD_PARTS) modalSel = 0;
    }
    if (accept) {
      struct pd_settings *s = pd_core_settings();
      s->hudHidden ^= 1 << modalSel;
      pd_core_settings_apply();
    }
    return true;
  }
  if (modal == MODAL_CONFIRM) {
    if (dx || dy)
      modalSel = 1 - modalSel;
    if (accept) {
      if (modalSel == 0)
        pd_core_settings_reset();
      modal = MODAL_NONE;
    }
    return true;
  }
  return true;
}

bool companion_settings_pointer(int x, int y, bool click) {
  if (!click)
    return false;
  if (modal == MODAL_NONE && page != CP_HOME && y < cy + 20 * ui_kit_scale()) {
    page = CP_HOME;
    selected = 0;
    scroll = 0;
    userScrolled = false;
    build_rows();
    return true;
  }
  if (modal != MODAL_NONE) {
    // The modal is the centre 3/4 of the content; its rows follow the keyboard layout.
    const int u = ui_kit_scale();
    const int mw = cw * 3 / 4, mh = ch * 3 / 4;
    const int mx = cx + (cw - mw) / 2, my = cy + (ch - mh) / 2;
    if (x < mx || y < my || x >= mx + mw || y >= my + mh) {
      modal = MODAL_NONE;
      return true;
    }
    if (modal == MODAL_PICK) {
      for (int i = 0; i < pickCount && i < 12; i++) {
        const int yy = my + 32 * u + i * 16 * u;
        if (y >= yy - 2 * u && y < yy + 14 * u) {
          modalSel = i;
          apply_pick();
          modal = MODAL_NONE;
          return true;
        }
      }
    } else if (modal == MODAL_CONFIRM) {
      for (int i = 0; i < 2; i++) {
        const int yy = my + 64 * u + i * 18 * u;
        if (y >= yy - 2 * u && y < yy + 14 * u) {
          modalSel = i;
          if (i == 0)
            pd_core_settings_reset();
          modal = MODAL_NONE;
          return true;
        }
      }
    } else {
      for (int i = 0; i < (modal == MODAL_TABS ? UI_BAR_CHOICES : PD_HUD_PARTS); i++) {
        const int yy = my + 32 * u + i * (modal == MODAL_TABS ? 15 : 16) * u;
        if (y >= yy - 2 * u && y < yy + 13 * u) {
          modalSel = i;
          companion_settings_keys(0, 0, true, false);
          return true;
        }
      }
    }
    return true;
  }
  for (int i = 0; i < rowCount; i++)
    if (x >= rowHit[i][0] && x < rowHit[i][0] + rowHit[i][2] && y >= rowHit[i][1] && y < rowHit[i][1] + rowHit[i][3]) {
      selected = i;
      userScrolled = false;
      activate(rows[i].id);
      return true;
    }
  return false;
}

void companion_settings_drag(int dx, int dy) {
  (void)dx;
  if (modal != MODAL_NONE || !dy)
    return;
  const int rowH = 18 * ui_kit_scale();
  if (rowH <= 0)
    return;
  scroll -= dy / rowH;
  if (scroll < 0)
    scroll = 0;
  if (scroll >= rowCount)
    scroll = rowCount > 0 ? rowCount - 1 : 0;
  userScrolled = true;
}
