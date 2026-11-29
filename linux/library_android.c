/*
 * library_android.c - a literal C translation of PokeDaisy's Android library.
 *
 * The composables are: LibraryFrame, LibraryNav, LibraryTools.ToolsPage/
 * ToolCard, OptionTitleWindow, OptionListWindow, GroupedRows/SettingRow,
 * QuickViewPills, LibraryRomRow, LibraryRomTile, CategoryArt, ButtonLegend,
 * DaisyBackdrop, GbaText and GbaTextMetrics.
 * Data/actions come from linux/library.c via library_native_*().
 */
#include "library_android.h"

#include "library.h"
#include "library_icons.h"
#include "manual_docs.h"
#include "cheat_prompt.h"
#include "pd_canvas.h"
#include "pd_cheats.h"
#include "pd_icons_gen.h"
#include "pd_library_internal.h"
#include "pd_ui.h"
#include "tool_icons.h"
#include "ui_kit.h"

#include <SDL.h>
#include <SDL_ttf.h>
#ifdef __SWITCH__
#include <switch.h>
#endif

#include <math.h>
#include <ctype.h>
#include <dirent.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MAX_GAMES_UI 1024

/* OptionColors (light / dark), exactly as app/.../GbaMenu.kt. */
typedef struct {
  uint32_t page;
  uint32_t title_layers[2], list_layers[5];
  int title_widths[2], list_widths[5];
  uint32_t title_fill, list_fill, row_selected, label, label_shadow, muted, muted_shadow;
  uint32_t title_text, title_shadow;
  uint32_t value, value_shadow, favorite, new_badge, frame_dark, frame_light;
  uint32_t blob[3];
} Look;

static const Look LIGHT = {
    0xF7F6FB,
    {0x63737B, 0xCED6D6}, {0x293131, 0x8C8CCE, 0x736B84, 0xDED6DE, 0xFFFFFF},
    {2, 1}, {1, 1, 2, 1, 2},
    0xFFFFFF, 0xE0DFDF, 0xFFFFFF, 0x575656, 0xBCBBB4, 0x8C8C94, 0xD6D6D6,
    0x636363, 0xD6D6CE,
    0xCB0707, 0xE0A564, 0xE0A010, 0x2F9E44, 0x293131, 0x8C8CCE,
    {0xFFD2CC, 0xFFF0B0, 0xD6E2FF}};
static const Look DARK = {
    0x12141C,
    {0x0B0D11, 0x465061}, {0x050608, 0x6F6FB8, 0x3B3653, 0x242932, 0x2D333E},
    {2, 1}, {1, 1, 2, 1, 2},
    0x262B34, 0x1D2128, 0x353C49, 0xCDD1D9, 0x3A404B, 0x8F95A3, 0x2C313A,
    0xE3E6EC, 0x3F4652,
    0xFF6A5C, 0x6E2A22, 0xF2C24A, 0x3FAF57, 0x050608, 0x6F6FB8,
    {0x6A2F45, 0x6A4418, 0x233A7A}};

static const uint32_t PILL_COLOR[8] = {0x4A5670, 0xE0A010, 0x2F7FD8, 0x8A8A94,
                                       0xF5C524, 0x6A35A8, 0x1FB8AA, 0xD9302E};
static const uint32_t PILL_STRIPE[8] = {0x404B63, 0xCC9008, 0x2670C4, 0x7A7A84,
                                        0xE6B312, 0x5A2A94, 0x17A396, 0xC22422};
static const uint32_t PILL_SHADOW[8] = {0x1C2233, 0x6E4A00, 0x0C315E, 0x3A3A42,
                                        0x8A5A00, 0x24093F, 0x0A4C46, 0x5C0A0A};
static const char *const PILL_LABEL[8] = {"ALL", "FAVORITES", "RECENT", "GB", "GBC", "GBA", "DS", "HACKS"};

/* GbaTextMetrics: u = one GBA pixel; dp is the Android density that gives it. */
extern const struct pd_art LIB_ICON_TOOLBOX;
static int W, H, u, main_px, small_px, main_sh, small_sh;
static float dp;
static int railW;
static uint32_t *bg;
static uint32_t *frame; // the last clean launcher frame, for the host pages drawn over it
static Uint32 bgTick;
static int bgLook = -1;
static bool active, dirty;
static int sel, scroll, focus, headerSel, railSel;
static bool settingsOpen, toolsOpen, sortOpen, infoOpen, deleteOpen, helpOpen, restoreOpen, addOpen;
static bool menuOpen;
static bool mediaOpen, searchOpen;
static int menuSel, settingsSel, toolSel, sortSel, deleteSel, helpSel, restoreSel, addSel, searchSel;
static int settingsScreen, settingsGroup;
static char settingsQuery[64];
static bool settingsDescriptions = true, settingsTabs = true, helpReturnSettings;
static int cheatType;
static char cheatCode[PD_CHEAT_CODE], cheatName[PD_CHEAT_NAME];
static bool cheatsOpened;
#define SETTINGS_ROWS_MAX 160
struct settings_row {
  char group[32], label[72], value[80], sub[160];
  int action, target, enabled;
};
static struct settings_row settingsRows[SETTINGS_ROWS_MAX];
static int settingsRowN;
enum {
  SS_HOME, SS_SPEED, SS_DISPLAY, SS_HOTKEYS, SS_CONTROLS, SS_SHADERS, SS_FIELD_HUD, SS_QUICK_MENU, SS_TOUCH,
  SS_OVERLAYS, SS_FOLDERS, SS_ROMS_FOLDERS, SS_SAVES_FOLDER, SS_SAVE_SEARCH, SS_STATES_FOLDER, SS_BACKUPS,
  SS_COVER_ART, SS_SCREENSCRAPER, SS_HIDDEN, SS_ACHIEVEMENTS, SS_CHEATS, SS_CHEAT_ADD, SS_LICENSES, SS_HELP,
  SS_COOP_PAIR, SS_COOP_JOIN, SS_COOP_PARTNERS, SS_COOP_RELAY, SS_COUNT
};
enum {
  SA_NONE, SA_OPEN, SA_DARK, SA_THEME, SA_ASPECT, SA_DESC, SA_TABS, SA_HIDDEN_ALL, SA_HELP, SA_RESTORE,
  SA_UNHIDE, SA_COVER, SA_NOTICE, SA_FONT, SA_CHEAT_MASTER, SA_CHEAT_BUILTIN, SA_CHEAT_CUSTOM, SA_CHEAT_TYPE,
  SA_CHEAT_CODE, SA_CHEAT_NAME, SA_CHEAT_COMMIT
};
static int hitSetting[64][2], hitGroupTab[9][4], hitSettingsSearch[4], hitSettingBack[4], hitFooter[4];
static int hitSettingN;
static int gmAction[20], gmEnabled[20], gmCount; // the game menu's rows, rebuilt for the selected game
static int hitGameMenu[20][4], hitGameMenuItemN;
static int hitRestore[20][4], hitRestoreN, restoreFirst;
static int hitAdd[5][4];
static int hitSort[4][4], hitSearchDialog[3][4], hitMediaLegend[3][4], hitDocsBack[4];
static int hitDocsRow[96][4], hitDocsRowPage[96], hitDocsRowN;
static int hitDocsPrev[4], hitDocsNext[4];
// romMenuItems()' order, as far as this host can draw it (ADD TO HOME is Android's; a linked folder is Android's).
enum { GM_FAVORITE, GM_INFO, GM_RENAME, GM_REPLACE, GM_SET_COVER, GM_RESET_COVER, GM_LINK, GM_LOAD, GM_RESTORE,
       GM_EDITOR, GM_FOLDER, GM_DEFAULT_SAVE, GM_CHEATS, GM_ADD_HOME, GM_HIDE, GM_DELETE };
static int settingsScroll, toolsScroll, helpScroll;
static int pendingGame = -1, pendingMove; // a card pressed: its action waits for release, so a drag is not a tap
static bool pendingMenu;
static Uint32 pendingSince;
static int dragVel, fling; // touch/mouse momentum, px per frame
static bool dragHeld;
static char notice[160];
static Uint32 noticeUntil;
static int hitHeader[6][4], hitPill[8][4], hitCard[1024][2], hitMenu[1024][2], hitRail[3][4], hitLegend[4][4];
static int hitTool[TOOL_DEF_COUNT][4];
static int hitHeaderN, hitPillN, hitCardN, hitRailN;

/* The media page (LauncherMediaPage): its backdrop, its facts and its story scroll. */
static uint32_t *mediaBg;
static int mediaBgSel = -1, mediaBgLook = -1, mediaBgW, mediaBgH;
static unsigned mediaBgSerial;
static float mediaStoryTime, mediaStoryOffset;
static bool mediaStoryTouch;
static char mediaFacts[8][192];
static int mediaFactCount;

/* DocsReader: the manual's contents or one page, with its own back stack and text line cache. */
static int docPage = -1;             // -1 = contents
static int docSel, docScroll, docBodyScroll, docBodyMax;
static int docHistory[48], docHistN;
static int docLinePage = -1, docLineW;
struct doc_line { const char *text; unsigned char kind; unsigned char pad; };
static struct doc_line *docLines;
static int docLineN, docLineCap;
static char *docLineStore;
static char *docStoreNext, *docStoreEnd;
static const int DOC_FONT = 2;       // ui_kit: Atkinson Hyperlegible


/* Pre-rendered 32x32 tool-card surfaces and panels. The frame path only blits. */
struct tool_card_cache { uint32_t *px[2]; };
static struct tool_card_cache toolCache[TOOL_DEF_COUNT];
static int toolCacheW, toolCacheH, toolCacheLook;
struct panel_cache { int kind, w, h, look; uint32_t fill; uint32_t *px; };
static struct panel_cache panelCache[12];
static int panelCacheN;

static const Look *look(void) { return library_native_dark() ? &DARK : &LIGHT; }
static int dpix(float v) { return (int)(v * dp + 0.5f); }
static int maxi(int a, int b) { return a > b ? a : b; }
static int mini(int a, int b) { return a < b ? a : b; }

static void metrics(void) {
  u = H / 360;
  if (u < 2)
    u = 2;
  dp = 0.8f * (float)u;                // k = 20 dp / 16
  main_px = 16 * (int)lroundf((float)u * 1.25f); // GbaTextMetrics whole-pixel 1.25
  small_px = 16 * u;                   // 16 * 1.0 * u
  main_sh = (int)((float)main_px / 16.0f + 0.5f);
  small_sh = u;
}

/* ---- GbaText: three shadow copies, then the text ---- */
static void gba_text_w(struct pd_canvas *c, int x, int y, const char *text, int px, int sh, uint32_t color,
                       uint32_t shadow, int align, int maxw) {
  if (!text || !*text)
    return;
  char buf[256];
  snprintf(buf, sizeof buf, "%s", text);
  int tw = 0;
  if (maxw > 0 || align)
    tw = ui_kit_text_width(buf, 1, px);
  if (maxw > 0 && tw > maxw) {
    size_t n = strlen(buf);
    while (n > 3 && ui_kit_text_width(buf, 1, px) > maxw - ui_kit_text_width("...", 1, px)) {
      buf[--n] = 0;
    }
    snprintf(buf + n, sizeof buf - n, "...");
    tw = ui_kit_text_width(buf, 1, px);
  }
  if (align == 1)
    x -= tw / 2;
  else if (align == 2)
    x -= tw;
  if (shadow != 0xFFFFFFFFu) {
    ui_kit_text_draw(c, x + sh, y, buf, 1, px, shadow, 0xFFFFFFFFu, 0);
    ui_kit_text_draw(c, x, y + sh, buf, 1, px, shadow, 0xFFFFFFFFu, 0);
    ui_kit_text_draw(c, x + sh, y + sh, buf, 1, px, shadow, 0xFFFFFFFFu, 0);
  }
  ui_kit_text_draw(c, x, y, buf, 1, px, color, 0xFFFFFFFFu, 0);
}
static void gba_text(struct pd_canvas *c, int x, int y, const char *text, int px, int sh, uint32_t color,
                     uint32_t shadow) {
  gba_text_w(c, x, y, text, px, sh, color, shadow, 0, 0);
}

/* GbaText(maxLines = 2): whole words, the second line cut with "...". Widths are measured once per word, not once
 * per character: the old growing-prefix loop called TTF_SizeUTF8 for every letter of every TOOLS card. */
static void gba_text_wrap(struct pd_canvas *c, int x, int y, int maxw, int line_h, int px, int sh, const char *text,
                          uint32_t color, uint32_t shadow, int max_lines) {  if (!text || !*text || max_lines < 1)
    return;
  char rest[512];
  snprintf(rest, sizeof rest, "%s", text);
  char *p = rest;
  int space_w = ui_kit_text_width(" ", 1, px);
  for (int line = 0; line < max_lines && *p; line++) {
    while (*p == ' ')
      p++;
    char out[512] = {0};
    size_t outlen = 0;
    int outw = 0;
    char *word = p;
    while (*word) {
      char *end = word;
      while (*end && *end != ' ')
        end++;
      char one[128];
      size_t n = (size_t)(end - word);
      if (n >= sizeof one)
        n = sizeof one - 1;
      memcpy(one, word, n);
      one[n] = 0;
      int ww = ui_kit_text_width(one, 1, px);
      int add = (outlen ? space_w : 0) + ww;
      if (outlen && outw + add > maxw)
        break;
      if (outlen) {
        out[outlen++] = ' ';
        outw += space_w;
      }
      if (outlen + n < sizeof out) {
        memcpy(out + outlen, one, n);
        outlen += n;
        out[outlen] = 0;
        outw += ww;
      }
      word = end;
      while (*word == ' ')
        word++;
    }
    if (line + 1 == max_lines && *word) {
      size_t n = outlen;
      int dots = ui_kit_text_width("...", 1, px);
      while (n > 0 && outw + dots > maxw) {
        if (out[n - 1] == ' ')
          outw -= space_w;
        else {
          char cut[512];
          snprintf(cut, sizeof cut, "%s", out);
          cut[n - 1] = 0;
          outw = ui_kit_text_width(cut, 1, px);
        }
        out[--n] = 0;
      }
      snprintf(out + n, sizeof out - n, "...");
      word += strlen(word);
    }
    gba_text_w(c, x, y + line * line_h, out, px, sh, color, shadow, 0, maxw);
    p = word;
  }
}

/* ---- media facts (GameMedia.info, the Android media folder's info.json) ---- */
static char mediaReleased[48], mediaDeveloper[96], mediaPublisher[96], mediaGenre[96];
static char mediaPlayers[48], mediaRating[32], mediaSynopsis[4096], mediaName[128];
static bool mediaInfoLoaded, mediaInfoFound;
static char mediaInfoFor[300];

static void utf8_put(char *out, int cap, int *n, unsigned c) {
  if (c < 0x80) {
    if (*n + 1 < cap) out[(*n)++] = (char)c;
  } else if (c < 0x800) {
    if (*n + 2 < cap) {
      out[(*n)++] = (char)(0xC0 | (c >> 6));
      out[(*n)++] = (char)(0x80 | (c & 0x3F));
    }
  } else if (c < 0x10000) {
    if (*n + 3 < cap) {
      out[(*n)++] = (char)(0xE0 | (c >> 12));
      out[(*n)++] = (char)(0x80 | ((c >> 6) & 0x3F));
      out[(*n)++] = (char)(0x80 | (c & 0x3F));
    }
  }
}

/* One quoted string from the flat info.json Android writes; missing or mistyped = "". */
static void json_string(const char *json, const char *key, char *out, int cap) {
  out[0] = 0;
  char pat[64];
  snprintf(pat, sizeof pat, "\"%s\"", key);
  const char *p = strstr(json, pat);
  if (!p)
    return;
  p = strchr(p + strlen(pat), ':');
  if (!p)
    return;
  p++;
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n')
    p++;
  if (*p != '"')
    return;
  p++;
  int n = 0;
  while (*p && *p != '"' && n + 1 < cap) {
    if (*p == '\\' && p[1]) {
      p++;
      if (*p == 'n') out[n++] = '\n';
      else if (*p == 'r') out[n++] = '\r';
      else if (*p == 't') out[n++] = '\t';
      else if (*p == 'u' && isxdigit((unsigned char)p[1])) {
        unsigned c = 0;
        for (int i = 1; i <= 4 && isxdigit((unsigned char)p[i]); i++) {
          char h = p[i];
          c = c * 16 + (unsigned)(h <= '9' ? h - '0' : (tolower((unsigned char)h) - 'a' + 10));
        }
        p += 4;
        utf8_put(out, cap, &n, c);
      } else out[n++] = *p;
      p++;
    } else {
      out[n++] = *p++;
    }
  }
  out[n] = 0;
}

static void media_info_load(const struct library_native_game *g) {
  const char *forwho = g ? g->file : "";
  if (mediaInfoLoaded && !strcmp(mediaInfoFor, forwho))
    return;
  snprintf(mediaInfoFor, sizeof mediaInfoFor, "%s", forwho);
  mediaInfoLoaded = true;
  mediaInfoFound = false;
  mediaReleased[0] = mediaDeveloper[0] = mediaPublisher[0] = mediaGenre[0] = 0;
  mediaPlayers[0] = mediaRating[0] = mediaSynopsis[0] = mediaName[0] = 0;
  if (!g)
    return;
  char path[PATH_MAX];
  snprintf(path, sizeof path, "%s/media/%s/info.json", library_native_data_dir(), g->file);
  FILE *f = fopen(path, "rb");
  if (!f)
    return;
  char buf[16384];
  size_t n = fread(buf, 1, sizeof buf - 1, f);
  fclose(f);
  buf[n] = 0;
  mediaInfoFound = strstr(buf, "\"found\":false") == NULL;
  if (!mediaInfoFound)
    return;
  json_string(buf, "name", mediaName, sizeof mediaName);
  json_string(buf, "synopsis", mediaSynopsis, sizeof mediaSynopsis);
  json_string(buf, "released", mediaReleased, sizeof mediaReleased);
  json_string(buf, "developer", mediaDeveloper, sizeof mediaDeveloper);
  json_string(buf, "publisher", mediaPublisher, sizeof mediaPublisher);
  json_string(buf, "genre", mediaGenre, sizeof mediaGenre);
  json_string(buf, "players", mediaPlayers, sizeof mediaPlayers);
  json_string(buf, "rating", mediaRating, sizeof mediaRating);
}

static void format_played(unsigned long long stamp, char *out, int cap) {
  out[0] = 0;
  if (!stamp)
    return;
  unsigned long long day = stamp / 1000000ULL;
  snprintf(out, cap, "%04llu-%02llu-%02llu", day / 10000ULL % 10000ULL, day / 100ULL % 100ULL, day % 100ULL);
}

/* ---- pixel corners: PixelShapes.kt, not smooth arcs ---- */
static int pixel_inside(int w, int h, int radius, int xx, int yy) {
  if (xx < 0 || yy < 0 || xx >= w || yy >= h)
    return 0;
  int n = radius / u;
  if (n < 0)
    n = 0;
  if (n > mini(w, h) / (2 * u))
    n = mini(w, h) / (2 * u);
  int in = 0;
  if (n > 0) {
    if (yy < n * u) {
      int j = yy / u;
      in = (n - (int)sqrtf((float)(n * n - (n - j) * (n - j)))) * u;
    } else if (yy >= h - n * u) {
      int j = (h - 1 - yy) / u;
      in = (n - (int)sqrtf((float)(n * n - (n - j) * (n - j)))) * u;
    }
  }
  return xx >= in && xx < w - in;
}
/* The left inset of one row of a pixel-rounded rect: its middle rows are a plain span. */
static int pixel_row_inset(int w, int h, int radius, int yy) {
  int n = radius / u;
  if (n < 0)
    n = 0;
  if (n > mini(w, h) / (2 * u))
    n = mini(w, h) / (2 * u);
  if (n <= 0)
    return 0;
  if (yy < n * u) {
    int j = yy / u;
    return (n - (int)sqrtf((float)(n * n - (n - j) * (n - j)))) * u;
  }
  if (yy >= h - n * u) {
    int j = (h - 1 - yy) / u;
    return (n - (int)sqrtf((float)(n * n - (n - j) * (n - j)))) * u;
  }
  return 0;
}
static void pixel_round_fill(struct pd_canvas *c, int x, int y, int w, int h, int radius, uint32_t color, int alpha) {
  if (w <= 0 || h <= 0)
    return;
  // One inset per row, then a straight span: the old per-pixel corner test made the TOOLS cards the most expensive
  // thing the launcher drew.
  for (int yy = 0; yy < h; yy++) {
    int in = pixel_row_inset(w, h, radius, yy), ww = w - 2 * in;
    if (ww <= 0)
      continue;
    if (alpha >= 255)
      pd_fill(c, x + in, y + yy, ww, 1, color);
    else
      for (int xx = 0; xx < ww; xx++)
        ui_kit_blend(c, x + in + xx, y + yy, color, alpha);
  }
}
static void pixel_round_ring(struct pd_canvas *c, int x, int y, int w, int h, int radius, int thickness, uint32_t color,
                             uint32_t inner, int alpha) {
  (void)inner;
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++)
      if (pixel_inside(w, h, radius, xx, yy) &&
          !pixel_inside(w - 2 * thickness, h - 2 * thickness, radius - thickness, xx - thickness, yy - thickness))
        ui_kit_blend(c, x + xx, y + yy, color, alpha);
}
static void layered_box(struct pd_canvas *c, int x, int y, int w, int h, int radius, const uint32_t *layers,
                        const int *widths, int n, uint32_t fill) {
  int inset = 0;
  for (int i = 0; i < n; i++) {
    pixel_round_fill(c, x + inset, y + inset, w - 2 * inset, h - 2 * inset, radius - inset, layers[i], 255);
    inset += widths[i] * u;
  }
  pixel_round_fill(c, x + inset, y + inset, w - 2 * inset, h - 2 * inset, radius - inset, fill, 255);
}
static void focus_ring(struct pd_canvas *c, int x, int y, int w, int h, int radius) {
  // gbaFocusRing: a 4 dp ring, flush with the element's own outline.
  int t = maxi(1, dpix(4));
  pixel_round_ring(c, x, y, w, h, radius, t, 0xFFB238, 0, 255);
}

/* A pre-rendered surface blit; the card/panel caches never re-run text or frames per frame.
   Cache buffers are zeroed, so a zero pixel is the transparent rounded corner and is skipped;
   the straight middle band is a plain row copy, only the corner bands are tested per pixel. */
static void surface_blit(struct pd_canvas *c, const uint32_t *src, int w, int h, int x, int y, int corner) {
  if (!src || w <= 0 || h <= 0)
    return;
  int x0 = maxi(0, c->cx0 - x), x1 = mini(w, c->cx1 - x);
  int y0 = maxi(0, c->cy0 - y), y1 = mini(h, c->cy1 - y);
  if (x0 >= x1)
    return;
  int band = corner < h / 2 ? corner : h / 2;
  for (int yy = y0; yy < y1; yy++) {
    uint32_t *dst = c->px + (y + yy) * c->w + x;
    const uint32_t *srow = src + yy * w;
    if (yy >= band && yy < h - band) {
      memcpy(dst + x0, srow + x0, (size_t)(x1 - x0) * 4);
    } else {
      for (int xx = x0; xx < x1; xx++)
        if (srow[xx])
          dst[xx] = srow[xx];
    }
  }
}
static void panel_cache_free(void) {
  for (int i = 0; i < panelCacheN; i++)
    free(panelCache[i].px);
  panelCacheN = 0;
}
static uint32_t *panel_get(int kind, int w, int h, int radius, const uint32_t *layers, const int *widths, int n,
                           uint32_t fill) {
  int lookId = library_native_look_serial();
  for (int i = 0; i < panelCacheN; i++)
    if (panelCache[i].kind == kind && panelCache[i].w == w && panelCache[i].h == h && panelCache[i].look == lookId &&
        panelCache[i].fill == fill)
      return panelCache[i].px;
  if (panelCacheN >= (int)(sizeof panelCache / sizeof *panelCache))
    return NULL;
  uint32_t *px = malloc((size_t)w * h * 4);
  if (!px)
    return NULL;
  memset(px, 0, (size_t)w * h * 4);
  struct pd_canvas off;
  pd_canvas_init(&off, w, h, px);
  layered_box(&off, 0, 0, w, h, radius, layers, widths, n, fill);
  panelCache[panelCacheN++] = (struct panel_cache){kind, w, h, lookId, fill, px};
  return px;
}

/* ---- ImageVector path rasteriser (LibraryIcons.kt / Material) ---- */
struct edge { float x0, y0, x1, y1; };
static struct edge edges[4096];
static int edgeN;
static float cur[2], start[2], ctrl[2];
static int cmd;
static bool hasCtrl;

static const char *num(const char *p, float *out) {
  while (*p == ' ' || *p == ',' || *p == '\n' || *p == '\r' || *p == '\t')
    p++;
  char *e = NULL;
  *out = strtof(p, &e);
  return e && e != p ? e : p;
}
static void edge(float x0, float y0, float x1, float y1) {
  if (edgeN < (int)(sizeof edges / sizeof *edges))
    edges[edgeN++] = (struct edge){x0, y0, x1, y1};
}
static void cubic(float x1, float y1, float x2, float y2, float x, float y) {
  const int steps = 12;
  float px = cur[0], py = cur[1];
  for (int i = 1; i <= steps; i++) {
    float t = (float)i / steps, q = 1 - t;
    float nx = q*q*q*px + 3*q*q*t*x1 + 3*q*t*t*x2 + t*t*t*x;
    float ny = q*q*q*py + 3*q*q*t*y1 + 3*q*t*t*y2 + t*t*t*y;
    edge(cur[0], cur[1], nx, ny);
    cur[0] = nx;
    cur[1] = ny;
  }
  ctrl[0] = x2;
  ctrl[1] = y2;
  hasCtrl = true;
}
static void parse_path(const char *d) {
  edgeN = 0;
  cur[0] = cur[1] = start[0] = start[1] = 0;
  ctrl[0] = ctrl[1] = 0;
  hasCtrl = false;
  cmd = 0;
  while (*d) {
    while (*d == ' ' || *d == ',' || *d == '\n' || *d == '\r' || *d == '\t')
      d++;
    if (!*d)
      break;
    if ((*d >= 'A' && *d <= 'Z') || (*d >= 'a' && *d <= 'z')) {
      cmd = *d++;
      if (cmd == 'Z' || cmd == 'z') {
        edge(cur[0], cur[1], start[0], start[1]);
        cur[0] = start[0];
        cur[1] = start[1];
        hasCtrl = false;
      }
      continue;
    }
    float a, b, c, e, f, g;
    switch (cmd) {
    case 'M': case 'm':
      d = num(d, &a);
      d = num(d, &b);
      if (cmd == 'm') a += cur[0], b += cur[1];
      cur[0] = start[0] = a;
      cur[1] = start[1] = b;
      hasCtrl = false;
      cmd = cmd == 'm' ? 'l' : 'L';
      break;
    case 'L': case 'l':
      d = num(d, &a);
      d = num(d, &b);
      if (cmd == 'l') a += cur[0], b += cur[1];
      edge(cur[0], cur[1], a, b);
      cur[0] = a;
      cur[1] = b;
      hasCtrl = false;
      break;
    case 'H': case 'h':
      d = num(d, &a);
      if (cmd == 'h') a += cur[0];
      edge(cur[0], cur[1], a, cur[1]);
      cur[0] = a;
      hasCtrl = false;
      break;
    case 'V': case 'v':
      d = num(d, &a);
      if (cmd == 'v') a += cur[1];
      edge(cur[0], cur[1], cur[0], a);
      cur[1] = a;
      hasCtrl = false;
      break;
    case 'C': case 'c':
      d = num(d, &a);
      d = num(d, &b);
      d = num(d, &c);
      d = num(d, &e);
      d = num(d, &f);
      d = num(d, &g);
      if (cmd == 'c') a += cur[0], b += cur[1], c += cur[0], e += cur[1], f += cur[0], g += cur[1];
      cubic(a, b, c, e, f, g);
      break;
    case 'S': case 's':
      d = num(d, &a);
      d = num(d, &b);
      d = num(d, &c);
      d = num(d, &e);
      if (cmd == 's') a += cur[0], b += cur[1], c += cur[0], e += cur[1];
      if (hasCtrl)
        cubic(2 * cur[0] - ctrl[0], 2 * cur[1] - ctrl[1], a, b, c, e);
      else
        cubic(cur[0], cur[1], a, b, c, e);
      break;
    default:
      d++;
      break;
    }
  }
}
static bool inside(float x, float y) {
  int n = 0;
  for (int i = 0; i < edgeN; i++) {
    const struct edge *e = &edges[i];
    if ((e->y0 > y) == (e->y1 > y))
      continue;
    float xi = e->x0 + (y - e->y0) * (e->x1 - e->x0) / (e->y1 - e->y0);
    if (xi < x)
      n++;
  }
  return n & 1;
}
struct icon_cache { const char *path; int size; uint32_t color; uint32_t *px; };
static struct icon_cache iconCache[32];
static int iconCacheN;
static void icon_cache_free(void) {
  for (int i = 0; i < iconCacheN; i++)
    free(iconCache[i].px);
  iconCacheN = 0;
}
static void icon_path(struct pd_canvas *c, const char *d, int cx, int cy, int size, uint32_t color) {
  for (int i = 0; i < iconCacheN; i++)
    if (iconCache[i].path == d && iconCache[i].size == size && iconCache[i].color == color) {
      int x0 = cx - size / 2, y0 = cy - size / 2;
      for (int py = 0; py < size; py++)
        for (int px = 0; px < size; px++) {
          uint32_t p = iconCache[i].px[py * size + px];
          if (p >> 24)
            ui_kit_blend(c, x0 + px, y0 + py, p & 0xFFFFFF, (int)(p >> 24));
        }
      return;
    }
  parse_path(d);
  if (!edgeN)
    return;
  uint32_t *buf = NULL;
  if (iconCacheN < (int)(sizeof iconCache / sizeof *iconCache))
    buf = calloc((size_t)size * size, sizeof *buf);
  int x0 = cx - size / 2, y0 = cy - size / 2;
  for (int py = 0; py < size; py++)
    for (int px = 0; px < size; px++) {
      int cover = 0;
      for (int sy = 0; sy < 2; sy++)
        for (int sx = 0; sx < 2; sx++) {
          float x = ((float)px + 0.25f + 0.5f * sx) * 24.0f / size;
          float y = ((float)py + 0.25f + 0.5f * sy) * 24.0f / size;
          if (inside(x, y))
            cover++;
        }
      if (cover) {
        if (buf)
          buf[py * size + px] = ((uint32_t)(cover * 255 / 4) << 24) | (color & 0xFFFFFF);
        ui_kit_blend(c, x0 + px, y0 + py, color, cover * 255 / 4);
      }
    }
  if (buf) {
    iconCache[iconCacheN++] = (struct icon_cache){d, size, color, buf};
  }
}
#define ICON_SORT "M3 18 H9 V16 H3 Z M3 6 V8 H21 L21 6 L3 6 Z M3 13 H15 V11 H3 Z"
#define ICON_VIEW_LIST "M3 14 H7 V10 H3 V14 Z M3 19 H7 V15 H3 V19 Z M3 9 H7 V5 H3 V9 Z M8 14 H21 V10 H8 V14 Z M8 19 H21 V15 H8 V19 Z M8 5 V9 H21 V5 H8 Z"
#define ICON_GRID_VIEW "M3 3 V11 H11 L11 3 L3 3 Z M9 9 L5 9 L5 5 H9 V9 Z M3 13 V21 H11 V13 L3 13 Z M9 19 L5 19 V15 H9 V19 Z M13 3 V11 H21 L21 3 H13 Z M19 9 H15 L15 5 H19 V9 Z M13 13 V21 H21 V13 H13 Z M19 19 H15 V15 H19 V19 Z"
#define ICON_HELP "M11 18 H13 V16 H11 V18 Z M12 2 C6.48 2 2 6.48 2 12 S6.48 22 12 22 S22 17.52 22 12 S17.52 2 12 2 Z M12 20 C7.59 20 4 16.41 4 12 S7.59 4 12 4 S20 7.59 20 12 S16.41 20 12 20 Z M12 6 C9.79 6 8 7.79 8 10 H10 C10 8.9 10.9 8 12 8 S14 8.9 14 10 C14 12 11 11.75 11 15 H13 C13 12.75 16 12.5 16 10 C16 7.79 14.21 6 12 6 Z"
#define ICON_SEARCH "M15.5 14 H14.71 L14.43 13.73 C15.41 12.59 16 11.11 16 9.5 C16 5.91 13.09 3 9.5 3 S3 5.91 3 9.5 S5.91 16 9.5 16 C11.11 16 12.59 15.41 13.73 14.43 L14 14.71 V15.5 L19 20.49 L20.49 19 L15.5 14 Z M9.5 14 C7.01 14 5 11.99 5 9.5 S7.01 5 9.5 5 S14 7.01 14 9.5 S11.99 14 9.5 14 Z"
#define ICON_ADD "M19 13 H13 V19 H11 V13 H5 V11 H11 V5 H13 V11 H19 V13 Z"
#define ICON_REFRESH "M17.65 6.35 C16.2 4.9 14.21 4 12 4 C7.58 4 4.01 7.58 4.01 12 S7.58 20 12 20 C15.73 20 18.84 17.45 19.73 14 H17.65 C16.83 16.33 14.61 18 12 18 C8.69 18 6 15.31 6 12 S8.69 6 12 6 C13.66 6 15.14 6.69 16.22 7.78 L13 11 H20 V4 L17.65 6.35 Z"
#define ICON_MORE "M12 8 C13.1 8 14 7.1 14 6 S13.1 4 12 4 S10 4.9 10 6 S10.9 8 12 8 Z M12 10 C10.9 10 10 10.9 10 12 S10.9 14 12 14 S14 13.1 14 12 S13.1 10 12 10 Z M12 16 C10.9 16 10 16.9 10 18 S10.9 20 12 20 S14 19.1 14 18 S13.1 16 12 16 Z"

/* ---- CategoryArt.kt: the 3x5 letters on diagonal stripes ---- */
static const uint32_t CAT_COLOR[5] = {0x8A8A94, 0xF5C524, 0x6A35A8, 0x1FB8AA, 0xD9302E};
static const uint32_t CAT_STRIPE[5] = {0x7A7A84, 0xE6B312, 0x5A2A94, 0x17A396, 0xC22422};
static const uint32_t CAT_SHADOW[5] = {0x3A3A42, 0x8A5A00, 0x24093F, 0x0A4C46, 0x5C0A0A};
static const char *const CAT_NAME[5] = {"GB", "GBC", "GBA", "NDS", "HACK"};
static const char *glyph(char ch) {
  switch (ch) {
  case 'A': return "010101111101101";
  case 'B': return "110101110101110";
  case 'C': return "011100100100011";
  case 'D': return "110101101101110";
  case 'G': return "011100101101011";
  case 'H': return "101101111101101";
  case 'K': return "101101110101101";
  case 'N': return "10011101101110011001";
  case 'S': return "011100010001110";
  default: return "000000000000000";
  }
}
static void category_art(struct pd_canvas *c, int x, int y, int s, int cat) {
  if (cat < 0 || cat > 4)
    cat = 4;
  int cell = s / 18 > 0 ? s / 18 : 1;
  int left = x + (s - cell * 18) / 2, top = y + (s - cell * 18) / 2;
  for (int yy = 0; yy < s; yy++)
    for (int xx = 0; xx < s; xx++) {
      int block = ((xx / cell) + (yy / cell)) % 4;
      ui_kit_put(c, x + xx, y + yy, block < 1 ? CAT_STRIPE[cat] : CAT_COLOR[cat]);
    }
  int width = -1;
  for (const char *p = CAT_NAME[cat]; *p; p++)
    width += (*p == 'N' ? 4 : 3) + 1;
  for (int pass = 0; pass < 2; pass++) {
    int gx = (18 - width) / 2, gy = (18 - 5) / 2;
    for (const char *p = CAT_NAME[cat]; *p; p++) {
      int w = *p == 'N' ? 4 : 3;
      const char *rows = glyph(*p);
      for (int r = 0; r < 5; r++)
        for (int col = 0; col < w; col++)
          if (rows[r * w + col] == '1')
            for (int yy = 0; yy < cell; yy++)
              for (int xx = 0; xx < cell; xx++)
                ui_kit_put(c, left + (gx + col) * cell + xx, top + (gy + r + (pass ? 0 : 1)) * cell + yy,
                           pass ? 0xFFFFFF : CAT_SHADOW[cat]);
      gx += w + 1;
    }
  }
}

/* ---- DaisyBackdrop.kt ---- */
struct blob { float x, y, yw, r, delay; uint32_t color; };
static const struct blob BLOBS[3] = {
    {11, 0, 9, 23, 0, 0xFFD2CC}, {90, 18, 20, 20, 10, 0xFFF0B0}, {45, 100, 5, 25, 20, 0xD6E2FF}};
static const struct blob NIGHT_BLOBS[3] = {
    {11, 0, 9, 23, 0, 0x6A2F45}, {90, 18, 20, 20, 10, 0x6A4418}, {45, 100, 5, 25, 20, 0x233A7A}};
struct petal { float x, y, delay, duration; int scale; };
static const struct petal PETALS[6] = {
    {4, 22, 0, 22, 1}, {91, 10, 4, 26, 2}, {70, 62, 9, 24, 1},
    {10, 78, 2, 28, 2}, {46, 92, 6, 25, 1}, {95, 70, 12, 30, 1}};

static void logo_rotated(struct pd_canvas *c, int cx, int cy, int side, float angle, int alpha) {
  static uint32_t src[32 * 32];
  static bool made;
  if (!made) {
    struct pd_canvas t;
    pd_canvas_init(&t, 32, 32, src);
    ui_art_at(&t, &PD_LOGO, 0, 0, 1);
    made = true;
  }
  float rad = angle * (float)M_PI / 180.0f;
  float co = cosf(rad), si = sinf(rad);
  for (int y = -side / 2; y < side / 2; y++)
    for (int x = -side / 2; x < side / 2; x++) {
      float sx = (co * x + si * y) / side * 32.0f + 16.0f;
      float sy = (-si * x + co * y) / side * 32.0f + 16.0f;
      int ix = (int)sx, iy = (int)sy;
      if (ix < 0 || iy < 0 || ix >= 32 || iy >= 32)
        continue;
      uint32_t p = src[iy * 32 + ix];
      if (p)
        ui_kit_blend(c, cx + x, cy + y, p & 0xFFFFFFu, alpha);
    }
}

static void build_background(void) {
  free(bg);
  bg = malloc((size_t)W * H * 4);
  if (!bg)
    return;
  const bool dark = library_native_dark();
  const Look *p = look();
  const uint32_t page = p->page;
  for (int i = 0; i < W * H; i++)
    bg[i] = page;
  const float t = (float)fmod((double)SDL_GetTicks() / 1000.0, 600.0);
  const float vw = W / 100.0f, vh = H / 100.0f, big = (W > H ? W : H) / 100.0f;
  const struct blob *bl = dark ? NIGHT_BLOBS : BLOBS;
  for (int i = 0; i < 3; i++) {
    float ph = (1 - cosf((float)M_PI * fmodf((t + bl[i].delay) / 30.0f, 2.0f))) / 2.0f;
    float cx = bl[i].x * vw + 6 * vw * ph;
    float cy = bl[i].y * vh + bl[i].yw * big + 4 * vh * ph;
    float r = bl[i].r * big * (1 + 0.08f * ph);
    float reach = r + 80 * dp;
    int x0 = (int)(cx - reach), x1 = (int)(cx + reach);
    int y0 = (int)(cy - reach), y1 = (int)(cy + reach);
    for (int y = y0; y < y1; y++)
      for (int x = x0; x < x1; x++) {
        if (x < 0 || y < 0 || x >= W || y >= H)
          continue;
        float dx = x - cx, dy = y - cy, d = sqrtf(dx * dx + dy * dy);
        if (d > reach)
          continue;
        float q = d / reach, a;
        float mid = r / reach * 0.55f;
        if (q <= mid)
          a = 0.55f + (0.5f - 0.55f) * (mid > 0 ? q / mid : 1);
        else
          a = 0.5f * (1 - (q - mid) / (1 - mid));
        bg[y * W + x] = ui_kit_mix(bg[y * W + x], bl[i].color, (int)(a * 255));
      }
  }
  int step = dpix(12), dot = dpix(1);
  if (step < 4) step = 4;
  if (dot < 1) dot = 1;
  for (int y = 0; y < H; y += step)
    for (int x = 0; x < W; x += step)
      for (int yy = 0; yy < dot; yy++)
        for (int xx = 0; xx < dot; xx++)
          if (x + xx < W && y + yy < H)
            bg[(y + yy) * W + x + xx] = ui_kit_mix(bg[(y + yy) * W + x + xx], dark ? 0xFFFFFF : 0x1D1B26,
                                                    dark ? 0x10 : 0x17);
  for (int i = 0; i < 6; i++) {
    float phase = floorf(fmodf((t + PETALS[i].delay) / PETALS[i].duration, 1.0f) * 48.0f) / 48.0f;
    float lift = -60 * dp * (1 - fabsf(2 * phase - 1));
    int cell = maxi(1, (int)(PETALS[i].scale * 2 * dp + 0.5f));
    int side = cell * 32;
    struct pd_canvas tmp;
    pd_canvas_init(&tmp, W, H, bg);
    logo_rotated(&tmp, (int)(PETALS[i].x / 100 * W) + side / 2, (int)(PETALS[i].y / 100 * H + lift) + side / 2,
                 side, phase * 360, dark ? 28 : 41);
  }
  bgTick = SDL_GetTicks();
}

/* ---- layout ---- */
static int header_x, header_y, header_w, header_h, pills_y, pill_h, content_x, content_y, content_w, content_h;
static int page_y, page_h, setting_row_h, group_h;
static int legend_h, row_h, cover_sz, list_gap, search_y, search_h;
static int hitSearch[2][4];
static void layout(void) {
  metrics();
  int label_w = ui_kit_text_width("SETTINGS", 1, small_px);
  int item_w = maxi(dpix(76), label_w + 6 * u);
  railW = item_w + 15 * u;
  header_x = railW + dpix(16);
  header_y = dpix(16);
  header_w = W - header_x - dpix(16);
  int row = main_px * 5 / 4;
  header_h = maxi(main_px, row) + 12 * u;
  row_h = dpix(56) + 18 * u;
  search_y = header_y + header_h + 8 * u;
  search_h = row;
  pills_y = search_y + (library_native_search()[0] ? search_h + 4 * u : 0);
  pill_h = small_px + 10 * u;
  content_x = header_x;
  content_y = pills_y + pill_h + 8 * u;
  content_w = header_w;
  content_h = H - content_y - dpix(16);
  // The SETTINGS and TOOLS pages have no pills: their list starts under the title.
  page_y = header_y + header_h + 8 * u;
  page_h = H - page_y - dpix(16);
  setting_row_h = main_px + 10 * u;
  group_h = main_px + 10 * u;
  legend_h = main_px + 6 * u;
  cover_sz = dpix(56);
  list_gap = 4 * u;
}

static int game_cols(void) {
  return library_native_grid() ? maxi(1, (content_w + list_gap) / (dpix(150) + list_gap)) : 1;
}
static int game_item_h(void) {
  int gap = list_gap;
  if (library_native_grid()) {
    int cols = game_cols();
    int tw = (content_w - (cols - 1) * gap) / cols;
    return tw + 3 * u + small_px + 18 * u + gap;
  }
  return row_h + gap;
}
static int game_total_h(int count) {
  int item = game_item_h();
  if (library_native_grid()) {
    int cols = game_cols();
    int rows = (count + cols - 1) / cols;
    return rows ? rows * item - list_gap : 0;
  }
  return count ? count * item - list_gap : 0;
}
static void game_scroll_clamp(int count) {
  int maxScroll = maxi(0, game_total_h(count) - content_h);
  if (scroll < 0)
    scroll = 0;
  if (scroll > maxScroll)
    scroll = maxScroll;
}
static void card_rect(int i, int *x, int *y, int *w, int *h) {
  int gap = list_gap;
  if (library_native_grid()) {
    int cols = game_cols();
    int tw = (content_w - (cols - 1) * gap) / cols;
    int th = tw + 3 * u + small_px + 18 * u;
    *x = content_x + (i % cols) * (tw + gap);
    *y = content_y + (i / cols) * (th + gap) - scroll;
    *w = tw;
    *h = th;
  } else {
    *x = content_x;
    *y = content_y + i * (row_h + gap) - scroll;
    *w = content_w;
    *h = row_h;
  }
}

/* ---- panels/composables ---- */
static void option_title_window(struct pd_canvas *c, int x, int y, int w, int h, const char *title) {
  const Look *p = look();
  uint32_t *panel = panel_get(1, w, h, 2 * u, p->title_layers, p->title_widths, 2, p->title_fill);
  if (panel)
    surface_blit(c, panel, w, h, x, y, 2 * u);
  else
    layered_box(c, x, y, w, h, 2 * u, p->title_layers, p->title_widths, 2, p->title_fill);
  int logo_cell = maxi(1, main_px / 32);
  ui_art_at(c, &PD_LOGO, x + 12 * u, y + (h - 32 * logo_cell) / 2, logo_cell);
  int tx = x + 12 * u + 32 * logo_cell + 6 * u;
  gba_text_w(c, tx, y + (h - main_px) / 2, title, main_px, main_sh, p->label, p->label_shadow, 0,
             x + w - tx - 8 * u);
}
static void option_list_window(struct pd_canvas *c, int x, int y, int w, int h, uint32_t fill) {
  const Look *p = look();
  uint32_t *panel = panel_get(0, w, h, 2 * u, p->list_layers, p->list_widths, 5, fill);
  if (panel)
    surface_blit(c, panel, w, h, x, y, 2 * u);
  else
    layered_box(c, x, y, w, h, 2 * u, p->list_layers, p->list_widths, 5, fill);
}

static void draw_tool_icon(struct pd_canvas *c, const char *const *rows, const char *keys, const uint32_t *colors,
                           int cx, int cy, int size) {
  int cell = size / 32;
  if (cell < 1) cell = 1;
  int side = cell * 32;
  int x0 = cx - side / 2, y0 = cy - side / 2;
  for (int r = 0; r < 32; r++)
    for (int col = 0; col < 32 && rows[r][col]; col++) {
      char ch = rows[r][col];
      if (ch == '.')
        continue;
      const char *k = strchr(keys, ch);
      if (!k)
        continue;
      uint32_t color = colors[k - keys];
      for (int yy = 0; yy < cell; yy++)
        for (int xx = 0; xx < cell; xx++)
          ui_kit_put(c, x0 + col * cell + xx, y0 + r * cell + yy, color);
    }
}
static void draw_tool_rgba(struct pd_canvas *c, const uint32_t *rgba, int cx, int cy, int size) {
  if (!rgba)
    return;
  int cell = size / 32;
  if (cell < 1)
    cell = 1;
  int side = cell * 32, x0 = cx - side / 2, y0 = cy - side / 2;
  for (int r = 0; r < 32; r++)
    for (int col = 0; col < 32; col++) {
      uint32_t p = rgba[r * 32 + col];
      if (!p)
        continue;
      for (int yy = 0; yy < cell; yy++)
        for (int xx = 0; xx < cell; xx++)
          ui_kit_put(c, x0 + col * cell + xx, y0 + r * cell + yy, p);
    }
}
static void draw_rail(struct pd_canvas *c) {
  const Look *p = look();
  // LibraryNav: the frame is only on the side facing the page (right); the
  // other three sides run off the screen.
  pixel_round_fill(c, 0, 0, railW, H, 0, p->list_fill, 255);
  int inset = 0;
  for (int i = 0; i < 5; i++) {
    int lw = p->list_widths[i] * u;
    pixel_round_fill(c, railW - inset - lw, 0, lw, H, 0, p->list_layers[i], 255);
    inset += lw;
  }
  static const char *const labels[3] = {"GAMES", "TOOLS", "SETTINGS"};
  const char *const *rows[3] = {TOOL_GAMES_ROWS, TOOL_TOOLBOX_ROWS, TOOL_SETTINGS_ROWS};
  const char *keys[3] = {TOOL_GAMES_KEYS, TOOL_TOOLBOX_KEYS, TOOL_SETTINGS_KEYS};
  const uint32_t *colors[3] = {TOOL_GAMES_COLORS, TOOL_TOOLBOX_COLORS, TOOL_SETTINGS_COLORS};
  int item_w = railW - 15 * u;
  int item_h = 36 * u + 3 * u + small_px + 10 * u;
  int y0 = dpix(16);
  int open = settingsOpen ? 2 : toolsOpen ? 1 : 0;
  hitRailN = 0;
  for (int i = 0; i < 3; i++) {
    int y = y0 + i * (item_h + 4 * u);
    if (i == open)
      pixel_round_fill(c, 5 * u, y, item_w, item_h, 3 * u, p->title_fill, 255);
    draw_tool_icon(c, rows[i], keys[i], colors[i], 5 * u + item_w / 2, y + 5 * u + 18 * u, 36 * u);
    gba_text_w(c, 5 * u + item_w / 2, y + 5 * u + 36 * u + 3 * u, labels[i], small_px, small_sh,
               i == open ? p->value : p->label, i == open ? p->value_shadow : p->label_shadow, 1, item_w - 4 * u);
    if (focus == 3 && railSel == i)
      focus_ring(c, 5 * u, y, item_w, item_h, 3 * u);
    hitRail[i][0] = 5 * u;
    hitRail[i][1] = y;
    hitRail[i][2] = item_w;
    hitRail[i][3] = item_h;
    hitRailN++;
  }
}

static void draw_header(struct pd_canvas *c) {
  const Look *p = look();
  option_title_window(c, header_x, header_y, header_w, header_h, "POKéDAISY");
  static const char *const paths[6] = {ICON_SORT, ICON_SEARCH, ICON_VIEW_LIST, ICON_ADD, ICON_REFRESH, ICON_HELP};
  int bw = main_px + 16 * u, bh = main_px * 5 / 4;
  int total = 6 * bw + 5 * 4 * u;
  int bx = header_x + header_w - 12 * u - total;
  int by = header_y + (header_h - bh) / 2;
  hitHeaderN = 0;
  for (int i = 0; i < 6; i++) {
    int x = bx + i * (bw + 4 * u);
    layered_box(c, x, by, bw, bh, 3 * u, p->title_layers, p->title_widths, 2, p->title_fill);
    const char *path = i == 2 ? (library_native_grid() ? ICON_VIEW_LIST : ICON_GRID_VIEW) : paths[i];
    icon_path(c, path, x + bw / 2, by + bh / 2, main_px, p->label);
    if (focus == 2 && headerSel == i)
      focus_ring(c, x, by, bw, bh, 3 * u);
    hitHeader[i][0] = x;
    hitHeader[i][1] = by;
    hitHeader[i][2] = bw;
    hitHeader[i][3] = bh;
    hitHeaderN++;
  }
}

static bool view_shown(int v) { return v <= 2 || library_native_view_count_for(v) > 0; }

static void draw_search(struct pd_canvas *c) {
  const char *q = library_native_search();
  if (!q[0])
    return;
  const Look *p = look();
  int clear_w = ui_kit_text_width("CLEAR", 1, main_px) + 16 * u;
  int query_w = header_w - clear_w - 4 * u;
  layered_box(c, header_x, search_y, query_w, search_h, 3 * u, p->title_layers, p->title_widths, 2, p->title_fill);
  char buf[96];
  snprintf(buf, sizeof buf, "SEARCH: %s", q);
  gba_text_w(c, header_x + 8 * u, search_y + (search_h - main_px) / 2, buf, main_px, main_sh, p->label, p->label_shadow, 0,
             query_w - 16 * u);
  int cx = header_x + query_w + 4 * u;
  layered_box(c, cx, search_y, clear_w, search_h, 3 * u, p->title_layers, p->title_widths, 2, p->title_fill);
  gba_text_w(c, cx + clear_w / 2, search_y + (search_h - main_px) / 2, "CLEAR", main_px, main_sh, p->value, p->value_shadow,
             1, clear_w - 8 * u);
  hitSearch[0][0] = header_x;
  hitSearch[0][1] = search_y;
  hitSearch[0][2] = query_w;
  hitSearch[0][3] = search_h;
  hitSearch[1][0] = cx;
  hitSearch[1][1] = search_y;
  hitSearch[1][2] = clear_w;
  hitSearch[1][3] = search_h;
}
static void search_keyboard(void) {
#ifdef __SWITCH__
  char q[64];
  SwkbdConfig kbd;
  if (R_SUCCEEDED(swkbdCreate(&kbd, 0))) {
    swkbdConfigMakePresetDefault(&kbd);
    swkbdConfigSetType(&kbd, SwkbdType_Normal);
    swkbdConfigSetGuideText(&kbd, "SEARCH GAMES");
    swkbdConfigSetInitialText(&kbd, library_native_search());
    swkbdConfigSetStringLenMax(&kbd, sizeof q - 1);
    if (R_SUCCEEDED(swkbdShow(&kbd, q, sizeof q))) {
      library_native_set_search(q);
      scroll = 0;
      sel = 0;
    }
    swkbdClose(&kbd);
  }
#endif
}

/* LibrarySearchDialog: SEARCH, its field, CLEAR and DONE. The field opens the system keyboard. */
static void overlay_window(struct pd_canvas *c, int w, int h, const char *title);
static void draw_search_dialog(struct pd_canvas *c) {
  const Look *p = look();
  int w = mini(dpix(520), W - 32 * u);
  int rh = main_px + 12 * u;
  int h = main_px + 12 * u + 3 * rh + 12 * u;
  overlay_window(c, w, h, "SEARCH");
  int x = (W - w) / 2, y = (H - h) / 2 + main_px + 12 * u;
  const char *q = library_native_search();
  for (int i = 0; i < 3; i++) {
    int ry = y + i * rh;
    if (i == searchSel)
      pixel_round_fill(c, x + 2 * u, ry, w - 4 * u, rh - 2 * u, 2 * u, p->row_selected, 255);
    if (i == 0) {
      icon_path(c, ICON_SEARCH, x + 8 * u + main_px / 2, ry + rh / 2, main_px, p->muted);
      gba_text_w(c, x + 8 * u + main_px + 4 * u, ry + (rh - main_px) / 2, q[0] ? q : "SEARCH GAMES", main_px, main_sh,
                 q[0] ? p->label : p->muted, q[0] ? p->label_shadow : p->muted_shadow, 0, w - 20 * u - main_px);
    } else {
      gba_text(c, x + 8 * u, ry + (rh - main_px) / 2, i == 1 ? "CLEAR" : "DONE", main_px, main_sh,
               i == 2 ? p->value : p->label, i == 2 ? p->value_shadow : p->label_shadow);
    }
    if (i < 2)
      pd_fill(c, x + 6 * u, ry + rh - u, w - 12 * u, u, p->muted_shadow);
    hitSearchDialog[i][0] = x + 2 * u;
    hitSearchDialog[i][1] = ry;
    hitSearchDialog[i][2] = w - 4 * u;
    hitSearchDialog[i][3] = rh - 2 * u;
  }
}
static void draw_pills(struct pd_canvas *c) {
  const Look *p = look();
  int x = content_x;
  int view = library_native_view();
  hitPillN = 0;
  for (int v = 0; v < 8; v++) {
    if (!view_shown(v))
      continue;
    char n[16];
    snprintf(n, sizeof n, "%d", library_native_view_count_for(v));
    int icon_w = (v == 1 || v == 2) ? small_px + 3 * u : 0;
    int w = 7 * u * 2 + icon_w + ui_kit_text_width(PILL_LABEL[v], 1, small_px) + 3 * u +
            ui_kit_text_width(n, 1, small_px);
    bool on = v == view;
    if (on) {
      // QuickViewPills: CategoryArt's backdrop, two shades in 2u diagonal stripes, clipped to the pill.
      pixel_round_fill(c, x, pills_y, w, pill_h, 5 * u, PILL_COLOR[v], 255);
      for (int yy = 0; yy < pill_h; yy++)
        for (int xx = 0; xx < w; xx++)
          if (pixel_inside(w, pill_h, 5 * u, xx, yy) &&
              ((xx / (2 * u)) + (yy / (2 * u))) % 4 < 1)
            ui_kit_blend(c, x + xx, pills_y + yy, PILL_STRIPE[v], 255);
      pixel_round_ring(c, x, pills_y, w, pill_h, 5 * u, 2 * u, PILL_SHADOW[v], 0, 255);
    } else {
      pixel_round_fill(c, x, pills_y, w, pill_h, 5 * u, p->title_fill, 255);
      pixel_round_ring(c, x, pills_y, w, pill_h, 5 * u, 3 * u, PILL_COLOR[v], 0, 255);
    }
    int tx = x + 7 * u;
    if (v == 1 || v == 2) {
      const struct pd_mono *ic = v == 1 ? &PD_ICON_STAR : &PD_ICON_CLOCK;
      int cell = maxi(1, small_px / ic->h);
      for (int r = 0; r < ic->h; r++)
        for (int k = 0; k < ic->w && ic->rows[r][k]; k++)
          if (ic->rows[r][k] == '1')
            for (int yy = 0; yy < cell; yy++)
              for (int xx = 0; xx < cell; xx++)
                ui_kit_put(c, tx + k * cell + xx, pills_y + (pill_h - ic->h * cell) / 2 + r * cell + yy,
                           on ? 0xFFFFFF : PILL_COLOR[v]);
      tx += icon_w;
    }
    // QuickViewPill: white on the open pill; the category shadow on a light idle one, the window's text on dark.
    uint32_t ink = on ? 0xFFFFFF : (library_native_dark() ? p->title_text : PILL_SHADOW[v]);
    uint32_t sh = on ? PILL_SHADOW[v] : p->title_shadow;
    gba_text(c, tx, pills_y + (pill_h - small_px) / 2, PILL_LABEL[v], small_px, small_sh, ink, sh);
    tx += ui_kit_text_width(PILL_LABEL[v], 1, small_px) + 3 * u;
    uint32_t count = on ? ui_kit_mix(PILL_COLOR[v], 0xFFFFFF, 178) : p->muted;
    gba_text(c, tx, pills_y + (pill_h - small_px) / 2, n, small_px, small_sh, count,
             on ? 0xFFFFFFFF : p->muted_shadow);
    if (focus == 1 && on)
      focus_ring(c, x, pills_y, w, pill_h, 5 * u);
    hitPill[v][0] = x;
    hitPill[v][1] = pills_y;
    hitPill[v][2] = w;
    hitPill[v][3] = pill_h;
    hitPillN++;
    x += w + 4 * u;
  }
}

static void draw_cover(struct pd_canvas *c, int x, int y, int s, const struct library_native_game *g) {
  const Look *p = look();
  pixel_round_fill(c, x, y, s, s, 3 * u, 0x20242C, 255);
  if (g && g->cover && g->coverSize > 0) {
    for (int yy = 0; yy < s; yy++)
      for (int xx = 0; xx < s; xx++) {
        int sx = xx * g->coverSize / s, sy = yy * g->coverSize / s;
        ui_kit_put(c, x + xx, y + yy, g->cover[sy * g->coverSize + sx] & 0xFFFFFF);
      }
  } else {
    category_art(c, x, y, s, g ? g->category : 4);
  }
  pixel_round_ring(c, x, y, s, s, 3 * u, u, p->frame_light, 0, 255);
  pixel_round_ring(c, x, y, s, s, 3 * u, 2 * u, p->frame_dark, 0, 255);
}

static void draw_badge(struct pd_canvas *c, int x, int y, const char *text, uint32_t fill) {
  int tw = ui_kit_text_width(text, 1, small_px);
  int bw = tw + 8 * u, bh = small_px + 4 * u;
  pixel_round_fill(c, x, y, bw, bh, 2 * u, fill, 255);
  gba_text(c, x + 4 * u, y + 2 * u, text, small_px, small_sh, 0xFFFFFF, 0x99000000);
}
static const char *support_label(const struct library_native_game *g) {
  if (g->support == 3) return "BLOCKED";
  if (g->support == 2) return "NOT SUPPORTED";
  if (g->support == 1) return "PARTIALLY SUPPORTED";
  return NULL;
}
static void draw_list_card(struct pd_canvas *c, int i, int x, int y, int w, int h) {
  const Look *p = look();
  const struct library_native_game *g = library_native_at(i);
  if (!g)
    return;
  bool cursor = i == sel && focus == 0;
  bool on = cursor || g->playing; // LibraryScreen: the last-played row is white too
  option_list_window(c, x, y, w, h, on ? p->row_selected : p->list_fill);
  int pad = 9 * u;
  draw_cover(c, x + pad, y + pad, cover_sz, g);
  int tx = x + pad + cover_sz + 6 * u;
  int tw = w - (tx - x) - pad - 30 * u;
  const char *sup = support_label(g);
  int badge = (g->favorite ? small_px + 4 * u : 0) + (g->playing ? ui_kit_text_width("PLAYING", 1, small_px) + 4 * u : 0) +
              (g->hasSave ? small_px + 4 * u : 0) + (sup ? ui_kit_text_width(sup, 1, small_px) + 12 * u : 0);
  int titleW = tw - badge;
  if (titleW < 40 * u) titleW = 40 * u;
  gba_text_w(c, tx, y + pad, g->title, main_px, main_sh, p->label, p->label_shadow, 0, titleW);
  gba_text_w(c, tx, y + pad + main_px, g->path, small_px, small_sh, p->muted, p->muted_shadow, 0, tw);
  int titlePx = ui_kit_text_width(g->title, 1, main_px);
  if (titlePx > titleW) titlePx = titleW;
  int bx = tx + titlePx + 4 * u;
  if (g->favorite) {
    int cell = maxi(1, small_px / PD_ICON_STAR.h);
    for (int r = 0; r < PD_ICON_STAR.h; r++)
      for (int k = 0; k < PD_ICON_STAR.w && PD_ICON_STAR.rows[r][k]; k++)
        if (PD_ICON_STAR.rows[r][k] == '1')
          for (int yy = 0; yy < cell; yy++)
            for (int xx = 0; xx < cell; xx++)
              ui_kit_put(c, bx + k * cell + xx, y + pad + r * cell + yy, p->favorite);
    bx += small_px + 4 * u;
  }
  if (g->playing) {
    gba_text(c, bx, y + pad + (main_px - small_px) / 2, "PLAYING", small_px, small_sh, p->value, p->value_shadow);
    bx += ui_kit_text_width("PLAYING", 1, small_px) + 4 * u;
  }
  if (g->hasSave) {
    int cell = maxi(1, small_px / PD_ICON_DISC.h);
    for (int r = 0; r < PD_ICON_DISC.h; r++)
      for (int k = 0; k < PD_ICON_DISC.w && PD_ICON_DISC.rows[r][k]; k++)
        if (PD_ICON_DISC.rows[r][k] == '1')
          for (int yy = 0; yy < cell; yy++)
            for (int xx = 0; xx < cell; xx++)
              ui_kit_put(c, bx + k * cell + xx, y + pad + r * cell + yy, p->label);
  }
  if (sup) {
    uint32_t fill = g->support == 3 ? 0x202020 : g->support == 2 ? p->value : p->muted;
    draw_badge(c, bx, y + pad, sup, fill);
    bx += ui_kit_text_width(sup, 1, small_px) + 12 * u;
  }
  icon_path(c, ICON_MORE, x + w - pad - main_px / 4, y + h / 2, main_px / 2, p->muted);
  if (cursor)
    focus_ring(c, x, y, w, h, 2 * u);
  hitCard[i][0] = x;
  hitCard[i][1] = y;
  hitMenu[i][0] = x + w - pad - main_px / 2;
  hitMenu[i][1] = y + h / 2 - main_px / 4;
}
static void draw_grid_card(struct pd_canvas *c, int i, int x, int y, int w, int h) {
  const Look *p = look();
  const struct library_native_game *g = library_native_at(i);
  if (!g)
    return;
  bool cursor = i == sel && focus == 0;
  bool on = cursor || g->playing;
  option_list_window(c, x, y, w, h, on ? p->row_selected : p->list_fill);
  int pad = 9 * u;
  int cs = w - 2 * pad;
  draw_cover(c, x + pad, y + pad, cs, g);
  int by = y + pad + 3 * u;
  if (g->isNew) {
    draw_badge(c, x + pad + 3 * u, by, "NEW", p->new_badge);
    by += small_px + 6 * u;
  }
  const char *sup = support_label(g);
  if (sup) {
    uint32_t fill = g->support == 3 ? 0x202020 : g->support == 2 ? p->value : p->muted;
    draw_badge(c, x + pad + 3 * u, by, sup, fill);
  }
  gba_text_w(c, x + pad, y + pad + cs + 3 * u, g->title, small_px, small_sh, p->label, p->label_shadow, 0, cs - 18 * u);
  icon_path(c, ICON_MORE, x + w - pad - main_px / 4, y + pad + cs + 3 * u + small_px / 2, main_px / 2, p->muted);
  if (cursor)
    focus_ring(c, x, y, w, h, 2 * u);
  hitCard[i][0] = x;
  hitCard[i][1] = y;
  hitMenu[i][0] = x + w - pad - main_px / 2;
  hitMenu[i][1] = y + h - pad - small_px;
}

static void draw_legend_n(struct pd_canvas *c, const char *const *letters, const char *const *labels,
                          const uint32_t *colors, int n) {
  const Look *p = look();
  int face = main_px + 2 * u;
  int padx = 5 * u, pady = 3 * u, gap = 6 * u, inner = 3 * u;
  int w = padx * 2 + n * face + n * inner + (n - 1) * gap;
  for (int i = 0; i < n; i++) w += ui_kit_text_width(labels[i], 1, main_px);
  int h = face + pady * 2;
  int x = W - dpix(16) - w, y = H - dpix(16) - h;
  for (int i = 4; i >= 1; i--) {
    int g = i * u;
    pixel_round_fill(c, x - g, y - g, w + 2 * g, h + 2 * g, 3 * u + g, 0x000000, 18);
  }
  pixel_round_fill(c, x, y + 2 * u, w, h, 3 * u, 0x000000, 64);
  pixel_round_fill(c, x, y, w, h, 3 * u, p->title_fill, 240);
  int inset = 0;
  for (int i = 0; i < 2; i++) {
    pixel_round_ring(c, x + inset, y + inset, w - 2 * inset, h - 2 * inset, 3 * u - inset, p->title_widths[i] * u,
                     p->title_layers[i], 0, 240);
    inset += p->title_widths[i] * u;
  }
  int px = x + padx;
  for (int i = 0; i < n; i++) {
    pixel_round_fill(c, px, y + (h - face) / 2, face, face, face / 2, colors[i], 255);
    gba_text_w(c, px + face / 2, y + (h - main_px) / 2, letters[i], main_px, main_sh, 0xFFFFFF, 0x000000, 1, 0);
    int lx = px + face + inner;
    gba_text(c, lx, y + (h - main_px) / 2, labels[i], main_px, main_sh, p->label, p->label_shadow);
    hitLegend[i][0] = px;
    hitLegend[i][1] = y;
    hitLegend[i][2] = face + inner + ui_kit_text_width(labels[i], 1, main_px);
    hitLegend[i][3] = h;
    px = lx + ui_kit_text_width(labels[i], 1, main_px) + gap;
  }
}
static void draw_legend(struct pd_canvas *c) {
  static const char *const letters[4] = {"A", "B", "X", "Y"};
  static const uint32_t colors[4] = {0xD83A3A, 0xE8B020, 0x3A6AD8, 0x30A050};
  static const char *const labels[4] = {"OPEN", "OPTIONS", "SWAP", "SETTINGS"};
  draw_legend_n(c, letters, labels, colors, 4);
}
static void draw_media_legend(struct pd_canvas *c) {
  static const char *const letters[3] = {"A", "X", "B"};
  static const uint32_t colors[3] = {0xD83A3A, 0x3A6AD8, 0xE8B020};
  static const char *const labels[3] = {"PLAY", "LIST", "BACK"};
  draw_legend_n(c, letters, labels, colors, 3);
}static void draw_notice(struct pd_canvas *c) {
  Uint32 now = SDL_GetTicks();
  const char *text = notice[0] && now < noticeUntil ? notice
                     : now < library_native_notice_until() ? library_native_notice()
                                                            : NULL;
  if (!text || !text[0])
    return;
  const Look *p = look();
  int w = ui_kit_text_width(text, 1, small_px) + 16 * u, h = small_px + 8 * u;
  int x = (W - w) / 2, y = H - 40 * u;
  option_list_window(c, x, y, w, h, p->title_fill);
  gba_text(c, x + 8 * u, y + (h - small_px) / 2, text, small_px, small_sh, p->label, p->label_shadow);
}

/* ---- overlays ---- */
static void media_bg_free(void) {
  free(mediaBg);
  mediaBg = NULL;
  mediaBgSel = -1;
}

/* The media backdrop: fanart (here the cover, the only art the Switch library has) cropped to
   fill, under LauncherMediaPage's 0x66 -> 0xB3 -> 0xE6 black gradient. Built once per game. */
static void media_bg_build(const struct library_native_game *g) {
  int lookId = library_native_look_serial();
  if (mediaBg && mediaBgSel == sel && mediaBgLook == lookId && mediaBgW == W && mediaBgH == H &&
      mediaBgSerial == (g ? g->serial : 0))
    return;
  media_bg_free();
  mediaBg = malloc((size_t)W * H * 4);
  if (!mediaBg)
    return;
  if (bg) {
    memcpy(mediaBg, bg, (size_t)W * H * 4);
  } else {
    uint32_t page = look()->page;
    for (int i = 0; i < W * H; i++)
      mediaBg[i] = page;
  }
  if (g && g->cover && g->coverSize > 0) {
    int side = g->coverSize;
    float sx = (float)W / (float)side, sy = (float)H / (float)side;
    float scale = sx > sy ? sx : sy;
    int dw = (int)(side * scale + 0.5f), dh = dw;
    int ox = (W - dw) / 2, oy = (H - dh) / 2;
    for (int y = 0; y < H; y++) {
      int syy = (y - oy) * side / dw;
      if (syy < 0) syy = 0;
      if (syy >= side) syy = side - 1;
      for (int x = 0; x < W; x++) {
        int sxx = (x - ox) * side / dw;
        if (sxx < 0) sxx = 0;
        if (sxx >= side) sxx = side - 1;
        mediaBg[y * W + x] = g->cover[syy * side + sxx] & 0xFFFFFF;
      }
    }
  }
  for (int y = 0; y < H; y++) {
    int a = 0x66 + (0xE6 - 0x66) * y / (H ? H - 1 : 1);
    for (int x = 0; x < W; x++)
      mediaBg[y * W + x] = ui_kit_mix(mediaBg[y * W + x], 0x000000, a);
  }
  mediaBgSel = sel;
  mediaBgLook = lookId;
  mediaBgW = W;
  mediaBgH = H;
  mediaBgSerial = g ? g->serial : 0;
}

static void draw_image_fit(struct pd_canvas *c, int x, int y, int w, int h, const struct library_native_game *g) {
  if (!g || !g->cover || g->coverSize <= 0 || w <= 0 || h <= 0)
    return;
  int side = g->coverSize;
  int dim = mini(w, h);
  int dw = dim, dh = dim;
  int ox = x + (w - dw) / 2, oy = y + (h - dh) / 2;
  for (int yy = 0; yy < dh; yy++) {
    int sy = yy * side / dh;
    for (int xx = 0; xx < dw; xx++) {
      int sx = xx * side / dw;
      ui_kit_put(c, ox + xx, oy + yy, g->cover[sy * side + sx] & 0xFFFFFF);
    }
  }
}

static void draw_media(struct pd_canvas *c) {
  const Look *p = look();
  const struct library_native_game *g = library_native_at(sel);
  if (!g)
    return;
  media_bg_build(g);
  if (mediaBg)
    memcpy(c->px, mediaBg, (size_t)W * H * 4);
  int pad = dpix(16), gap = 4 * u, colgap = 6 * u;
  int leftW = (W - 2 * pad) * 40 / 100;
  int rightX = pad + leftW + colgap, rightW = W - pad - rightX;
  int rightH = H - 2 * pad;
  int logoH = rightH * 20 / 100;
  if (logoH > dpix(140)) logoH = dpix(140);
  if (logoH < main_px + 12 * u) logoH = main_px + 12 * u;
  const char *title = mediaName[0] ? mediaName : (g->title ? g->title : "");
  option_title_window(c, rightX, pad, rightW, logoH, title);
  int midY = pad + logoH + gap;
  int midH = (H - pad - midY - gap) * 55 / 100;
  int screenW = (rightW - gap) / 2;
  int screenH = midH;
  // Screen: a 3:2 framed picture, black behind (ContentScale.Fit).
  int sw = screenW, sh = sw * 2 / 3;
  if (sh > screenH) { sh = screenH; sw = sh * 3 / 2; }
  int sx = rightX + (screenW - sw) / 2, sy = midY + (screenH - sh) / 2;
  layered_box(c, sx, sy, sw, sh, 3 * u, p->title_layers, p->title_widths, 2, 0x000000);
  pd_clip(c, sx, sy, sw, sh);
  draw_image_fit(c, sx, sy, sw, sh, g);
  pd_unclip(c);
  // Box art down the left, whole in its frame; the screen without art.
  int boxSide = mini(leftW, H - 2 * pad);
  int bx = pad + (leftW - boxSide) / 2, by = pad + (H - 2 * pad - boxSide) / 2;
  draw_cover(c, bx, by, boxSide, g);
  // FactsWindow.
  int factsX = rightX + screenW + gap, factsW = rightW - screenW - gap;
  option_list_window(c, factsX, midY, factsW, midH, p->list_fill);
  media_info_load(g);
  mediaFactCount = 0;
#define MF_ADD(label, value) do { \
    if ((value) && (value)[0] && mediaFactCount < 8) { \
      snprintf(mediaFacts[mediaFactCount], sizeof mediaFacts[0], "%s", (value)); \
      mediaFactLabels[mediaFactCount] = (label); \
      mediaFactCount++; \
    } \
  } while (0)
  static const char *mediaFactLabels[8];
  MF_ADD("RELEASED", mediaReleased);
  MF_ADD("DEVELOPER", mediaDeveloper);
  MF_ADD("PUBLISHER", mediaPublisher);
  MF_ADD("GENRE", mediaGenre);
  MF_ADD("PLAYERS", mediaPlayers);
  char rating[48];
  snprintf(rating, sizeof rating, "%s", mediaRating);
  bool digits = mediaRating[0] != 0;
  for (const char *r = mediaRating; *r; r++)
    if (!isdigit((unsigned char)*r))
      digits = false;
  if (digits)
    snprintf(rating, sizeof rating, "%s / 20", mediaRating);
  MF_ADD("RATING", rating);
  char played[32];
  format_played(g->played, played, sizeof played);
  MF_ADD("LAST PLAYED", played[0] ? played : "NEVER");
  MF_ADD("SAVE", g->hasSave ? "YES" : "NONE");
#undef MF_ADD
  int frh = small_px + 4 * u;
  int fit = maxi(1, (midH - 8 * u) / frh);
  int show = mediaFactCount < fit ? mediaFactCount : fit;
  int fy = midY + (midH - show * frh) / 2;
  for (int i = 0; i < show; i++) {
    int ry = fy + i * frh;
    gba_text_w(c, factsX + 8 * u, ry + (frh - small_px) / 2, mediaFactLabels[i], small_px, small_sh, p->muted,
               p->muted_shadow, 0, factsW * 46 / 100);
    gba_text_w(c, factsX + factsW * 46 / 100, ry + (frh - small_px) / 2, mediaFacts[i], small_px, small_sh, p->value,
               p->value_shadow, 0, factsW * 54 / 100 - 8 * u);
  }
  // Story: AutoScroll, 3000 ms at each end, 40 ms a pixel.
  int storyY = midY + midH + gap, storyH = H - pad - storyY;
  option_list_window(c, rightX, storyY, rightW, storyH, p->list_fill);
  const char *story = mediaInfoFound && mediaSynopsis[0] ? mediaSynopsis
                       : "ScreenScraper has nothing for this game yet.";
  int tw = rightW - 16 * u, th = storyH - 12 * u;
  int readPx = maxi(12, small_px * 5 / 8);
  int readLh = readPx * 3 / 2;
  int total = 0;
  // count the wrapped lines first, so the scroll knows its overflow
  {
    char probe[4096];
    snprintf(probe, sizeof probe, "%s", story);
    char *p2 = probe;
    while (*p2) {
      int used = 0;
      while (*p2) {
        while (*p2 == ' ') p2++;
        if (!*p2) break;
        char *e = p2;
        while (*e && *e != ' ') e++;
        char word[256];
        int n = (int)(e - p2);
        if (n > 255) n = 255;
        memcpy(word, p2, n);
        word[n] = 0;
        char cand[512];
        snprintf(cand, sizeof cand, "%s%s%s", used ? " " : "", used ? "" : "", word);
        (void)cand;
        int add = (used ? ui_kit_text_width(" ", DOC_FONT, readPx) : 0) + ui_kit_text_width(word, DOC_FONT, readPx);
        if (used && used + add > tw) break;
        used += add;
        p2 = e;
      }
      total += readLh;
      if (!*p2) break;
    }
  }
  int overflow = maxi(0, total - th);
  int offset = 0;
  if (overflow > 0) {
    if (mediaStoryTouch) {
      offset = (int)mediaStoryOffset;
      if (offset < 0) offset = 0;
      if (offset > overflow) offset = overflow;
    } else {
      int cycle = 6000 + overflow * 40;
      int t = (int)(SDL_GetTicks() % (Uint32)cycle);
      if (t < 3000) offset = 0;
      else if (t < 3000 + overflow * 40) offset = (t - 3000) / 40;
      else if (t < cycle - 3000) offset = overflow;
      else offset = overflow - (t - (cycle - 3000)) / 40;
    }
  }
  int ty = storyY + 6 * u - offset;
  pd_clip(c, rightX + 8 * u, storyY + 6 * u, tw, th);
  {
    char body[4096];
    snprintf(body, sizeof body, "%s", story);
    char *p2 = body;
    while (*p2) {
      int used = 0;
      char line[1024] = {0};
      while (*p2) {
        while (*p2 == ' ') p2++;
        if (!*p2) break;
        char *e = p2;
        while (*e && *e != ' ') e++;
        char word[256];
        int n = (int)(e - p2);
        if (n > 255) n = 255;
        memcpy(word, p2, n);
        word[n] = 0;
        char cand[1024];
        snprintf(cand, sizeof cand, "%s %s", line, word);
        if (used && ui_kit_text_width(cand, DOC_FONT, readPx) > tw) break;
        char next[1024];
        snprintf(next, sizeof next, "%s%s%s", line, used ? " " : "", word);
        snprintf(line, sizeof line, "%s", next);
        used = 1;
        p2 = e;
      }
      if (ty + readLh > storyY && ty < storyY + storyH)
        ui_kit_text_draw(c, rightX + 8 * u, ty, line, DOC_FONT, readPx, p->label, p->label_shadow, 0);
      ty += readLh;
      if (!*p2) break;
    }
  }
  pd_unclip(c);
  draw_media_legend(c);
}

/* ---- overlays ---- */
static void dim_alpha(struct pd_canvas *c, int alpha) {
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      ui_kit_blend(c, x, y, 0x000000, alpha);
}
static void dim(struct pd_canvas *c) { dim_alpha(c, 230); }
static void overlay_window(struct pd_canvas *c, int w, int h, const char *title) {
  dim(c);
  int x = (W - w) / 2, y = (H - h) / 2;
  option_title_window(c, x, y, w, main_px + 12 * u, title);
  option_list_window(c, x, y + main_px + 12 * u, w, h - main_px - 12 * u, look()->list_fill);
}
static void draw_mono_icon(struct pd_canvas *c, const struct pd_mono *icon, int cx, int cy, int size, uint32_t color) {
  int cell = maxi(1, size / icon->w);
  int w = icon->w * cell, h = icon->h * cell, x0 = cx - w / 2, y0 = cy - h / 2;
  for (int r = 0; r < icon->h; r++)
    for (int k = 0; k < icon->w && icon->rows[r][k]; k++)
      if (icon->rows[r][k] == '1')
        for (int yy = 0; yy < cell; yy++)
          for (int xx = 0; xx < cell; xx++)
            ui_kit_put(c, x0 + k * cell + xx, y0 + r * cell + yy, color);
}
static void menu_build(void) {
  const struct library_native_game *g = library_native_at(sel);
  gmCount = 0;
  if (!g)
    return;
#define GM_ADD(action, enabled) do { gmAction[gmCount] = (action); gmEnabled[gmCount] = (enabled); gmCount++; } while (0)
  // romMenuItems(), in order. Rows whose switch backend is not real stay visible but muted and are skipped by the
  // cursor (no dead button): REPLACE/SET/RESET COVER, LINK PLAY, LOAD SAVE, SAVE EDITOR, SAVE FOLDER and CHEATS.
  GM_ADD(GM_FAVORITE, true);
  GM_ADD(GM_INFO, true);
  GM_ADD(GM_RENAME, true);
  GM_ADD(GM_REPLACE, true);
  GM_ADD(GM_SET_COVER, true);
  GM_ADD(GM_RESET_COVER, true);
  if (g->category == 2 || g->category == 4) GM_ADD(GM_LINK, false); // GBA / a GBA hack
  GM_ADD(GM_LOAD, false);
  GM_ADD(GM_RESTORE, true);
  if (g->category != 0 && g->category != 1) GM_ADD(GM_EDITOR, false); // not Game Boy / Color
  GM_ADD(GM_FOLDER, false);
  GM_ADD(GM_DEFAULT_SAVE, false);
  GM_ADD(GM_CHEATS, g->category == 2 || g->category == 4);
  GM_ADD(GM_ADD_HOME, false);
  GM_ADD(GM_HIDE, true);
  GM_ADD(GM_DELETE, true);
#undef GM_ADD
}
static const char *menu_label(int action, const struct library_native_game *g) {
  switch (action) {
  case GM_FAVORITE: return g->favorite ? "UNFAVORITE" : "FAVORITE";
  case GM_INFO: return "INFO";
  case GM_RENAME: return "RENAME";
  case GM_REPLACE: return "REPLACE COVER";
  case GM_SET_COVER: return "SET COVER";
  case GM_RESET_COVER: return "RESET COVER";
  case GM_LINK: return "LINK PLAY";
  case GM_LOAD: return "LOAD SAVE";
  case GM_RESTORE: return "RESTORE BACKUP";
  case GM_EDITOR: return "SAVE EDITOR";
  case GM_FOLDER: return "SAVE FOLDER";
  case GM_DEFAULT_SAVE: return "DEFAULT SAVE FOLDER";
  case GM_CHEATS: return "CHEATS";
  case GM_ADD_HOME: return "ADD TO HOME";
  case GM_HIDE: return "HIDE";
  default: return "DELETE";
  }
}
static const char *menu_path(int action, const struct library_native_game *g, const struct pd_mono **pixel) {
  *pixel = NULL;
  switch (action) {
  case GM_FAVORITE:
    if (g->favorite) return ICON_LIB_STAR_BORDER;
    *pixel = &PD_ICON_STAR;
    return NULL;
  case GM_INFO: *pixel = &PD_ICON_INFO; return NULL;
  case GM_RENAME: return ICON_MATERIAL_EDIT;
  case GM_REPLACE: return ICON_SEARCH;
  case GM_SET_COVER: return ICON_LIB_IMAGE;
  case GM_RESET_COVER: return ICON_REFRESH;
  case GM_LINK: return ICON_LIB_LINK;
  case GM_LOAD: return ICON_LIB_FILE_OPEN;
  case GM_RESTORE: return ICON_LIB_HISTORY;
  case GM_EDITOR: return ICON_LIB_INVENTORY2;
  case GM_FOLDER: return ICON_LIB_FOLDER;
  case GM_DEFAULT_SAVE: return ICON_LIB_FOLDER_OFF;
  case GM_CHEATS: return ICON_LIB_CODE;
  case GM_ADD_HOME: return ICON_MATERIAL_HOME;
  case GM_HIDE: return ICON_LIB_VISIBILITY_OFF;
  default: return ICON_MATERIAL_DELETE;
  }
}
static int menu_first(void) {
  for (int i = 0; i < gmCount; i++)
    if (gmEnabled[i])
      return i;
  return 0;
}
static int menu_move(int from, int dir) {
  for (int i = from + dir; i >= 0 && i < gmCount; i += dir)
    if (gmEnabled[i])
      return i;
  return from;
}
static void draw_menu(struct pd_canvas *c) {
  const Look *p = look();
  const struct library_native_game *g = library_native_at(sel);
  if (!g)
    return;
  menu_build();
  if (!gmCount)
    return;
  // LauncherMenuOverlay's MENU_SCRIM: the list dimmed, still readable.
  dim_alpha(c, 115);
  int row_h = maxi(dpix(48), main_px + 16 * u), icon = dpix(24), pad = dpix(16);
  int half = (gmCount + 1) / 2;
  int cw[2] = {0, 0};
  for (int i = 0; i < gmCount; i++) {
    int col = i < half ? 0 : 1;
    int tw = ui_kit_text_width(menu_label(gmAction[i], g), 1, main_px);
    cw[col] = maxi(cw[col], tw + icon + 10 * u);
  }
  int w = cw[0] + cw[1] + 2 * pad + 2 * u;
  int rows = maxi(half, gmCount - half);
  int h = rows * row_h + 2 * pad;
  int gx, gy, gw, gh;
  card_rect(sel, &gx, &gy, &gw, &gh);
  (void)gx;
  (void)gw;
  // The popup hangs from the row's dots, as Material's DropdownMenu does: its right edge at the dots, its top at the row.
  int x = hitMenu[sel][0] - w, y = gy;
  x = mini(maxi(x, railW + 8 * u), W - w - 8 * u);
  y = mini(maxi(y, 8 * u), H - h - 8 * u);
  layered_box(c, x, y, w, h, 0, p->title_layers, p->title_widths, 2, p->title_fill);
  pd_fill(c, x + cw[0] + pad, y + pad, u, h - 2 * pad, p->muted);
  hitGameMenuItemN = 0;
  for (int i = 0; i < gmCount; i++) {
    int col = i < half ? 0 : 1;
    int start = col ? half : 0;
    int cx = x + pad + (col ? cw[0] + 2 * u : 0);
    int ry = y + pad + (i - start) * row_h;
    bool enabled = gmEnabled[i], lit = enabled && i == menuSel;
    uint32_t fg = !enabled ? p->muted : gmAction[i] == GM_DELETE ? p->value : p->label;
    uint32_t sh = !enabled ? p->muted_shadow : gmAction[i] == GM_DELETE ? p->value_shadow : p->label_shadow;
    if (lit)
      pixel_round_fill(c, cx - 2 * u, ry, cw[col] - 2 * u, row_h - 2 * u, 2 * u, p->row_selected, 255);
    const struct pd_mono *pix = NULL;
    const char *path = menu_path(gmAction[i], g, &pix);
    int ix = cx + icon / 2, iy = ry + (row_h - 2 * u) / 2;
    if (pix)
      draw_mono_icon(c, pix, ix, iy, icon, fg);
    else if (path)
      icon_path(c, path, ix, iy, icon, fg);
    gba_text_w(c, cx + icon + 6 * u, ry + (row_h - 2 * u - main_px) / 2, menu_label(gmAction[i], g), main_px, main_sh,
               fg, sh, 0, cw[col] - icon - 10 * u);
    hitGameMenu[i][0] = cx;
    hitGameMenu[i][1] = ry;
    hitGameMenu[i][2] = cw[col];
    hitGameMenu[i][3] = row_h;
    hitGameMenuItemN++;
  }
}
static void draw_page_title(struct pd_canvas *c, const char *title) {
  option_title_window(c, header_x, header_y, header_w, header_h, title);
  hitHeaderN = 0;
  memset(hitSearch, 0, sizeof hitSearch);
}

static bool setting_focusable(int row);
static bool setting_opens_page(int row);
static int settings_total_height(void);
static int settings_row_y(int wanted) {
  int count = library_native_setting_count(), y = 8 * u;
  const char *last = "";
  for (int i = 0; i < count; i++) {
    if (i == count - 2 && !library_native_hidden_count())
      continue;
    const char *g = library_native_setting_group(i);
    if (strcmp(last, g)) {
      y += group_h;
      last = g;
    }
    if (i == wanted)
      return y;
    y += setting_row_h;
  }
  return -1;
}
static void draw_settings(struct pd_canvas *c) {
  const Look *p = look();
  int count = library_native_setting_count();
  if (count < 2)
    return;
  int total = settings_total_height();
  int maxScroll = maxi(0, total - page_h + 8 * u);
  if (settingsSel < 0 || settingsSel >= count || !setting_focusable(settingsSel)) {
    settingsSel = 0;
    while (settingsSel < count - 1 && !setting_focusable(settingsSel))
      settingsSel++;
  }
  int cursorY = settings_row_y(settingsSel);
  if (cursorY >= 0) {
    if (cursorY - 4 * u < settingsScroll)
      settingsScroll = cursorY - 4 * u;
    if (cursorY + setting_row_h + 4 * u > settingsScroll + page_h)
      settingsScroll = cursorY + setting_row_h + 4 * u - page_h;
  }
  if (settingsScroll < 0)
    settingsScroll = 0;
  if (settingsScroll > maxScroll)
    settingsScroll = maxScroll;

  option_list_window(c, content_x, page_y, content_w, page_h, p->list_fill);
  pd_clip(c, content_x + 4 * u, page_y + 4 * u, content_w - 8 * u, page_h - 8 * u);
  int x = content_x + 10 * u, rw = content_w - 20 * u;
  int y = page_y + 6 * u - settingsScroll;
  const char *last = "";
  hitSettingN = 0;
  for (int i = 0; i < count; i++) {
    if (i == count - 2 && !library_native_hidden_count())
      continue;
    const char *g = library_native_setting_group(i);
    if (strcmp(last, g)) {
      gba_text(c, x + 2 * u, y + 3 * u, g, main_px, main_sh, p->value, p->value_shadow);
      y += group_h;
      last = g;
    }
    char label[64], value[64];
    library_native_setting_row(i, label, sizeof label, value, sizeof value);
    bool lit = focus == 4 && i == settingsSel;
    bool can = library_native_setting_steppable(i);
    if (lit)
      pixel_round_fill(c, x, y, rw, setting_row_h - 2 * u, 2 * u, p->row_selected, 255);
    int ty = y + (setting_row_h - 2 * u - main_px) / 2;
    gba_text(c, x + 8 * u, ty, label, main_px, main_sh, can ? p->label : p->muted,
             can ? p->label_shadow : p->muted_shadow);
    int cw = setting_opens_page(i) ? 8 * u : 0;
    gba_text_w(c, x + rw - 10 * u - cw, ty, value, main_px, main_sh, can ? p->value : p->muted,
               can ? p->value_shadow : p->muted_shadow, 2, rw / 2);
    if (cw)
      pd_triangle(c, x + rw - 10 * u, ty + main_px / 4, main_px / 2, PD_RIGHT, p->value);
    hitSetting[hitSettingN][0] = i;
    hitSetting[hitSettingN][1] = y;
    hitSettingN++;
    y += setting_row_h;
  }
  pd_unclip(c);
}

/* ---- Android SettingsActivity: the 28 screens ------------------------------------------------ */
static void say(const char *s);
static void sayf(const char *fmt, const char *arg);
static void doc_lines_free(void);
static const char *const SET_GROUPS[9] = {"", "FF / SPEED", "SOUND", "SCREEN", "LIBRARY", "ONLINE", "CO-OP", "CONTROLS", "APP"};
static const char *const SET_GROUP_TABS[9] = {"ALL", "SPEED", "SOUND", "SCREEN", "LIBRARY", "ONLINE", "CO-OP", "CONTROLS", "APP"};
static char settingsCoverPath[32][PATH_MAX];
static char settingsCoverName[32][128];
static int settingsCoverN;
static bool settingsCoverLoaded;

static void srow_add(const char *group, const char *label, const char *value, const char *sub, int action, int target,
                     int enabled) {
  if (settingsRowN >= SETTINGS_ROWS_MAX)
    return;
  struct settings_row *r = &settingsRows[settingsRowN++];
  snprintf(r->group, sizeof r->group, "%s", group ? group : "");
  snprintf(r->label, sizeof r->label, "%s", label ? label : "");
  snprintf(r->value, sizeof r->value, "%s", value ? value : "");
  snprintf(r->sub, sizeof r->sub, "%s", sub ? sub : "");
  r->action = action;
  r->target = target;
  r->enabled = enabled;
}

static const char *settings_screen_title(int screen) {
  switch (screen) {
  case SS_SPEED: return "SPEED OPTIONS";
  case SS_DISPLAY: return "DISPLAY OPTIONS";
  case SS_HOTKEYS: return "HOTKEYS";
  case SS_CONTROLS: return "GAME BUTTONS";
  case SS_SHADERS: return "SHADERS";
  case SS_FIELD_HUD: return "HUD";
  case SS_QUICK_MENU: return "QUICK MENU";
  case SS_TOUCH: return "TOUCH CONTROLS";
  case SS_OVERLAYS: return "OVERLAY";
  case SS_FOLDERS: return "FOLDERS";
  case SS_ROMS_FOLDERS: return "ROMS FOLDERS";
  case SS_SAVES_FOLDER: return "GAME SAVES";
  case SS_SAVE_SEARCH: return "ALSO LOOK IN";
  case SS_STATES_FOLDER: return "SAVE STATES";
  case SS_BACKUPS: return "SAVE BACKUPS";
  case SS_COVER_ART: return "COVER ART";
  case SS_SCREENSCRAPER: return "ScreenScraper";
  case SS_HIDDEN: return "HIDDEN GAMES";
  case SS_ACHIEVEMENTS: return "RetroAchievements";
  case SS_CHEATS: return "CHEATS";
  case SS_CHEAT_ADD: return "ADD CODE";
  case SS_LICENSES: return "LICENSES";
  case SS_HELP: return "HELP";
  case SS_COOP_PAIR:
  case SS_COOP_JOIN: return "PAIR";
  case SS_COOP_PARTNERS: return "PARTNERS";
  case SS_COOP_RELAY: return "RELAY";
  default: return "SETTINGS";
  }
}

static int settings_group_id(const char *name) {
  for (int i = 1; i < 9; i++)
    if (!strcmp(SET_GROUPS[i], name))
      return i;
  return 0;
}

static void settings_cover_scan(void) {
  if (settingsCoverLoaded)
    return;
  settingsCoverLoaded = true;
  settingsCoverN = 0;
  char dir[PATH_MAX];
  snprintf(dir, sizeof dir, "%s/covers", library_native_data_dir());
  DIR *d = opendir(dir);
  if (!d)
    return;
  struct dirent *e;
  while ((e = readdir(d)) && settingsCoverN < 32) {
    size_t n = strlen(e->d_name);
    if (n < 5 || strcasecmp(e->d_name + n - 4, ".png"))
      continue;
    snprintf(settingsCoverName[settingsCoverN], sizeof settingsCoverName[0], "%s", e->d_name);
    snprintf(settingsCoverPath[settingsCoverN], sizeof settingsCoverPath[0], "%s/%s", dir, e->d_name);
    settingsCoverN++;
  }
  closedir(d);
}

static void settings_enter(int screen) {
  settingsScreen = screen;
  settingsSel = 0;
  settingsScroll = 0;
  settingsCoverLoaded = false;
  if (screen == SS_CHEATS || screen == SS_CHEAT_ADD) {
    const struct library_native_game *g = library_native_at(sel);
    if (!cheatsOpened || screen == SS_CHEATS) {
      if (g && (g->category == 2 || g->category == 4))
        pd_cheats_open_rom(g->path, library_native_data_dir());
      else
        pd_cheats_none();
      cheatsOpened = true;
    }
    if (screen == SS_CHEAT_ADD) {
      cheatCode[0] = cheatName[0] = 0;
      cheatType = 0;
    }
  }
  dirty = true;
}

static void settings_build(void) {
  settingsRowN = 0;
  char v[96];
  int screen = settingsScreen;
  if (screen == SS_HOME) {
    srow_add("", "DESCRIPTIONS", settingsDescriptions ? "SHOWN" : "HIDDEN", "The grey line under each setting", SA_DESC, 0, 1);
    srow_add("", "GROUP TABS", settingsTabs ? "SHOWN" : "HIDDEN", "The group buttons beside this list", SA_TABS, 0, 1);
    srow_add("FF / SPEED", "FF SPEED", "4x", NULL, SA_NOTICE, 0, 1);
    srow_add("FF / SPEED", "REWIND", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("FF / SPEED", "SPEED OPTIONS", NULL, "FF mode and FF music", SA_OPEN, SS_SPEED, 1);
    srow_add("SOUND", "GAME VOLUME", "100%", NULL, SA_NOTICE, 0, 1);
    srow_add("SOUND", "MUTE GAME", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("SOUND", "AUDIO EFFECTS", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "ASPECT", library_native_aspect_name(), "Original shape, stretched, or more of the map", SA_ASPECT, 0, 1);
    srow_add("SCREEN", "AUTO ZOOM IN", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "LOOK AROUND", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "DS CORE", "N/A", "No DS core in this NRO", SA_NOTICE, 0, 0);
    srow_add("SCREEN", "DS RESOLUTION", "N/A", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "DS CPU BOOST", "N/A", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "DS TOUCH SCREEN", "N/A", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "DS LAYOUT", "N/A", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "HUD", "ON", "Party, minimap and bag over the game", SA_OPEN, SS_FIELD_HUD, 1);
    srow_add("SCREEN", "HIDE BATTLE MENU", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "BATTLE BUTTONS", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "DISPLAY OPTIONS", NULL, "Status bar, shaders, overlay", SA_OPEN, SS_DISPLAY, 1);
    srow_add("SCREEN", "COMPANION VIEW", "SIDE PANEL", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "FOLD LAYOUT", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "TABLETOP CONTROLS", "BOTTOM", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "COMPANION BUTTON", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "SWAP SCREENS", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "SINGLE SCREEN", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("SCREEN", "THEME", library_native_theme_name(), NULL, SA_THEME, 0, 1);
    srow_add("SCREEN", "COMPANION LOOK", "CLASSIC", NULL, SA_NOTICE, 0, 1);
    srow_add("SCREEN", "DARK MODE", library_native_dark() ? "ON" : "OFF", NULL, SA_DARK, 0, 1);
    srow_add("SCREEN", "FONT", ui_kit_font_mode() ? "PIXEL OPERATOR" : "PIXEL SMALL", "PIXEL SMALL by default; Atkinson for long reading", SA_FONT, 0, 1);
    srow_add("SCREEN", "FPS / CPU", "OFF", "Speed and CPU use in the game's corner", SA_NOTICE, 0, 1);
    srow_add("LIBRARY", "RESUME GAMES", "ON", "Open a game right where you left it", SA_NOTICE, 0, 1);
    srow_add("LIBRARY", "GAME NAMES", "GAME TITLE", "How the library names your games", SA_NOTICE, 0, 1);
    srow_add("LIBRARY", "SUPPORTED ONLY", "OFF", "Hide games the companion can't read", SA_NOTICE, 0, 1);
    srow_add("LIBRARY", "DUAL-SCREEN LAUNCHER", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("LIBRARY", "COVER ART", "ON", "Box art from RetroAchievements and SteamGridDB", SA_OPEN, SS_COVER_ART, 1);
    srow_add("LIBRARY", "ScreenScraper", "OFF", NULL, SA_OPEN, SS_SCREENSCRAPER, 1);
    srow_add("LIBRARY", "FOLDERS", NULL, "Where ROMs, saves and states live", SA_OPEN, SS_FOLDERS, 1);
    snprintf(v, sizeof v, "%d", library_native_hidden_count());
    srow_add("LIBRARY", "HIDDEN GAMES", library_native_hidden_count() ? v : "NONE", NULL, SA_OPEN, SS_HIDDEN, 1);
    srow_add("LIBRARY", "CHEATS", "OPEN", "GameShark, Action Replay and CodeBreaker codes", SA_OPEN, SS_CHEATS, 1);
    srow_add("ONLINE", "RetroAchievements", "OFF", NULL, SA_OPEN, SS_ACHIEVEMENTS, 1);
    srow_add("CO-OP", "PAIR", NULL, "Link one of your Emerald saves with a friend's", SA_OPEN, SS_COOP_PAIR, 1);
    srow_add("CO-OP", "PARTNERS", "NONE", NULL, SA_OPEN, SS_COOP_PARTNERS, 1);
    srow_add("CO-OP", "NEARBY RANGE", "STANDARD", NULL, SA_NOTICE, 0, 0);
    srow_add("CO-OP", "RELAY", "DEFAULT", NULL, SA_OPEN, SS_COOP_RELAY, 1);
    srow_add("CO-OP", "RELAY ONLY", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("CO-OP", "PLAY TOGETHER ONLY", "NOT CONNECTED", NULL, SA_NOTICE, 0, 0);
    srow_add("CONTROLS", "GAME BUTTONS", NULL, "Key bindings: which button presses A, B, START...", SA_OPEN, SS_CONTROLS, 1);
    srow_add("CONTROLS", "HOTKEYS", "ON", "Button combos for states, FF and more", SA_OPEN, SS_HOTKEYS, 1);
    srow_add("CONTROLS", "QUICK MENU", NULL, "Actions on a held button", SA_OPEN, SS_QUICK_MENU, 1);
    srow_add("CONTROLS", "TOUCH CONTROLS", "AUTO", "The on-screen buttons: layout, look, skins", SA_OPEN, SS_TOUCH, 1);
    srow_add("APP", "VERSION", "1.6.2.2", NULL, SA_NOTICE, 0, 0);
    srow_add("APP", "BETA UPDATES", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("APP", "RUN SETUP", NULL, "First-time setup again: folders, buttons, art", SA_NOTICE, 0, 0);
    srow_add("APP", "CRASH REPORTS", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("APP", "TIPS", "ON", "Now and then, a feature you haven't tried yet", SA_NOTICE, 0, 1);
    srow_add("APP", "LICENSES", NULL, NULL, SA_OPEN, SS_LICENSES, 1);
    srow_add("APP", "LANGUAGE", "AUTO", NULL, SA_NOTICE, 0, 1);
    srow_add("APP", "DISCORD", NULL, NULL, SA_NOTICE, 0, 0);
    srow_add("APP", "HELP", NULL, NULL, SA_HELP, 0, 1);
    return;
  }
  if (screen == SS_SPEED) {
    srow_add("", "FF MODE", "SMART", "SMART slows down for menus and the map", SA_NOTICE, 0, 1);
    srow_add("", "FF MUSIC", "STEADY", "What you hear while fast-forwarding", SA_NOTICE, 0, 1);
  } else if (screen == SS_DISPLAY) {
    srow_add("", "STATUS BAR", "OFF", "Place, money, clock and battery", SA_NOTICE, 0, 1);
    srow_add("", "SHADERS", "LCD", "LCD, CRT and scanline looks, smoothing", SA_OPEN, SS_SHADERS, 1);
    srow_add("", "OVERLAY", "NONE", "A frame around the game", SA_OPEN, SS_OVERLAYS, 1);
    srow_add("", "LIGHT COMPANION", "AUTO", "For slow devices: fewer redraws, no animations", SA_NOTICE, 0, 1);
    srow_add("", "UPRIGHT COMPANION", "BOTTOM", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_HOTKEYS) {
    static const char *const acts[] = {"SAVE STATE", "LOAD STATE", "UNDO SAVE", "UNDO LOAD", "SLOT NEXT", "SLOT PREV",
      "FF HOLD", "FF TOGGLE", "SPEED CYCLE", "SLOWMO HOLD", "REWIND HOLD", "ZOOM", "SOFT RESET", "EXIT GAME",
      "RESTART GAME", "CLOSE APP", "QUICK MENU", "COMPANION", "MUTE", "FREE FLIGHT", "TOUCH SCREEN", "DS LAYOUT"};
    for (int i = 0; i < (int)(sizeof acts / sizeof *acts); i++)
      srow_add("HOTKEYS", acts[i], "UNBOUND", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_CONTROLS) {
    static const char *const btns[] = {"A", "B", "L", "R", "START", "SELECT", "D-PAD", "L2", "R2", "ANALOG STICK"};
    for (int i = 0; i < (int)(sizeof btns / sizeof *btns); i++)
      srow_add("GAME BUTTONS", btns[i], "DEFAULT", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_SHADERS) {
    srow_add("", "FILTER", "NONE", NULL, SA_NOTICE, 0, 1);
    srow_add("", "GRID", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("", "SMOOTHING", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("", "GBA COLORS", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("", "UNLIT SCREEN", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("", "ON COMPANION", "OFF", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_FIELD_HUD) {
    srow_add("", "HUD", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("", "LAYOUT", "TOP LEFT", NULL, SA_NOTICE, 0, 1);
    srow_add("", "LOOK", "CLASSIC", NULL, SA_NOTICE, 0, 1);
    srow_add("", "SIZE", "MEDIUM", NULL, SA_NOTICE, 0, 1);
    srow_add("PARTS", "PARTY", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("PARTS", "MINIMAP", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("PARTS", "BAG", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("PARTS", "BALLS", "ON", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_QUICK_MENU) {
    srow_add("", "STYLE", "RING", NULL, SA_NOTICE, 0, 1);
    srow_add("", "LABELS", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("", "HOTKEY", "L3", NULL, SA_NOTICE, 0, 1);
    static const char *const acts[] = {"SAVE STATE", "LOAD STATE", "REWIND", "FLY", "REPEL", "HEAL", "BIKE", "ROD",
      "PC", "BAG", "MAP", "DEX", "PARTY", "STATES", "SETTINGS"};
    for (int i = 0; i < (int)(sizeof acts / sizeof *acts); i++)
      srow_add("ACTIONS", acts[i], "ON", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_TOUCH) {
    srow_add("", "SHOW", "AUTO", NULL, SA_NOTICE, 0, 1);
    srow_add("", "LAYOUT", "STANDARD", NULL, SA_NOTICE, 0, 1);
    srow_add("", "SIZE", "100%", NULL, SA_NOTICE, 0, 1);
    srow_add("", "LOOK", "CLASSIC", NULL, SA_NOTICE, 0, 1);
    srow_add("", "OPACITY", "60%", NULL, SA_NOTICE, 0, 1);
    srow_add("", "HAPTICS", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("", "EDIT LAYOUT", NULL, "Move and resize the on-screen buttons", SA_NOTICE, 0, 0);
  } else if (screen == SS_OVERLAYS) {
    srow_add("BUILT-IN", "NONE", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("BUILT-IN", "DAISY", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("BUILT-IN", "BEZEL", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("IMPORTED", "NONE YET: IMPORT FILE BELOW", NULL, NULL, SA_NOTICE, 0, 0);
    srow_add("", "IMPORT FILE", NULL, "A RetroArch overlay or a PNG", SA_NOTICE, 0, 0);
    srow_add("", "REMOVE", NULL, NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_FOLDERS) {
    snprintf(v, sizeof v, "%s/roms", library_native_data_dir());
    srow_add("", "ROMS FOLDERS", v, NULL, SA_OPEN, SS_ROMS_FOLDERS, 1);
    snprintf(v, sizeof v, "%s/saves", library_native_data_dir());
    srow_add("", "GAME SAVES", v, NULL, SA_OPEN, SS_SAVES_FOLDER, 1);
    snprintf(v, sizeof v, "%s/states", library_native_data_dir());
    srow_add("", "SAVE STATES", v, NULL, SA_OPEN, SS_STATES_FOLDER, 1);
    snprintf(v, sizeof v, "%s/backups", library_native_data_dir());
    srow_add("", "SAVE BACKUPS", v, NULL, SA_OPEN, SS_BACKUPS, 1);
    srow_add("", "ALSO LOOK IN", "NONE", NULL, SA_OPEN, SS_SAVE_SEARCH, 1);
  } else if (screen == SS_ROMS_FOLDERS) {
    snprintf(v, sizeof v, "%s/roms", library_native_data_dir());
    srow_add("LINKED", v, "RESCANNED", NULL, SA_NOTICE, 0, 1);
    srow_add("", "ADD A ROMS FOLDER", NULL, NULL, SA_NOTICE, 0, 0);
    srow_add("", "RESCAN", NULL, NULL, SA_NOTICE, 0, 1);
    srow_add("", "REMOVE", NULL, NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_SAVES_FOLDER) {
    snprintf(v, sizeof v, "%s/saves", library_native_data_dir());
    srow_add("", "CURRENT FOLDER", v, NULL, SA_NOTICE, 0, 0);
    srow_add("", "SAME AS THE ROM", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("", "PICK A FOLDER", NULL, NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_SAVE_SEARCH) {
    srow_add("", "NONE", NULL, "No extra save folders", SA_NOTICE, 0, 0);
    srow_add("", "ADD A FOLDER", NULL, NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_STATES_FOLDER) {
    snprintf(v, sizeof v, "%s/states", library_native_data_dir());
    srow_add("", "CURRENT FOLDER", v, NULL, SA_NOTICE, 0, 0);
    srow_add("", "SAME AS GAME SAVES", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("", "PICK A FOLDER", NULL, NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_BACKUPS) {
    snprintf(v, sizeof v, "%s/backups", library_native_data_dir());
    srow_add("", "FOLDER", v, NULL, SA_NOTICE, 0, 0);
    srow_add("", "AUTO BACKUP", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("", "KEEP", "10", NULL, SA_NOTICE, 0, 1);
    int n = library_native_backup_count(sel);
    if (!n)
      srow_add("BACKUPS", "NO BACKUPS YET", NULL, NULL, SA_NOTICE, 0, 0);
    for (int i = 0; i < n && i < 12; i++)
      srow_add("BACKUPS", library_native_backup_name(sel, i), "RESTORE", NULL, SA_RESTORE, i, 1);
  } else if (screen == SS_COVER_ART) {
    srow_add("", "STEAMGRIDDB", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("", "RETROACHIEVEMENTS", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("", "SYNC COVERS", NULL, NULL, SA_NOTICE, 0, 0);
    snprintf(v, sizeof v, "%s/covers", library_native_data_dir());
    srow_add("", "COVERS FOLDER", v, NULL, SA_NOTICE, 0, 0);
    settings_cover_scan();
    if (!settingsCoverN)
      srow_add("COVERS", "NO PNG FILES IN THE COVERS FOLDER", NULL, NULL, SA_NOTICE, 0, 0);
    for (int i = 0; i < settingsCoverN && i < 20; i++)
      srow_add("COVERS", settingsCoverName[i], "SET COVER", NULL, SA_COVER, i, 1);
  } else if (screen == SS_SCREENSCRAPER) {
    srow_add("", "ACCOUNT", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("", "DOWNLOAD VIDEOS", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("", "SYNC MEDIA", NULL, NULL, SA_NOTICE, 0, 0);
    srow_add("", "SIGN IN", NULL, NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_HIDDEN) {
    int n = library_native_hidden_count();
    if (!n)
      srow_add("", "NONE", NULL, "No hidden games", SA_NOTICE, 0, 0);
    for (int i = 0; i < n && i < 40; i++) {
      char name[96];
      library_native_hidden_name(i, name, sizeof name);
      srow_add("HIDDEN", name, "SHOW", NULL, SA_UNHIDE, i, 1);
    }
    srow_add("", "SHOW ALL", NULL, NULL, SA_HIDDEN_ALL, 0, n > 0);
  } else if (screen == SS_ACHIEVEMENTS) {
    srow_add("", "SIGNED IN AS", "OFF", NULL, SA_NOTICE, 0, 0);
    srow_add("", "SIGN IN", NULL, NULL, SA_NOTICE, 0, 0);
    srow_add("NOTIFICATIONS", "ACHIEVEMENT POPUPS", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("NOTIFICATIONS", "PROGRESS POPUPS", "ON", NULL, SA_NOTICE, 0, 1);
    srow_add("", "HARDCORE", "OFF", NULL, SA_NOTICE, 0, 1);
  } else if (screen == SS_CHEATS) {
    if (!pd_cheats_gba()) {
      srow_add("", "CHEATS", "START A GBA GAME", "This game has no cheat engine", SA_NOTICE, 0, 0);
    } else {
      srow_add("", "CHEATS", pd_cheats_master() ? "ON" : "OFF", "The master switch over every code", SA_CHEAT_MASTER, 0, 1);
      for (int i = 0; i < pd_cheats_builtin_count(); i++)
        if (pd_cheats_builtin_available(i))
          srow_add("BUILT-IN", pd_cheats_builtin_name(i), pd_cheats_builtin_on(i) ? "ON" : "OFF",
                   pd_cheats_builtin_note(i), SA_CHEAT_BUILTIN, i, 1);
      for (int i = 0; i < pd_cheats_count() && settingsRowN < 150; i++)
        srow_add("CODES", pd_cheats_name(i), pd_cheats_enabled(i) ? "ON" : "OFF", pd_cheats_code(i),
                 SA_CHEAT_CUSTOM, i, 1);
      if (!pd_cheats_count())
        srow_add("CODES", "NO CODES YET", NULL, NULL, SA_NOTICE, 0, 0);
      srow_add("", "ADD CODE", NULL, "GameShark, Action Replay or CodeBreaker", SA_OPEN, SS_CHEAT_ADD, 1);
    }
  } else if (screen == SS_CHEAT_ADD) {
    const struct library_native_game *g = library_native_at(sel);
    static const char *const types[4] = {"AUTO", "GAMESHARK", "ACTION REPLAY", "CODEBREAKER"};
    srow_add("", "GAME", g ? g->title : "NONE", NULL, SA_NOTICE, 0, 0);
    srow_add("", "TYPE", types[cheatType < 0 || cheatType > 3 ? 0 : cheatType], NULL, SA_CHEAT_TYPE, 0, 1);
    srow_add("", "CODE", cheatCode[0] ? "SET" : "TYPE", "82025838 FFFF or a multi-line code", SA_CHEAT_CODE, 0, 1);
    srow_add("", "NAME", cheatName[0] ? cheatName : "OPTIONAL", NULL, SA_CHEAT_NAME, 0, 1);
    srow_add("", "ADD CODE", NULL, NULL, SA_CHEAT_COMMIT, 0, 1);
    srow_add("", "CANCEL", NULL, NULL, SA_OPEN, SS_CHEATS, 1);
  } else if (screen == SS_LICENSES) {
    srow_add("", "POKEDAISY", "GPL-3.0", NULL, SA_NOTICE, 0, 0);
    srow_add("", "mGBA", "MPL-2.0", NULL, SA_NOTICE, 0, 0);
    srow_add("", "SDL2 / SDL2_ttf", "Zlib", NULL, SA_NOTICE, 0, 0);
    srow_add("", "libnx", "ISC", NULL, SA_NOTICE, 0, 0);
    srow_add("", "zlib / puff", "Zlib", NULL, SA_NOTICE, 0, 0);
    srow_add("", "Pixel Operator / PixelSmall", "CC0", NULL, SA_NOTICE, 0, 0);
    srow_add("", "Atkinson Hyperlegible", "OFL-1.1", NULL, SA_NOTICE, 0, 0);
    srow_add("", "Full texts", "romfs:/FONT-LICENSES.txt", NULL, SA_NOTICE, 0, 0);
  } else if (screen == SS_HELP) {
    srow_add("", "OPEN THE MANUAL", "DOCSREADER", NULL, SA_HELP, 0, 1);
  } else if (screen == SS_COOP_PAIR || screen == SS_COOP_JOIN) {
    srow_add("", "PAIR CODE", "NONE", NULL, SA_NOTICE, 0, 0);
    srow_add("", "CREATE INVITE", NULL, NULL, SA_NOTICE, 0, 0);
    srow_add("", "JOIN WITH CODE", NULL, NULL, SA_OPEN, SS_COOP_JOIN, 1);
    srow_add("", "CANCEL", NULL, NULL, SA_OPEN, SS_HOME, 1);
  } else if (screen == SS_COOP_PARTNERS) {
    srow_add("", "NONE", NULL, "No partners paired", SA_NOTICE, 0, 0);
    srow_add("", "PAIR", NULL, NULL, SA_OPEN, SS_COOP_PAIR, 1);
  } else if (screen == SS_COOP_RELAY) {
    srow_add("", "RELAY", "DEFAULT", NULL, SA_NOTICE, 0, 1);
    srow_add("", "RELAY ONLY", "OFF", NULL, SA_NOTICE, 0, 1);
    srow_add("", "URL", "pokedaisy.com", NULL, SA_NOTICE, 0, 0);
  }
}

static int settings_row_h_for(int idx) {
  int h = main_px + 10 * u;
  if (settingsDescriptions && settingsRows[idx].sub[0])
    h += small_px + 2 * u;
  return h;
}
static int settings_group_h(void) { return main_px + 8 * u; }
static int settings_row_y_of(int wanted) {
  int y = 0;
  const char *last = "";
  for (int i = 0; i < settingsRowN; i++) {
    if (strcmp(last, settingsRows[i].group)) {
      if (settingsRows[i].group[0])
        y += settings_group_h();
      last = settingsRows[i].group;
    }
    if (i == wanted)
      return y;
    y += settings_row_h_for(i);
  }
  return y;
}
static int settings_list_total_height(void) {
  int y = 0;
  const char *last = "";
  for (int i = 0; i < settingsRowN; i++) {
    if (strcmp(last, settingsRows[i].group)) {
      if (settingsRows[i].group[0])
        y += settings_group_h();
      last = settingsRows[i].group;
    }
    y += settings_row_h_for(i);
  }
  return y;
}
static bool settings_visible(int idx) {
  if (settingsGroup && settings_group_id(settingsRows[idx].group) != settingsGroup)
    return false;
  if (!settingsQuery[0])
    return true;
  char hay[320], q[64];
  snprintf(hay, sizeof hay, "%s %s %s", settingsRows[idx].label, settingsRows[idx].value, settingsRows[idx].sub);
  snprintf(q, sizeof q, "%s", settingsQuery);
  for (char *p = q; *p; p++) *p = (char)tolower((unsigned char)*p);
  for (char *p = hay; *p; p++) *p = (char)tolower((unsigned char)*p);
  char *save = NULL;
  for (char *w = strtok_r(q, " ", &save); w; w = strtok_r(NULL, " ", &save))
    if (!strstr(hay, w))
      return false;
  return true;
}

static void settings_search_keyboard(void) {
#ifdef __SWITCH__
  char q[64];
  SwkbdConfig kbd;
  if (R_SUCCEEDED(swkbdCreate(&kbd, 0))) {
    swkbdConfigMakePresetDefault(&kbd);
    swkbdConfigSetType(&kbd, SwkbdType_Normal);
    swkbdConfigSetGuideText(&kbd, "SEARCH SETTINGS");
    swkbdConfigSetInitialText(&kbd, settingsQuery);
    swkbdConfigSetStringLenMax(&kbd, sizeof q - 1);
    if (R_SUCCEEDED(swkbdShow(&kbd, q, sizeof q))) {
      snprintf(settingsQuery, sizeof settingsQuery, "%s", q);
      settingsSel = 0;
      settingsScroll = 0;
    }
    swkbdClose(&kbd);
  }
#endif
}

static void settings_activate(int idx) {
  if (idx < 0 || idx >= settingsRowN)
    return;
  struct settings_row *r = &settingsRows[idx];
  if (!r->enabled) {
    sayf("%s is not available on Switch yet", r->label);
    return;
  }
  switch (r->action) {
  case SA_OPEN:
    settings_enter(r->target);
    break;
  case SA_HELP:
    settingsOpen = false;
    helpOpen = true;
    helpReturnSettings = true;
    docPage = -1;
    docSel = 2;
    docHistN = 0;
    docScroll = docBodyScroll = 0;
    doc_lines_free();
    break;
  case SA_DARK:
    library_native_toggle_dark();
    break;
  case SA_THEME:
    library_native_theme_step(1);
    break;
  case SA_ASPECT:
    library_native_aspect_step(1);
    break;
  case SA_DESC:
    settingsDescriptions = !settingsDescriptions;
    break;
  case SA_TABS:
    settingsTabs = !settingsTabs;
    break;
  case SA_HIDDEN_ALL:
    library_native_show_hidden();
    say("Hidden games are back");
    break;
  case SA_RESTORE:
    if (library_native_restore_backup(sel, r->target))
      say("Save restored");
    else
      say("Backup not restored");
    break;
  case SA_UNHIDE:
    if (library_native_unhide(r->target))
      say("Game is back in the library");
    break;
  case SA_COVER:
    if (r->target >= 0 && r->target < settingsCoverN && library_native_set_cover(sel, settingsCoverPath[r->target]))
      say("Cover set");
    else
      say("That image can't be a cover");
    break;
  case SA_FONT:
    ui_kit_set_font_mode(!ui_kit_font_mode());
    say(ui_kit_font_mode() ? "FONT: PIXEL OPERATOR" : "FONT: PIXEL SMALL");
    break;
  case SA_CHEAT_MASTER:
    pd_cheats_set_master(NULL, !pd_cheats_master());
    say(pd_cheats_master() ? "Cheats on" : "Cheats off");
    break;
  case SA_CHEAT_BUILTIN:
    if (pd_cheats_builtin_toggle(NULL, r->target))
      say(pd_cheats_builtin_on(r->target) ? "Cheat on" : "Cheat off");
    break;
  case SA_CHEAT_CUSTOM:
    if (pd_cheats_toggle(NULL, r->target))
      say("Cheat toggled");
    break;
  case SA_CHEAT_TYPE:
    cheatType = (cheatType + 1) % 4;
    break;
  case SA_CHEAT_CODE: {
    char got[PD_CHEAT_CODE];
    if (cheat_prompt_text("CHEAT CODE", cheatCode, got, sizeof got))
      snprintf(cheatCode, sizeof cheatCode, "%s", got);
    break;
  }
  case SA_CHEAT_NAME: {
    char got[PD_CHEAT_NAME];
    if (cheat_prompt_text("CHEAT NAME", cheatName, got, sizeof got))
      snprintf(cheatName, sizeof cheatName, "%s", got);
    break;
  }
  case SA_CHEAT_COMMIT:
    if (pd_cheats_add(NULL, cheatName, cheatCode, cheatType)) {
      cheatCode[0] = cheatName[0] = 0;
      settings_enter(SS_CHEATS);
    } else
      say(pd_cheats_message());
    break;
  default:
    sayf("%s is not connected on Switch yet", r->label);
    break;
  }
  dirty = true;
}

static void draw_settings_screens(struct pd_canvas *c) {
  const Look *p = look();
  settings_build();
  if (settingsSel >= settingsRowN || !settings_visible(settingsSel)) {
    settingsSel = 0;
    while (settingsSel < settingsRowN && !settings_visible(settingsSel))
      settingsSel++;
    if (settingsSel >= settingsRowN)
      settingsSel = 0;
  }
  draw_page_title(c, settings_screen_title(settingsScreen));
  int top = page_y;
  hitSettingsSearch[2] = 0;
  if (settingsScreen == SS_HOME) {
    int sh = main_px + 8 * u;
    layered_box(c, content_x, top, content_w, sh, 3 * u, p->title_layers, p->title_widths, 2, p->title_fill);
    icon_path(c, ICON_SEARCH, content_x + 10 * u + main_px / 2, top + sh / 2, main_px, p->muted);
    gba_text_w(c, content_x + 10 * u + main_px + 4 * u, top + (sh - main_px) / 2,
               settingsQuery[0] ? settingsQuery : "SEARCH SETTINGS (e.g. KEY BINDINGS)", main_px, main_sh,
               settingsQuery[0] ? p->label : p->muted, settingsQuery[0] ? p->label_shadow : p->muted_shadow, 0,
               content_w - 24 * u - main_px);
    if (settingsQuery[0])
      gba_text_w(c, content_x + content_w - 10 * u, top + (sh - main_px) / 2, "CLEAR", small_px, small_sh, p->value,
                 p->value_shadow, 2, 16 * u);
    hitSettingsSearch[0] = content_x;
    hitSettingsSearch[1] = top;
    hitSettingsSearch[2] = content_w;
    hitSettingsSearch[3] = sh;
    top += sh + 4 * u;
    if (settingsTabs && !settingsQuery[0]) {
      int tw = 0;
      for (int i = 0; i < 9; i++)
        tw += ui_kit_text_width(SET_GROUP_TABS[i], 1, small_px) + 8 * u + 3 * u;
      int bw = maxi(40 * u, tw / 9);
      for (int i = 0; i < 9 && i < 9; i++) {
        int x = content_x + i * (bw + 3 * u);
        bool on = settingsGroup == i;
        pixel_round_fill(c, x, top, bw, small_px + 6 * u, 2 * u, on ? p->row_selected : p->title_fill, 255);
        if (on)
          focus_ring(c, x, top, bw, small_px + 6 * u, 2 * u);
        gba_text_w(c, x + bw / 2, top + 3 * u, SET_GROUP_TABS[i], small_px, small_sh,
                   on ? p->value : p->label, on ? p->value_shadow : p->label_shadow, 1, bw - 4 * u);
        hitGroupTab[i][0] = x;
        hitGroupTab[i][1] = top;
        hitGroupTab[i][2] = bw;
        hitGroupTab[i][3] = small_px + 6 * u;
      }
      top += small_px + 6 * u + 4 * u;
    }
  }
  int footer_h = settingsScreen == SS_HOME ? small_px * 2 + 10 * u : 0;
  int list_bottom = page_y + page_h - footer_h;
  int list_h = list_bottom - top;
  if (list_h < main_px)
    list_h = main_px;
  option_list_window(c, content_x, top, content_w, list_h, p->list_fill);
  int row_x = content_x + 8 * u, row_w = content_w - 16 * u;
  int back_h = 0;
  if (settingsScreen != SS_HOME) {
    back_h = small_px + 8 * u;
    pixel_round_fill(c, row_x, top + 4 * u, row_w, back_h - 2 * u, 2 * u, p->row_selected, 255);
    gba_text(c, row_x + 6 * u, top + 4 * u + (back_h - 2 * u - small_px) / 2, "B  BACK", small_px, small_sh, p->label,
             p->label_shadow);
    hitSettingBack[0] = row_x;
    hitSettingBack[1] = top + 4 * u;
    hitSettingBack[2] = row_w;
    hitSettingBack[3] = back_h - 2 * u;
  } else
    memset(hitSettingBack, 0, sizeof hitSettingBack);
  int content_top = top + back_h + (back_h ? 4 * u : 6 * u);
  int content_h = list_h - back_h - (back_h ? 8 * u : 12 * u);
  int total = settings_list_total_height();
  int maxScroll = maxi(0, total - content_h);
  if (settingsScroll < 0) settingsScroll = 0;
  if (settingsScroll > maxScroll) settingsScroll = maxScroll;
  // keep the selected row in view
  int sy = settings_row_y_of(settingsSel);
  if (sy < settingsScroll) settingsScroll = sy;
  if (sy + settings_row_h_for(settingsSel) > settingsScroll + content_h)
    settingsScroll = sy + settings_row_h_for(settingsSel) - content_h;
  if (settingsScroll < 0) settingsScroll = 0;
  if (settingsScroll > maxScroll) settingsScroll = maxScroll;
  pd_clip(c, row_x, content_top, row_w, content_h);
  int y = content_top - settingsScroll;
  const char *last = "";
  hitSettingN = 0;
  for (int i = 0; i < settingsRowN; i++) {
    if (!settings_visible(i))
      continue;
    if (strcmp(last, settingsRows[i].group)) {
      if (settingsRows[i].group[0]) {
        gba_text(c, row_x + 4 * u, y + 2 * u, settingsRows[i].group, main_px, main_sh, p->value, p->value_shadow);
        y += settings_group_h();
      }
      last = settingsRows[i].group;
    }
    int rh = settings_row_h_for(i);
    bool lit = i == settingsSel;
    if (lit)
      pixel_round_fill(c, row_x + 2 * u, y, row_w - 4 * u, rh - 2 * u, 2 * u, p->row_selected, 255);
    gba_text_w(c, row_x + 8 * u, y + 4 * u, settingsRows[i].label, main_px, main_sh,
               settingsRows[i].enabled ? p->label : p->muted,
               settingsRows[i].enabled ? p->label_shadow : p->muted_shadow, 0, row_w * 58 / 100 - 8 * u);
    if (settingsRows[i].value[0])
      gba_text_w(c, row_x + row_w * 60 / 100, y + 4 * u, settingsRows[i].value, small_px, small_sh,
                 settingsRows[i].enabled ? p->value : p->muted,
                 settingsRows[i].enabled ? p->value_shadow : p->muted_shadow, 0, row_w * 38 / 100 - 8 * u);
    if (settingsDescriptions && settingsRows[i].sub[0])
      gba_text_w(c, row_x + 8 * u, y + 4 * u + main_px + 2 * u, settingsRows[i].sub, small_px, small_sh, p->muted,
                 p->muted_shadow, 0, row_w - 24 * u);
    if (settingsRows[i].action == SA_OPEN || settingsRows[i].action == SA_HELP) {
      int cx = row_x + row_w - 8 * u, cy = y + rh / 2;
      ui_kit_fill_tri(c, cx, cy - 3 * u, cx, cy + 3 * u, cx + 4 * u, cy, p->value, 255);
    }
    if (y + rh >= content_top && y < content_top + content_h && hitSettingN < 64) {
      hitSetting[hitSettingN][0] = i;
      hitSetting[hitSettingN][1] = y;
      hitSettingN++;
    }
    y += rh;
  }
  pd_unclip(c);
  if (settingsScreen == SS_HOME && footer_h) {
    int fy = page_y + page_h - footer_h + 2 * u;
    option_list_window(c, content_x, fy, content_w, footer_h - 2 * u, p->list_fill);
    char ver[96];
    snprintf(ver, sizeof ver, "POKEDAISY %s  -  by Lidor Itzhari (@lidor30)", "1.6.2.2");
    gba_text_w(c, content_x + 8 * u, fy + 3 * u, ver, small_px, small_sh, p->label, p->label_shadow, 0,
               content_w - 16 * u);
    gba_text_w(c, content_x + 8 * u, fy + 3 * u + small_px + 2 * u, "Buy me a coffee   Discord   pokedaisy.com",
               small_px, small_sh, p->value, p->value_shadow, 0, content_w - 16 * u);
    hitFooter[0] = content_x;
    hitFooter[1] = fy;
    hitFooter[2] = content_w;
    hitFooter[3] = footer_h;
  } else
    memset(hitFooter, 0, sizeof hitFooter);
}


static int tools_cols(void) {
  int gap = 8 * u;
  int cols = (content_w + gap) / (dpix(300) + gap);
  if (cols < 1)
    cols = 1;
  if (cols > TOOL_DEF_COUNT)
    cols = TOOL_DEF_COUNT;
  return cols;
}
static int tools_card_h(void) {
  int pad = 6 * u, icon = 36 * u;
  int text_h = main_px + 2 * u + small_px * 2;
  return pad * 2 + maxi(icon, text_h);
}
static void tools_card_rect(int i, int cols, int *x, int *y, int *w, int *h) {
  int gap = 8 * u;
  int cw = (content_w - (cols - 1) * gap) / cols;
  int ch = tools_card_h();
  int first = toolsScroll;
  *x = content_x + (i % cols) * (cw + gap);
  *y = page_y + (i / cols) * (ch + gap) - first;
  *w = cw;
  *h = ch;
}
static void draw_tool_card_at(struct pd_canvas *c, const struct pd_tool_def *t, int x, int y, int w, int h, bool lit) {
  const Look *p = look();
  int pad = 6 * u, icon = 36 * u;
  layered_box(c, x, y, w, h, 3 * u, p->title_layers, p->title_widths, 2, lit ? p->row_selected : p->title_fill);
  if (lit)
    focus_ring(c, x, y, w, h, 3 * u);
  draw_tool_rgba(c, t->rgba, x + pad + icon / 2, y + pad + icon / 2, icon);
  int tx = x + pad + icon + 6 * u;
  int tw = w - pad * 2 - icon - 6 * u;
  gba_text_w(c, tx, y + pad, t->label, main_px, main_sh, p->label, p->label_shadow, 0, tw);
  gba_text_wrap(c, tx, y + pad + main_px + 2 * u, tw, small_px + 2 * u, small_px, small_sh, t->blurb, p->muted,
                p->muted_shadow, 2);
}
static void tool_cache_free(void) {
  for (int i = 0; i < TOOL_DEF_COUNT; i++)
    for (int v = 0; v < 2; v++) {
      free(toolCache[i].px[v]);
      toolCache[i].px[v] = NULL;
    }
  toolCacheW = toolCacheH = 0;
}
static bool tool_cache_build(int w, int h) {
  int lookId = library_native_look_serial();
  if (toolCacheW == w && toolCacheH == h && toolCacheLook == lookId)
    return true;
  tool_cache_free();
  for (int i = 0; i < TOOL_DEF_COUNT; i++)
    for (int v = 0; v < 2; v++) {
      uint32_t *px = malloc((size_t)w * h * 4);
      if (!px) {
        tool_cache_free();
        return false;
      }
      memset(px, 0, (size_t)w * h * 4);
      struct pd_canvas off;
      pd_canvas_init(&off, w, h, px);
      draw_tool_card_at(&off, &TOOL_DEFS[i], 0, 0, w, h, v != 0);
      toolCache[i].px[v] = px;
    }
  toolCacheW = w;
  toolCacheH = h;
  toolCacheLook = lookId;
  return true;
}
static void draw_tools(struct pd_canvas *c) {
  int cols = tools_cols(), gap = 8 * u, cards = TOOL_DEF_COUNT;
  int rows = (cards + cols - 1) / cols;
  int total = rows * (tools_card_h() + gap) - gap + 8 * u;
  int maxScroll = maxi(0, total - page_h + 8 * u);
  if (toolSel < 0 || toolSel >= cards)
    toolSel = 0;
  if (toolsScroll < 0)
    toolsScroll = 0;
  if (toolsScroll > maxScroll)
    toolsScroll = maxScroll;
  int ch = tools_card_h();
  int cy = (toolSel / cols) * (ch + gap) + 8 * u;
  if (cy < toolsScroll)
    toolsScroll = cy;
  if (cy + ch + 8 * u > toolsScroll + page_h)
    toolsScroll = cy + ch + 8 * u - page_h;
  if (toolsScroll < 0)
    toolsScroll = 0;

  int gap2 = 8 * u;
  int cw = (content_w - (cols - 1) * gap2) / cols;
  bool cached = tool_cache_build(cw, ch);
  pd_clip(c, content_x, page_y, content_w, page_h);
  for (int i = 0; i < cards; i++) {
    int x, y, w, h;
    tools_card_rect(i, cols, &x, &y, &w, &h);
    if (y + h < page_y || y > page_y + page_h)
      continue;
    bool lit = focus == 5 && i == toolSel;
    if (cached)
      surface_blit(c, toolCache[i].px[lit ? 1 : 0], cw, ch, x, y, 3 * u);
    else
      draw_tool_card_at(c, &TOOL_DEFS[i], x, y, w, h, lit);
    hitTool[i][0] = x;
    hitTool[i][1] = y;
    hitTool[i][2] = w;
    hitTool[i][3] = h;
  }
  pd_unclip(c);
}

/* SETTINGS' rows: the app's plus the host's (library_native_setting_*), in the
 * app's grouped list: group titles, one white cursor row, values at the right. */
static bool setting_focusable(int row) {
  int count = library_native_setting_count();
  if (row < 0 || row >= count)
    return false;
  if (row == count - 1) // VERSION: shown in the footer, nothing to change
    return false;
  if (row == count - 2) // HIDDEN GAMES: only when there is something to restore
    return library_native_hidden_count() > 0;
  return library_native_setting_steppable(row);
}
static int settings_first(void) {
  int count = library_native_setting_count();
  for (int i = 0; i < count; i++)
    if (setting_focusable(i))
      return i;
  return 0;
}
static int settings_move(int from, int dir) {
  int count = library_native_setting_count();
  for (int i = from + dir; i >= 0 && i < count; i += dir)
    if (setting_focusable(i))
      return i;
  return from;
}
static bool setting_opens_page(int row) {
  char label[64], value[64];
  library_native_setting_row(row, label, sizeof label, value, sizeof value);
  return !strcmp(label, "SAVES FOLDER") || !strcmp(label, "KEYBOARD") || !strcmp(label, "HOTKEYS");
}
static int settings_total_height(void) {
  int count = library_native_setting_count(), total = 8 * u;
  const char *last = "";
  for (int i = 0; i < count; i++) {
    if (i == count - 2 && !library_native_hidden_count())
      continue;
    const char *g = library_native_setting_group(i);
    if (strcmp(last, g)) {
      total += group_h;
      last = g;
    }
    total += setting_row_h;
  }
  return total;
}

static void draw_sort(struct pd_canvas *c) {
  static const char *const labels[4] = {"NAME", "LAST PLAYED", "DATE ADDED", "CANCEL"};
  const Look *p = look();
  int w = mini(dpix(480), W - 32 * u);
  int rh = main_px + 12 * u;
  int h = main_px + 12 * u + 4 * rh + 12 * u;
  overlay_window(c, w, h, "SORT BY");
  int x = (W - w) / 2, y = (H - h) / 2 + main_px + 12 * u;
  int current = library_native_sort();
  for (int i = 0; i < 4; i++) {
    int ry = y + i * rh;
    bool on = i < 3 && i == current;
    if (i == sortSel)
      pixel_round_fill(c, x + 2 * u, ry, w - 4 * u, rh - 2 * u, 2 * u, p->row_selected, 255);
    gba_text(c, x + 8 * u, ry + (rh - main_px) / 2, labels[i], main_px, main_sh, i == 3 ? p->muted : p->label,
             i == 3 ? p->muted_shadow : p->label_shadow);
    if (on) {
      int tx = x + w * 58 / 100, ty = ry + rh / 2;
      ui_kit_fill_tri(c, tx, ty - 3 * u, tx, ty + 3 * u, tx + 4 * u, ty, p->value, 255);
    }
    if (i < 3)
      pd_fill(c, x + 6 * u, ry + rh - u, w - 12 * u, u, p->muted_shadow);
    hitSort[i][0] = x + 2 * u;
    hitSort[i][1] = ry;
    hitSort[i][2] = w - 4 * u;
    hitSort[i][3] = rh - 2 * u;
  }
}
static void say(const char *s);
static void draw_add(struct pd_canvas *c) {
  static const char *const labels[5] = {"ADD A ROM FILE", "ADD A ROMS FOLDER", "MANAGE ROMS FOLDERS", "PATCH A ROM",
                                        "CANCEL"};
  int w = 360 * u, h = main_px + 12 * u + 5 * (small_px + 8 * u) + 12 * u;
  overlay_window(c, w, h, "ADD GAMES");
  int x = (W - w) / 2, y = (H - h) / 2 + main_px + 12 * u;
  for (int i = 0; i < 5; i++) {
    int ry = y + i * (small_px + 8 * u);
    if (i == addSel)
      pixel_round_fill(c, x + 2 * u, ry, w - 4 * u, small_px + 6 * u, 2 * u, look()->row_selected, 255);
    gba_text(c, x + 8 * u, ry + 3 * u, labels[i], small_px, small_sh,
             i == addSel ? look()->value : look()->label, i == addSel ? look()->value_shadow : look()->label_shadow);
    if (i == 0) {
      int tx = x + w * 58 / 100, ty = ry + (small_px + 6 * u) / 2;
      ui_kit_fill_tri(c, tx, ty - 3 * u, tx, ty + 3 * u, tx + 4 * u, ty, look()->value, 255);
    }
    hitAdd[i][0] = x + 2 * u;
    hitAdd[i][1] = ry;
    hitAdd[i][2] = w - 4 * u;
    hitAdd[i][3] = small_px + 6 * u;
  }
}
static void add_action(int i) {
  addOpen = false;
  if (i == 0)
    say("ADD A ROM FILE needs Android's picker; put games in sdmc:/switch/pokedaisy/roms");
  else if (i == 1)
    say("ADD A ROMS FOLDER needs Android's folder picker");
  else if (i == 2)
    say("MANAGE ROMS FOLDERS is Android-only; copy games into sdmc:/switch/pokedaisy/roms");
  else if (i == 3)
    say("PATCH A ROM needs its native engine");
  dirty = true;
}
static void draw_restore(struct pd_canvas *c) {
  int count = library_native_backup_count(sel);
  int rows = count ? mini(count, 8) : 1;
  int w = 460 * u, h = main_px + 12 * u + rows * (small_px + 8 * u) + 12 * u;
  overlay_window(c, w, h, "RESTORE BACKUP");
  int x = (W - w) / 2, y = (H - h) / 2 + main_px + 12 * u;
  int first = restoreSel >= rows ? restoreSel - rows + 1 : 0;
  restoreFirst = first;
  hitRestoreN = 0;
  if (!count) {
    gba_text(c, x + 8 * u, y + 3 * u, "NO BACKUPS YET", small_px, small_sh, look()->muted, look()->muted_shadow);
    return;
  }
  for (int k = 0; k < rows; k++) {
    int i = first + k, ry = y + k * (small_px + 8 * u);
    if (i >= count)
      break;
    if (i == restoreSel)
      pixel_round_fill(c, x + 2 * u, ry, w - 4 * u, small_px + 6 * u, 2 * u, look()->row_selected, 255);
    gba_text_w(c, x + 8 * u, ry + 3 * u, library_native_backup_name(sel, i), small_px, small_sh,
               i == restoreSel ? look()->value : look()->label, i == restoreSel ? look()->value_shadow : look()->label_shadow,
               0, w - 16 * u);
    hitRestore[k][0] = x + 2 * u;
    hitRestore[k][1] = ry;
    hitRestore[k][2] = w - 4 * u;
    hitRestore[k][3] = small_px + 6 * u;
    hitRestoreN++;
  }
}
static void draw_delete(struct pd_canvas *c) {
  int w = 280 * u, h = main_px + 12 * u + 2 * (small_px + 8 * u) + 12 * u;
  overlay_window(c, w, h, "DELETE GAME?");
  int x = (W - w) / 2, y = (H - h) / 2 + main_px + 12 * u;
  const char *rows[2] = {"DELETE", "CANCEL"};
  for (int i = 0; i < 2; i++) {
    int ry = y + i * (small_px + 8 * u);
    if (i == deleteSel)
      pixel_round_fill(c, x + 2 * u, ry, w - 4 * u, small_px + 6 * u, 2 * u, look()->row_selected, 255);
    gba_text(c, x + 8 * u, ry + 3 * u, rows[i], small_px, small_sh, i == 0 ? look()->value : look()->label,
             i == 0 ? look()->value_shadow : look()->label_shadow);
  }
}
/* ---- DocsReader: the Android manual, offline ------------------------------------------------ */
static int doc_read_px(void) { return maxi(12, small_px * 5 / 8); }
static int doc_read_lh(void) { return doc_read_px() * 3 / 2; }

static void doc_lines_free(void) {
  free(docLines);
  docLines = NULL;
  free(docLineStore);
  docLineStore = NULL;
  docLineN = docLineCap = 0;
  docLinePage = -1;
}

static struct doc_line *doc_line_next(void) {
  if (docLineN >= docLineCap) {
    int cap = docLineCap ? docLineCap * 2 : 512;
    struct doc_line *p = realloc(docLines, (size_t)cap * sizeof *p);
    if (!p)
      return NULL;
    docLines = p;
    docLineCap = cap;
  }
  struct doc_line *l = &docLines[docLineN++];
  l->text = NULL;
  l->kind = 2;
  l->pad = 0;
  return l;
}

static void doc_wrap_block(const char *text, int maxw, int kind, int font, int px) {
  while (*text == ' ')
    text++;
  while (*text) {
    if (docStoreNext >= docStoreEnd - 4)
      return;
    struct doc_line *line = doc_line_next();
    if (!line)
      return;
    line->kind = (unsigned char)kind;
    line->text = docStoreNext;
    char *store = docStoreNext;
    int used = 0;
    if (kind == 3) {
      if (docStoreNext + 2 < docStoreEnd) {
        store[used++] = '-';
        store[used++] = ' ';
      }
    }
    while (*text) {
      while (*text == ' ')
        text++;
      if (!*text)
        break;
      const char *word = text;
      while (*text && *text != ' ')
        text++;
      char tmp[512];
      size_t n = (size_t)(text - word);
      if (n >= sizeof tmp)
        n = sizeof tmp - 1;
      memcpy(tmp, word, n);
      tmp[n] = 0;
      char cand[1024];
      size_t cn = (size_t)used < sizeof cand - 2 ? (size_t)used : sizeof cand - 2;
      memcpy(cand, store, cn);
      if (cn) cand[cn++] = ' ';
      snprintf(cand + cn, sizeof cand - cn, "%s", tmp);
      if (cn > 1 && ui_kit_text_width(cand, font, px) > maxw)
        break;
      if (used) store[used++] = ' ';
      size_t wl = strlen(tmp);
      if (docStoreNext + used + (int)wl + 2 >= docStoreEnd)
        wl = 0;
      memcpy(store + used, tmp, wl);
      used += (int)wl;
      store[used] = 0;
    }
    if (!used) {
      docLineN--;
      break;
    }
    store[used] = 0;
    docStoreNext += used + 1;
  }
}

static void doc_lines_build(int page, int maxw) {
  if (docLinePage == page && docLineW == maxw)
    return;
  doc_lines_free();
  docLinePage = page;
  docLineW = maxw;
  if (page < 0 || page >= PD_DOC_PAGE_COUNT)
    return;
  const struct pd_doc_page *p = &PD_DOC_PAGES[page];
  size_t total = 256;
  total += strlen(p->title) + strlen(p->summary) + 64;
  for (int i = 0; i < p->block_count; i++)
    total += (p->blocks[i].text ? strlen(p->blocks[i].text) : 0) * 2 + 32;
  docLineStore = malloc(total);
  if (!docLineStore)
    return;
  docStoreNext = docLineStore;
  docStoreEnd = docLineStore + total;
  int rp = doc_read_px();
  const char *secTitle = "";
  for (int s = 0; s < PD_DOC_SECTION_COUNT; s++)
    if (!strcmp(PD_DOC_SECTIONS[s].id, p->section))
      secTitle = PD_DOC_SECTIONS[s].title;
  struct doc_line *h;
  if ((h = doc_line_next())) { h->kind = 8; h->text = secTitle; }
  if (p->title && p->title[0])
    doc_wrap_block(p->title, maxw, 7, 0, main_px);
  if (p->summary && p->summary[0])
    doc_wrap_block(p->summary, maxw, 9, DOC_FONT, rp);
  if ((h = doc_line_next())) { h->kind = 6; h->text = NULL; h->pad = 4; }
  for (int i = 0; i < p->block_count; i++) {
    const struct pd_doc_block *b = &p->blocks[i];
    if (b->kind == 5) {
      struct doc_line *l = doc_line_next();
      if (l) { l->kind = 5; l->text = NULL; }
      continue;
    }
    if (!b->text || !b->text[0])
      continue;
    struct doc_line *gap = doc_line_next();
    if (gap) {
      gap->kind = 6;
      gap->text = NULL;
      gap->pad = (unsigned char)(b->kind == 0 ? 10 : b->kind == 1 ? 6 : b->kind == 4 ? 4 : 2);
    }
    int font = (b->kind == 0 || b->kind == 1) ? 0 : DOC_FONT;
    int px = b->kind == 0 ? main_px : b->kind == 1 ? small_px : rp;
    doc_wrap_block(b->text, maxw, b->kind, font, px);
  }
}

static int doc_line_h(const struct doc_line *l) {
  switch (l->kind) {
  case 0: return main_px + 6 * u;
  case 1: return small_px + 4 * u;
  case 2: return doc_read_lh();
  case 3: return doc_read_lh();
  case 4: return doc_read_lh();
  case 5: return 10 * u;
  case 7: return main_px + 4 * u;
  case 8: return small_px + 4 * u;
  case 9: return doc_read_lh();
  default: return (l->pad ? l->pad : 2) * u;
  }
}

static int docs_contents_rows(void) {
  int n = 1; // B BACK
  for (int s = 0; s < PD_DOC_SECTION_COUNT; s++) n += 1 + PD_DOC_SECTIONS[s].count;
  return n;
}

/* The contents' rows: 0 is B BACK, a section title is -1, anything else is a page index. */
static int docs_row_page(int row) {
  if (row <= 0)
    return -1;
  int r = 1;
  for (int s = 0; s < PD_DOC_SECTION_COUNT; s++) {
    if (r == row)
      return -1;
    r++;
    if (row < r + PD_DOC_SECTIONS[s].count)
      return PD_DOC_SECTIONS[s].first + (row - r);
    r += PD_DOC_SECTIONS[s].count;
  }
  return -1;
}

static int docs_page_row(int page) {
  int r = 1;
  for (int s = 0; s < PD_DOC_SECTION_COUNT; s++) {
    r++;
    for (int k = 0; k < PD_DOC_SECTIONS[s].count; k++)
      if (PD_DOC_SECTIONS[s].first + k == page)
        return r + k;
    r += PD_DOC_SECTIONS[s].count;
  }
  return 1;
}

static void doc_open(int page) {
  if (page < 0 || page >= PD_DOC_PAGE_COUNT)
    return;
  if (docPage >= 0 && docPage != page && docHistN < (int)(sizeof docHistory / sizeof *docHistory))
    docHistory[docHistN++] = docPage;
  docPage = page;
  docBodyScroll = 0;
  docSel = docs_page_row(page);
  doc_lines_free();
  dirty = true;
}

static void doc_back(void) {
  if (docPage >= 0) {
    int leaving = docPage;
    docPage = docHistN ? docHistory[--docHistN] : -1;
    docBodyScroll = 0;
    docSel = docPage >= 0 ? docs_page_row(docPage) : docs_page_row(leaving);
    doc_lines_free();
    dirty = true;
  } else {
    helpOpen = false;
    if (helpReturnSettings) {
      helpReturnSettings = false;
      settingsOpen = true;
      settings_enter(SS_HOME);
      railSel = 2;
      focus = 4;
    }
    dirty = true;
  }
}

static void draw_docs(struct pd_canvas *c) {
  const Look *p = look();
  const int inner_x = content_x + 8 * u;
  const int inner_y = page_y;
  const int inner_w = content_w - 16 * u;
  const int inner_h = page_h;
  option_list_window(c, content_x, page_y, content_w, page_h, p->list_fill);
  int back_h = small_px + 8 * u;
  pixel_round_fill(c, inner_x, page_y + 4 * u, inner_w, back_h, 2 * u, p->row_selected, 255);
  gba_text(c, inner_x + 6 * u, page_y + 4 * u + (back_h - small_px) / 2, "B  BACK", small_px, small_sh, p->label,
           p->label_shadow);
  hitDocsBack[0] = inner_x;
  hitDocsBack[1] = page_y + 4 * u;
  hitDocsBack[2] = inner_w;
  hitDocsBack[3] = back_h;

  if (docPage < 0) {
    int list_y = inner_y + back_h + 8 * u;
    int list_h = inner_h - back_h - 12 * u;
    int row_h = main_px + 8 * u;
    int total = 0;
    for (int s = 0; s < PD_DOC_SECTION_COUNT; s++)
      total += row_h + 6 * u + PD_DOC_SECTIONS[s].count * row_h;
    int maxScroll = maxi(0, total - list_h);
    if (docScroll < 0) docScroll = 0;
    if (docScroll > maxScroll) docScroll = maxScroll;
    if (docSel > 0) {
      int sy = 0, r = 1;
      for (int s = 0; s < PD_DOC_SECTION_COUNT && !sy; s++) {
        sy += 6 * u;
        if (r == docSel) break;
        sy += row_h;
        r++;
        if (docSel < r + PD_DOC_SECTIONS[s].count) {
          sy += (docSel - r) * row_h;
          break;
        }
        sy += PD_DOC_SECTIONS[s].count * row_h;
        r += PD_DOC_SECTIONS[s].count;
      }
      if (sy < docScroll)
        docScroll = sy;
      if (sy + row_h > docScroll + list_h)
        docScroll = sy + row_h - list_h;
      if (docScroll < 0) docScroll = 0;
      if (docScroll > maxScroll) docScroll = maxScroll;
    }
    hitDocsRowN = 0;
    pd_clip(c, inner_x, list_y, inner_w, list_h);
    int y = list_y - docScroll;
    int row = 1;
    for (int s = 0; s < PD_DOC_SECTION_COUNT; s++) {
      const struct pd_doc_section *sec = &PD_DOC_SECTIONS[s];
      y += 6 * u;
      gba_text(c, inner_x + 6 * u, y, sec->title, main_px, main_sh, p->value, p->value_shadow);
      y += row_h;
      for (int k = 0; k < sec->count; k++) {
        int pi = sec->first + k;
        if (pi < 0 || pi >= PD_DOC_PAGE_COUNT)
          continue;
        bool lit = docSel == row;
        if (lit)
          pixel_round_fill(c, inner_x + 2 * u, y, inner_w - 4 * u, row_h - 2 * u, 2 * u, p->row_selected, 255);
        gba_text_w(c, inner_x + 6 * u, y + (row_h - small_px) / 2, PD_DOC_PAGES[pi].title, small_px, small_sh,
                   lit ? p->label : p->label, lit ? p->label_shadow : p->label_shadow, 0, inner_w - 12 * u);
        if (y + row_h >= list_y && y < list_y + list_h && hitDocsRowN < 96) {
          hitDocsRow[hitDocsRowN][0] = inner_x + 2 * u;
          hitDocsRow[hitDocsRowN][1] = y;
          hitDocsRow[hitDocsRowN][2] = inner_w - 4 * u;
          hitDocsRow[hitDocsRowN][3] = row_h - 2 * u;
          hitDocsRowPage[hitDocsRowN] = pi;
          hitDocsRowN++;
        }
        y += row_h;
        row++;
      }
    }
    pd_unclip(c);
    return;
  }

  const struct pd_doc_page *pg = &PD_DOC_PAGES[docPage];
  int list_y = inner_y + back_h + 6 * u;
  int list_h = inner_h - back_h - 20 * u;
  int text_w = inner_w - 16 * u;
  doc_lines_build(docPage, text_w);
  int total = 0;
  for (int i = 0; i < docLineN; i++)
    total += doc_line_h(&docLines[i]);
  int foot_h = main_px + 10 * u;
  int body_h = list_h - foot_h - 8 * u;
  int maxScroll = maxi(0, total - body_h);
  if (docBodyScroll < 0) docBodyScroll = 0;
  if (docBodyScroll > maxScroll) docBodyScroll = maxScroll;

  pd_clip(c, inner_x, list_y, inner_w, body_h);
  int y = list_y - docBodyScroll;
  int rp = doc_read_px();
  for (int i = 0; i < docLineN; i++) {
    const struct doc_line *l = &docLines[i];
    int h = doc_line_h(l);
    if (y + h >= list_y && y < list_y + body_h) {
      if (l->kind == 5) {
        if (y >= list_y)
          pd_fill(c, inner_x + 8 * u, y + 4 * u, inner_w - 16 * u, u, p->muted_shadow);
      } else if (l->text && l->text[0]) {
        int font = (l->kind == 0 || l->kind == 1 || l->kind == 7 || l->kind == 8) ? 0 : DOC_FONT;
        int px = (l->kind == 0 || l->kind == 7) ? main_px : (l->kind == 1 || l->kind == 8) ? small_px : rp;
        uint32_t col = (l->kind == 1 || l->kind == 8) ? p->value : p->label;
        uint32_t sh = (l->kind == 1 || l->kind == 8) ? p->value_shadow : p->label_shadow;
        if (l->kind == 4 || l->kind == 9)
          col = p->muted, sh = p->muted_shadow;
        ui_kit_text_draw(c, inner_x + 8 * u, y, l->text, font, px, col, sh, 0);
      }
    }
    y += h;
  }
  pd_unclip(c);

  // PREVIOUS / NEXT at the foot, as the Android page's PageFoot.
  int prev = docPage - 1, next = docPage + 1;
  int fy = page_y + page_h - foot_h - 6 * u;
  int fw = (inner_w - 12 * u) / 2;
  if (prev >= 0) {
    layered_box(c, inner_x + 4 * u, fy, fw, foot_h, 3 * u, p->title_layers, p->title_widths, 2, p->title_fill);
    gba_text(c, inner_x + 10 * u, fy + 3 * u, "PREVIOUS", small_px, small_sh, p->value, p->value_shadow);
    gba_text_w(c, inner_x + 10 * u, fy + 3 * u + small_px + u, PD_DOC_PAGES[prev].title, small_px, small_sh, p->label,
               p->label_shadow, 0, fw - 12 * u);
    hitDocsPrev[0] = inner_x + 4 * u;
    hitDocsPrev[1] = fy;
    hitDocsPrev[2] = fw;
    hitDocsPrev[3] = foot_h;
  } else
    memset(hitDocsPrev, 0, sizeof hitDocsPrev);
  if (next < PD_DOC_PAGE_COUNT) {
    int nx = inner_x + 8 * u + fw;
    layered_box(c, nx, fy, fw, foot_h, 3 * u, p->title_layers, p->title_widths, 2, p->title_fill);
    gba_text(c, nx + fw - 10 * u, fy + 3 * u, "NEXT", small_px, small_sh, p->value, p->value_shadow);
    gba_text_w(c, nx + 10 * u, fy + 3 * u + small_px + u, PD_DOC_PAGES[next].title, small_px, small_sh, p->label,
               p->label_shadow, 0, fw - 12 * u);
    hitDocsNext[0] = nx;
    hitDocsNext[1] = fy;
    hitDocsNext[2] = fw;
    hitDocsNext[3] = foot_h;
  } else
    memset(hitDocsNext, 0, sizeof hitDocsNext);
}

static void draw_info_row(struct pd_canvas *c, int x, int y, int w, const char *label, const char *value) {
  const Look *p = look();
  gba_text(c, x + 8 * u, y, label, small_px, small_sh, p->muted, p->muted_shadow);
  gba_text_w(c, x + w * 38 / 100, y, value, small_px, small_sh, p->label, p->label_shadow, 0, w * 58 / 100);
}
static void draw_info(struct pd_canvas *c) {
  const struct library_native_game *g = library_native_at(sel);
  if (!g)
    return;
  media_info_load(g);
  static const char *const fmt[5] = {"GAME BOY", "GAME BOY COLOR", "GAME BOY ADVANCE", "NINTENDO DS", "ROM HACK"};
  char played[32];
  format_played(g->played, played, sizeof played);
  const char *sup = g->support == 3 ? "BLOCKED" : g->support == 2 ? "NOT SUPPORTED" : g->support == 1 ? "PARTIALLY SUPPORTED" : "FULL";
  int w = mini(dpix(620), W - 32 * u);
  int rows = 6 + (mediaReleased[0] ? 1 : 0) + (mediaDeveloper[0] ? 1 : 0) + (mediaPublisher[0] ? 1 : 0) +
             (mediaGenre[0] ? 1 : 0) + (mediaPlayers[0] ? 1 : 0) + (mediaRating[0] ? 1 : 0) + 1;
  int rh = small_px + 6 * u;
  int h = main_px + 12 * u + rows * rh + 14 * u;
  overlay_window(c, w, h, "GAME INFO");
  int x = (W - w) / 2, y = (H - h) / 2 + main_px + 12 * u;
  const Look *p = look();
  gba_text_w(c, x + 8 * u, y, g->title, main_px, main_sh, p->label, p->label_shadow, 0, w - 16 * u);
  y += main_px + 6 * u;
  int n = 0;
  draw_info_row(c, x, y + (n++) * rh, w, "FILE", g->file);
  draw_info_row(c, x, y + (n++) * rh, w, "FORMAT", fmt[g->category >= 0 && g->category < 5 ? g->category : 0]);
  draw_info_row(c, x, y + (n++) * rh, w, "SUPPORT", sup);
  draw_info_row(c, x, y + (n++) * rh, w, "LAST PLAYED", played[0] ? played : "NEVER");
  draw_info_row(c, x, y + (n++) * rh, w, "SAVE", g->hasSave ? "YES" : "NONE");
  draw_info_row(c, x, y + (n++) * rh, w, "FAVORITE", g->favorite ? "YES" : "NO");
  if (mediaReleased[0]) draw_info_row(c, x, y + (n++) * rh, w, "RELEASED", mediaReleased);
  if (mediaDeveloper[0]) draw_info_row(c, x, y + (n++) * rh, w, "DEVELOPER", mediaDeveloper);
  if (mediaPublisher[0]) draw_info_row(c, x, y + (n++) * rh, w, "PUBLISHER", mediaPublisher);
  if (mediaGenre[0]) draw_info_row(c, x, y + (n++) * rh, w, "GENRE", mediaGenre);
  if (mediaPlayers[0]) draw_info_row(c, x, y + (n++) * rh, w, "PLAYERS", mediaPlayers);
  if (mediaRating[0]) draw_info_row(c, x, y + (n++) * rh, w, "RATING", mediaRating);
  draw_info_row(c, x, y + (n++) * rh, w, "PATH", g->path);
  (void)p;
}

/* ---- draw ---- */
static void draw_frame(struct pd_canvas *c) {
  const Look *p = look();
  layout();
  if (!bg || bgLook != library_native_look_serial()) {
    free(bg);
    bg = NULL;
    panel_cache_free();
    tool_cache_free();
    build_background();
    bgLook = library_native_look_serial();
  }
  if (bg)
    memcpy(c->px, bg, (size_t)W * H * 4);
  if (mediaOpen) {
    draw_media(c);
    hitPillN = hitCardN = hitRailN = hitHeaderN = hitSettingN = 0;
    memset(hitSearch, 0, sizeof hitSearch);
    draw_notice(c);
    dirty = false;
    return;
  }
  draw_rail(c);
  if (helpOpen) {
    draw_page_title(c, "HELP");
    draw_docs(c);
    hitPillN = hitCardN = 0;
    memset(hitLegend, 0, sizeof hitLegend);
  } else if (settingsOpen) {
    draw_settings_screens(c);
    hitPillN = hitCardN = 0;
    memset(hitLegend, 0, sizeof hitLegend);
  } else if (toolsOpen) {
    draw_page_title(c, "TOOLS");
    draw_tools(c);
    hitPillN = hitCardN = 0;
    memset(hitLegend, 0, sizeof hitLegend);
  } else {
    draw_header(c);
    draw_search(c);
    draw_pills(c);
    int n = library_native_count();
    sel = library_native_selected();
    if (sel >= n) sel = n ? n - 1 : 0;
    if (sel < 0) sel = 0;
    int item_h = game_item_h();
    if (n && item_h > 0) {
      int row = library_native_grid() ? sel / game_cols() : sel;
      int top = row * item_h;
      int bottom = top + item_h - list_gap;
      if (top < scroll)
        scroll = top;
      if (bottom > scroll + content_h)
        scroll = bottom - content_h;
    }
    game_scroll_clamp(n);
    hitCardN = 0;
    int first = item_h > 0 ? scroll / item_h : 0;
    if (library_native_grid())
      first *= game_cols();
    for (int i = first; i < n; i++) {
      int x, y, w, h;
      card_rect(i, &x, &y, &w, &h);
      if (y >= content_y + content_h)
        break;
      if (library_native_grid())
        draw_grid_card(c, i, x, y, w, h);
      else
        draw_list_card(c, i, x, y, w, h);
      hitCardN++;
    }
    draw_legend(c);
  }
  draw_notice(c);
  if (menuOpen) draw_menu(c);
  if (addOpen) draw_add(c);
  if (sortOpen) draw_sort(c);
  if (searchOpen) draw_search_dialog(c);
  if (restoreOpen) draw_restore(c);
  if (deleteOpen) draw_delete(c);
  if (infoOpen) draw_info(c);
  (void)p;
  dirty = false;
}

/* ---- input ---- */
static void say(const char *s) {
  snprintf(notice, sizeof notice, "%s", s);
  noticeUntil = SDL_GetTicks() + 2500;
}
static void sayf(const char *fmt, const char *arg) {
  snprintf(notice, sizeof notice, fmt, arg);
  noticeUntil = SDL_GetTicks() + 2500;
}
static int visible_at(int idx) {
  int n = 0;
  for (int v = 0; v < 8; v++)
    if (view_shown(v)) {
      if (n == idx) return v;
      n++;
    }
  return -1;
}
static void header_action(int i) {
  if (i == 0) {
    sortOpen = true;
    sortSel = library_native_sort();
  }
  else if (i == 1) {
    searchOpen = true;
    searchSel = 0;
  } else if (i == 2) library_native_toggle_grid();
  else if (i == 3) { addOpen = true; addSel = 0; }
  else if (i == 4) { library_native_refresh(); say("Refreshing library."); }
  else {
    helpOpen = true;
    helpReturnSettings = false;
    docPage = -1;
    docHistN = 0;
    docSel = 2;
    docScroll = 0;
    docBodyScroll = 0;
    doc_lines_free();
  }
  dirty = true;
}
static void menu_action(void) {
  const struct library_native_game *g = library_native_at(sel);
  menu_build();
  if (!g || menuSel < 0 || menuSel >= gmCount || !gmEnabled[menuSel])
    return;
  switch (gmAction[menuSel]) {
  case GM_FAVORITE:
    library_native_toggle_favorite(sel);
    break;
  case GM_INFO:
    infoOpen = true;
    break;
  case GM_REPLACE:
  case GM_SET_COVER:
    menuOpen = false;
    settingsOpen = true;
    toolsOpen = false;
    settings_enter(SS_COVER_ART);
    focus = 4;
    railSel = 2;
    dirty = true;
    return;
  case GM_RESET_COVER:
    say(library_native_reset_cover(sel) ? "Cover reset" : "No cover to reset");
    break;
  case GM_RENAME:
#ifdef __SWITCH__
  {
    char out[128];
    SwkbdConfig kbd;
    if (R_SUCCEEDED(swkbdCreate(&kbd, 0))) {
      swkbdConfigMakePresetDefault(&kbd);
      swkbdConfigSetGuideText(&kbd, "RENAME GAME");
      swkbdConfigSetInitialText(&kbd, g->file);
      swkbdConfigSetStringLenMax(&kbd, sizeof out - 1);
      if (R_SUCCEEDED(swkbdShow(&kbd, out, sizeof out)))
        library_native_rename(sel, out);
      swkbdClose(&kbd);
    }
  }
#endif
  break;
  case GM_RESTORE:
    if (!library_native_backup_count(sel)) {
      say("No backups of this game's save yet");
      menuOpen = false;
      dirty = true;
      return;
    }
    restoreOpen = true;
    restoreSel = 0;
    break;
  case GM_HIDE:
    library_native_hide(sel);
    break;
  case GM_CHEATS:
    menuOpen = false;
    settingsOpen = true;
    toolsOpen = false;
    cheatsOpened = false;
    settings_enter(SS_CHEATS);
    focus = 4;
    railSel = 2;
    dirty = true;
    return;
  case GM_DELETE:
    deleteOpen = true;
    break;
  default:
    return; // the muted rows are not actions on this host
  }
  menuOpen = false;
  dirty = true;
}

void library_android_keys(unsigned down) {
  if (down)
    fprintf(stderr, "[launcher] key=0x%x focus=%d\n", down, focus);
  if (!active || !down)
    return;
  if (mediaOpen) {
    if (down & (LIB_B | LIB_X)) { mediaOpen = false; dirty = true; }
    else if (down & LIB_A) { if (library_native_count()) library_native_play(sel); }
    else if (down & LIB_Y) {
      mediaOpen = false;
      settingsOpen = true;
      toolsOpen = false;
      railSel = 2;
      focus = 4;
      settings_enter(SS_HOME);
      dirty = true;
    } else if (down & (LIB_LEFT | LIB_RIGHT)) {
      int n = library_native_count();
      int next = sel + ((down & LIB_LEFT) ? -1 : 1);
      if (next >= 0 && next < n) {
        library_native_select(next);
        sel = next;
        mediaStoryTouch = false;
        mediaStoryOffset = 0;
        dirty = true;
      }
    }
    return;
  }
  if (searchOpen) {
    if (down & LIB_B) { searchOpen = false; dirty = true; }
    else if (down & LIB_UP) { searchSel = (searchSel + 2) % 3; dirty = true; }
    else if (down & LIB_DOWN) { searchSel = (searchSel + 1) % 3; dirty = true; }
    else if (down & LIB_A) {
      if (searchSel == 0) search_keyboard();
      else if (searchSel == 1) { library_native_set_search(""); scroll = 0; sel = 0; searchSel = 0; }
      else searchOpen = false;
      dirty = true;
    }
    return;
  }
  if (helpOpen) {
    if (down & (LIB_B | LIB_MENU)) {
      doc_back();
    } else if (docPage < 0) {
      if (down & (LIB_UP | LIB_DOWN)) {
        int dir = (down & LIB_UP) ? -1 : 1;
        int rows = docs_contents_rows();
        int row = docSel;
        for (int i = 0; i < rows; i++) {
          row = (row + dir + rows) % rows;
          if (row == 0 || docs_row_page(row) >= 0)
            break;
        }
        docSel = row;
        dirty = true;
      } else if (down & LIB_A) {
        int page = docs_row_page(docSel);
        if (docSel == 0)
          doc_back();
        else if (page >= 0)
          doc_open(page);
      }
    } else {
      if (down & LIB_UP) { docBodyScroll -= main_px + 8 * u; if (docBodyScroll < 0) docBodyScroll = 0; dirty = true; }
      else if (down & LIB_DOWN) { docBodyScroll += main_px + 8 * u; dirty = true; }
      else if (down & LIB_LEFT) { if (docPage > 0) doc_open(docPage - 1); }
      else if (down & LIB_RIGHT) { if (docPage + 1 < PD_DOC_PAGE_COUNT) doc_open(docPage + 1); }
    }
    return;
  }
  if (infoOpen) {
    if (down & (LIB_A | LIB_B)) { infoOpen = false; dirty = true; }
    return;
  }
  if (deleteOpen) {
    if (down & LIB_B) { deleteOpen = false; dirty = true; }
    else if (down & (LIB_UP | LIB_DOWN)) { deleteSel ^= 1; dirty = true; }
    else if (down & LIB_A) {
      bool ok = deleteSel == 0 && library_native_delete(sel);
      deleteOpen = false;
      say(ok ? "Game deleted" : "Delete cancelled");
      dirty = true;
    }
    return;
  }
  if (addOpen) {
    if (down & LIB_B) { addOpen = false; dirty = true; }
    else if (down & LIB_UP) { addSel = (addSel + 4) % 5; dirty = true; }
    else if (down & LIB_DOWN) { addSel = (addSel + 1) % 5; dirty = true; }
    else if (down & LIB_A) add_action(addSel);
    return;
  }
  if (sortOpen) {
    if (down & LIB_B) { sortOpen = false; dirty = true; }
    else if (down & LIB_UP) { sortSel = (sortSel + 3) % 4; dirty = true; }
    else if (down & LIB_DOWN) { sortSel = (sortSel + 1) % 4; dirty = true; }
    else if (down & LIB_A) {
      if (sortSel < 3)
        library_native_set_sort(sortSel);
      sortOpen = false;
      dirty = true;
    }
    return;
  }
  if (toolsOpen) {
    focus = 5;
    int cols = tools_cols();
    if (down & LIB_B) {
      toolsOpen = false;
      railSel = 0;
      focus = 3;
    } else if (down & LIB_LEFT) {
      if (toolSel > 0) toolSel--;
    } else if (down & LIB_RIGHT) {
      if (toolSel + 1 < TOOL_DEF_COUNT) toolSel++;
    } else if (down & LIB_UP) {
      if (toolSel - cols >= 0) toolSel -= cols;
      else { focus = 3; railSel = 1; }
    } else if (down & LIB_DOWN) {
      if (toolSel + cols < TOOL_DEF_COUNT) toolSel += cols;
    } else if (down & LIB_A) {
      library_native_tool_run(toolSel);
    }
    dirty = true;
    return;
  }
  if (settingsOpen) {
    focus = 4;
    settings_build();
    if (settingsSel < 0 || settingsSel >= settingsRowN)
      settingsSel = 0;
    if (down & LIB_B) {
      if (settingsScreen != SS_HOME) {
        settings_enter(SS_HOME);
      } else {
        settingsOpen = false;
        railSel = 0;
        focus = 3;
      }
    } else if (down & (LIB_UP | LIB_DOWN)) {
      int dir = (down & LIB_UP) ? -1 : 1;
      int at = settingsSel;
      for (int i = 0; i < settingsRowN; i++) {
        at += dir;
        if (at < 0) at = settingsRowN - 1;
        if (at >= settingsRowN) at = 0;
        if (settings_visible(at)) {
          settingsSel = at;
          break;
        }
      }
    } else if (down & LIB_LEFT) {
      if (settingsRows[settingsSel].action == SA_ASPECT) library_native_aspect_step(-1);
      else if (settingsRows[settingsSel].action == SA_THEME) library_native_theme_step(-1);
    } else if (down & LIB_RIGHT) {
      if (settingsRows[settingsSel].action == SA_ASPECT) library_native_aspect_step(1);
      else if (settingsRows[settingsSel].action == SA_THEME) library_native_theme_step(1);
    } else if (down & LIB_A) {
      settings_activate(settingsSel);
    }
    dirty = true;
    return;
  }
  if (restoreOpen) {
    int count = library_native_backup_count(sel);
    if (down & LIB_B) { restoreOpen = false; dirty = true; }
    else if (down & LIB_UP) { if (restoreSel > 0) restoreSel--; dirty = true; }
    else if (down & LIB_DOWN) { if (restoreSel + 1 < count) restoreSel++; dirty = true; }
    else if (down & LIB_A) {
      bool ok = count && library_native_restore_backup(sel, restoreSel);
      restoreOpen = false;
      say(ok ? "Save restored" : "Backup not restored");
      dirty = true;
    }
    return;
  }
  if (menuOpen) {
    menu_build();
    if (down & LIB_B) { menuOpen = false; dirty = true; }
    else if (down & LIB_UP) { menuSel = menu_move(menuSel, -1); dirty = true; }
    else if (down & LIB_DOWN) { menuSel = menu_move(menuSel, 1); dirty = true; }
    else if (down & LIB_A) menu_action();
    return;
  }
  if (down & LIB_Y) {
    settingsOpen = true;
    toolsOpen = false;
    railSel = 2;
    focus = 4;
    settings_enter(SS_HOME);
    dirty = true;
    return;
  }
  if (focus == 2) {
    if (down & LIB_LEFT) { if (headerSel) headerSel--; else { focus = 3; railSel = 0; } }
    if (down & LIB_RIGHT && headerSel < 5) headerSel++;
    if (down & LIB_DOWN) focus = 1;
    if (down & LIB_A) header_action(headerSel);
    if (down & LIB_B) focus = 0;
    dirty = true;
    return;
  }
  if (focus == 3) {
    if (down & LIB_UP) { railSel = (railSel + 2) % 3; dirty = true; }
    else if (down & LIB_DOWN) { railSel = (railSel + 1) % 3; dirty = true; }
    else if (down & LIB_RIGHT) { focus = settingsOpen ? 4 : toolsOpen ? 5 : 2; dirty = true; }
    else if (down & LIB_B) { settingsOpen = toolsOpen = false; focus = 0; dirty = true; }
    else if (down & LIB_A) {
      if (railSel == 0) { settingsOpen = false; toolsOpen = false; focus = 0; }
      else if (railSel == 1) {
        toolsOpen = true;
        settingsOpen = false;
        focus = 5;
        toolSel = 0;
        toolsScroll = 0;
      } else {
        settingsOpen = true;
        toolsOpen = false;
        focus = 4;
        settings_enter(SS_HOME);
        settingsScroll = 0;
      }
      dirty = true;
    }
    return;
  }
  if (focus == 1) {
    int v = library_native_view(), at = 0;
    for (int i = 0; i < 8; i++) if (visible_at(i) == v) at = i;
    if (down & LIB_LEFT) { int nv = visible_at((at + 7) % 8); if (nv >= 0) library_native_set_view(nv); }
    else if (down & LIB_RIGHT) { int nv = visible_at((at + 1) % 8); if (nv >= 0) library_native_set_view(nv); }
    else if (down & LIB_UP) focus = 2;
    else if (down & LIB_DOWN || down & LIB_A) focus = 0;
    dirty = true;
    return;
  }
  int n = library_native_count();
  if (down & LIB_X) {
    if (n) {
      sel = library_native_selected();
      mediaOpen = true;
      mediaStoryTouch = false;
      mediaStoryOffset = 0;
      dirty = true;
    } else
      say("No games to show");
    return;
  }
  if (n && down & LIB_B) { menu_build(); menuOpen = true; menuSel = menu_first(); dirty = true; return; }
  if (n && down & LIB_A) { library_native_play(sel); return; }
  int cols = library_native_grid() ? maxi(1, (content_w + list_gap) / (dpix(150) + list_gap)) : 1;
  int next = sel;
  if (down & LIB_LEFT) next = sel - 1;
  else if (down & LIB_RIGHT) next = sel + 1;
  else if (down & LIB_UP) { if (sel / cols == 0) { focus = 1; dirty = true; return; } next = sel - cols; }
  else if (down & LIB_DOWN) next = sel + cols;
  if (next >= 0 && next < n) { library_native_select(next); sel = next; dirty = true; }
}
static int in_rect(int x, int y, const int r[4]) {
  return x >= r[0] && y >= r[1] && x < r[0] + r[2] && y < r[1] + r[3];
}
void library_android_pointer(int x, int y, bool click, int wheel) {
  if (!active)
    return;
  if (wheel) {
    if (mediaOpen) {
      mediaStoryOffset -= wheel * (small_px * 3 / 2 * 3);
      if (mediaStoryOffset < 0) mediaStoryOffset = 0;
      mediaStoryTouch = true;
      dirty = true;
    } else if (helpOpen) {
      if (docPage < 0) {
        docScroll -= wheel * (main_px + 8 * u);
        if (docScroll < 0) docScroll = 0;
      } else {
        docBodyScroll -= wheel * (doc_read_lh() * 3);
        if (docBodyScroll < 0) docBodyScroll = 0;
      }
    } else if (settingsOpen) {
      settingsScroll -= wheel * setting_row_h;
      if (settingsScroll < 0) settingsScroll = 0;
    } else if (toolsOpen) {
      toolsScroll -= wheel * (tools_card_h() + 8 * u);
      if (toolsScroll < 0) toolsScroll = 0;
    } else {
      scroll -= wheel * game_item_h();
      game_scroll_clamp(library_native_count());
    }
    dirty = true;
    return;
  }
  if (!click)
    return;
  if (mediaOpen) {
    for (int i = 0; i < 3; i++)
      if (in_rect(x, y, hitLegend[i])) {
        if (i == 0) { if (library_native_count()) library_native_play(sel); }
        else mediaOpen = false;
        dirty = true;
        return;
      }
    return;
  }
  if (searchOpen) {
    for (int i = 0; i < 3; i++)
      if (in_rect(x, y, hitSearchDialog[i])) {
        searchSel = i;
        if (i == 0) search_keyboard();
        else if (i == 1) { library_native_set_search(""); scroll = 0; sel = 0; searchSel = 0; }
        else searchOpen = false;
        dirty = true;
        return;
      }
    searchOpen = false;
    dirty = true;
    return;
  }
  if (helpOpen) {
    if (in_rect(x, y, hitDocsBack)) { doc_back(); return; }
    if (docPage < 0) {
      for (int i = 0; i < hitDocsRowN; i++)
        if (in_rect(x, y, hitDocsRow[i])) {
          doc_open(hitDocsRowPage[i]);
          return;
        }
    } else {
      if (hitDocsPrev[2] && in_rect(x, y, hitDocsPrev)) { doc_open(docPage - 1); return; }
      if (hitDocsNext[2] && in_rect(x, y, hitDocsNext)) { doc_open(docPage + 1); return; }
    }
    return;
  }
  if (infoOpen) { infoOpen = false; dirty = true; return; }
  if (deleteOpen) {
    int w = 280 * u, h = main_px + 12 * u + 2 * (small_px + 8 * u) + 12 * u;
    int bx = (W - w) / 2, by = (H - h) / 2 + main_px + 12 * u;
    for (int i = 0; i < 2; i++) {
      int ry = by + i * (small_px + 8 * u);
      if (y >= ry && y < ry + small_px + 6 * u) {
        deleteSel = i;
        if (i == 0) {
          bool ok = library_native_delete(sel);
          say(ok ? "Game deleted" : "Delete failed");
        }
        deleteOpen = false;
        dirty = true;
        return;
      }
    }
    deleteOpen = false;
    return;
  }
  if (addOpen) {
    for (int i = 0; i < 5; i++)
      if (in_rect(x, y, hitAdd[i])) {
        addSel = i;
        add_action(i);
        return;
      }
    addOpen = false;
    dirty = true;
    return;
  }
  if (sortOpen) {
    int w = mini(dpix(480), W - 32 * u);
    int rh = main_px + 12 * u;
    int h = main_px + 12 * u + 4 * rh + 12 * u;
    int bx = (W - w) / 2, by = (H - h) / 2 + main_px + 12 * u;
    for (int i = 0; i < 4; i++)
      if (y >= by + i * rh && y < by + (i + 1) * rh) {
        if (i < 3) library_native_set_sort(i);
        sortOpen = false;
        dirty = true;
        return;
      }
    sortOpen = false;
    return;
  }
  // The rail stays live on the TOOLS and SETTINGS pages; a tap outside their content does nothing.
  for (int i = 0; i < hitRailN; i++)
    if (in_rect(x, y, hitRail[i])) {
      railSel = i;
      if (i == 0) {
        settingsOpen = toolsOpen = false;
        focus = 0;
      } else if (i == 1) {
        toolsOpen = true;
        settingsOpen = false;
        focus = 5;
        toolSel = 0;
        toolsScroll = 0;
      } else {
        settingsOpen = true;
        toolsOpen = false;
        focus = 4;
        settings_enter(SS_HOME);
        settingsScroll = 0;
      }
      dirty = true;
      return;
    }
  if (toolsOpen) {
    if (x < content_x || x >= content_x + content_w || y < page_y || y >= page_y + page_h)
      return;
    for (int i = 0; i < TOOL_DEF_COUNT; i++)
      if (in_rect(x, y, hitTool[i])) {
        toolSel = i;
        focus = 5;
        library_native_tool_run(i);
        dirty = true;
        return;
      }
    return;
  }
  if (settingsOpen) {
    settings_build();
    if (settingsScreen == SS_HOME && hitSettingsSearch[2] && in_rect(x, y, hitSettingsSearch)) {
      if (x >= hitSettingsSearch[0] + hitSettingsSearch[2] - 20 * u && settingsQuery[0]) {
        settingsQuery[0] = 0;
        settingsSel = 0;
        settingsScroll = 0;
      } else
        settings_search_keyboard();
      dirty = true;
      return;
    }
    if (settingsScreen == SS_HOME && settingsTabs && !settingsQuery[0]) {
      for (int i = 0; i < 9; i++)
        if (in_rect(x, y, hitGroupTab[i])) {
          settingsGroup = i;
          settingsSel = 0;
          settingsScroll = 0;
          dirty = true;
          return;
        }
    }
    if (hitSettingBack[2] && in_rect(x, y, hitSettingBack)) {
      settings_enter(SS_HOME);
      return;
    }
    for (int k = 0; k < hitSettingN; k++)
      if (y >= hitSetting[k][1] && y < hitSetting[k][1] + settings_row_h_for(hitSetting[k][0])) {
        settingsSel = hitSetting[k][0];
        settings_activate(settingsSel);
        return;
      }
    if (hitFooter[2] && in_rect(x, y, hitFooter))
      say("pokedaisy.com / Discord / Buy me a coffee");
    return;
  }
  if (restoreOpen) {
    for (int k = 0; k < hitRestoreN; k++)
      if (in_rect(x, y, hitRestore[k])) {
        restoreSel = restoreFirst + k;
        bool ok = library_native_restore_backup(sel, restoreSel);
        restoreOpen = false;
        say(ok ? "Save restored" : "Backup not restored");
        dirty = true;
        return;
      }
    restoreOpen = false;
    dirty = true;
    return;
  }
  if (menuOpen) {
    menu_build();
    for (int i = 0; i < gmCount; i++)
      if (in_rect(x, y, hitGameMenu[i])) {
        if (gmEnabled[i]) {
          menuSel = i;
          menu_action();
        } else {
          const struct library_native_game *g = library_native_at(sel);
          sayf("%s is not available on Switch yet", menu_label(gmAction[i], g));
        }
        return;
      }
    menuOpen = false;
    dirty = true;
    return;
  }
  for (int i = 0; i < hitHeaderN; i++)
    if (in_rect(x, y, hitHeader[i])) { focus = 2; headerSel = i; header_action(i); return; }
  if (library_native_search()[0])
    for (int i = 0; i < 2; i++)
      if (in_rect(x, y, hitSearch[i])) {
        focus = 2;
        if (i == 0) {
          searchOpen = true;
          searchSel = 0;
        } else {
          library_native_set_search("");
          scroll = 0;
          dirty = true;
        }
        return;
      }
  for (int n = 0; n < hitPillN; n++)
    for (int v = 0; v < 8; v++)
      if (view_shown(v) && hitPill[v][2] > 0 && in_rect(x, y, hitPill[v])) {
        library_native_set_view(v); scroll = 0; focus = 0; dirty = true; return;
      }
  for (int i = 0; i < 4; i++)
    if (in_rect(x, y, hitLegend[i])) {
      if (i == 0 && library_native_count()) { library_native_play(sel); return; }
      if (i == 1) { menu_build(); menuOpen = true; menuSel = menu_first(); dirty = true; return; }
      if (i == 2) {
        if (library_native_count()) {
          sel = library_native_selected();
          mediaOpen = true;
          mediaStoryTouch = false;
          mediaStoryOffset = 0;
          dirty = true;
        }
        return;
      }
      if (i == 3) {
        settingsOpen = true;
        toolsOpen = false;
        railSel = 2;
        focus = 4;
        settings_enter(SS_HOME);
        settingsScroll = 0;
        dirty = true;
        return;
      }
    }
  int count = library_native_count();
  int item_h = game_item_h();
  int first = item_h > 0 ? scroll / item_h : 0;
  if (library_native_grid())
    first *= game_cols();
  for (int i = first; i < count; i++) {
    int cx, cy, cw, ch;
    card_rect(i, &cx, &cy, &cw, &ch);
    if (y < content_y || y >= content_y + content_h) break;
    if (x >= cx && x < cx + cw && y >= cy && y < cy + ch) {
      library_native_select(i);
      sel = i;
      focus = 0;
      // Android's LazyGrid consumes a drag as a scroll: play / menu only if the finger stayed put.
      pendingGame = i;
      pendingMenu = x >= hitMenu[i][0] && y >= hitMenu[i][1] - main_px / 2;
      pendingMove = 0;
      pendingSince = SDL_GetTicks();
      dirty = true;
      return;
    }
  }
}
void library_android_drag(int x, int y, int dx, int dy) {
  (void)dx;
  if (!active || !dy)
    return;
  layout();
  if (mediaOpen) {
    mediaStoryOffset -= dy;
    if (mediaStoryOffset < 0) mediaStoryOffset = 0;
    mediaStoryTouch = true;
    dragVel = dy;
    dirty = true;
    return;
  }
  if (helpOpen) {
    if (x < content_x || x >= content_x + content_w || y < page_y || y >= page_y + page_h)
      return;
    if (docPage < 0) {
      docScroll -= dy;
      if (docScroll < 0) docScroll = 0;
    } else {
      docBodyScroll -= dy;
      if (docBodyScroll < 0) docBodyScroll = 0;
    }
    dragVel = dy;
    dirty = true;
    return;
  }
  if (settingsOpen) {
    if (x < content_x || x >= content_x + content_w || y < page_y || y >= page_y + page_h)
      return;
    settingsScroll -= dy;
    if (settingsScroll < 0) settingsScroll = 0;
    dragVel = dy;
    dirty = true;
    return;
  }
  if (toolsOpen) {
    if (x < content_x || x >= content_x + content_w || y < page_y || y >= page_y + page_h)
      return;
    toolsScroll -= dy;
    if (toolsScroll < 0) toolsScroll = 0;
    dragVel = dy;
    dirty = true;
    return;
  }
  if (x < content_x || x >= content_x + content_w || y < content_y || y >= content_y + content_h)
    return;
  // Android's LazyGrid/Column follows the finger: one pixel of drag is one pixel of list.
  if (pendingGame >= 0) {
    pendingMove += abs(dx) + abs(dy);
    if (pendingMove > dpix(8))
      pendingGame = -1;
  }
  scroll -= dy;
  dragVel = dy;
  game_scroll_clamp(library_native_count());
  if (focus == 2 || focus == 3 || focus == 1)
    focus = 0;
  dirty = true;
}
void library_android_hold(int x, int y, bool held) {
  (void)x;
  (void)y;
  Uint32 now = SDL_GetTicks();
  if (dragHeld && !held) {
    fling = dragVel;
    dragVel = 0;
  }
  dragHeld = held;
  if (held) {
    if (pendingGame >= 0 && now - pendingSince >= 500) {
      // Android's long-press opens the game menu; keep the cursor on that game.
      pendingGame = -1;
      pendingMenu = false;
      menu_build();
      menuOpen = true;
      menuSel = menu_first();
      fling = 0;
      dirty = true;
      return;
    }
    return;
  }
  if (!held && fling) {
    if (mediaOpen) {
      mediaStoryOffset -= fling;
      if (mediaStoryOffset < 0) mediaStoryOffset = 0;
      mediaStoryTouch = true;
    } else if (helpOpen) {
      if (docPage < 0) {
        docScroll -= fling;
        if (docScroll < 0) docScroll = 0;
      } else {
        docBodyScroll -= fling;
        if (docBodyScroll < 0) docBodyScroll = 0;
      }
    } else if (settingsOpen) {
      settingsScroll -= fling;
      if (settingsScroll < 0) settingsScroll = 0;
    } else if (toolsOpen) {
      toolsScroll -= fling;
      if (toolsScroll < 0) toolsScroll = 0;
    } else {
      scroll -= fling;
      game_scroll_clamp(library_native_count());
    }
    fling = fling * 9 / 10;
    if (abs(fling) <= 1)
      fling = 0;
    dirty = true;
  }
  if (pendingGame >= 0 && !held) {
    int game = pendingGame;
    bool menu = pendingMenu;
    pendingGame = -1;
    if (menu) {
      menu_build();
      menuOpen = true;
      menuSel = menu_first();
    } else {
      library_native_play(game);
    }
    dirty = true;
  }
}
void library_android_invalidate(void) { dirty = true; }
bool library_android_active(void) { return active; }
void library_android_resize(int width, int height) {
  if (width <= 0 || height <= 0) return;
  W = width; H = height; metrics();
  ui_kit_resize(W, H);
  icon_cache_free();
  panel_cache_free();
  tool_cache_free();
  media_bg_free();
  doc_lines_free();
  free(bg); bg = NULL;
  free(frame);
  frame = malloc((size_t)W * H * 4);
  dirty = true;
}
bool library_android_init(int width, int height) {
  if (active) return true;
  if (!ui_kit_init()) return false;
  active = true;
  library_android_resize(width, height);
  return true;
}
void library_android_shutdown(void) {
  active = false;
  icon_cache_free();
  panel_cache_free();
  tool_cache_free();
  media_bg_free();
  doc_lines_free();
  free(bg); bg = NULL;
  free(frame); frame = NULL;
}
bool library_android_draw(struct pd_canvas *c) {
  if (!active || !c) return false;
  if (c->w != W || c->h != H) library_android_resize(c->w, c->h);
  if (!dirty) return false;
  draw_frame(c);
  if (frame) memcpy(frame, c->px, (size_t)W * H * 4);
  return true;
}
bool library_android_clean_frame(struct pd_canvas *c) {
  if (!active || !c || !frame) return false;
  if (c->w != W || c->h != H) return false;
  memcpy(c->px, frame, (size_t)W * H * 4);
  return true;
}
