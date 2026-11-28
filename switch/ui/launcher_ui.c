/*
 * The Switch launcher, translated from PokeDaisy's Android LibraryActivity/LibraryScreen and the two reference
 * screenshots: a full-width rounded top bar (logo, POKéDAISY, six line-icon buttons), coloured filter pills with
 * counts, list/grid game cards, a floating button legend and light/dark themes. It reads ROMs, covers, saves and
 * actions from linux/library.c through library_native_*(); it never calls the old library's drawing.
 *
 * Text is TTF (PixelSmall/PixelOperator) at the renderer's real size (1280x720 handheld, 1920x1080 dock). Panels are
 * cached glass: the backdrop is blurred once per size/theme and sampled inside the rounded panels.
 */
#include "launcher_ui.h"

#include "library.h"
#include "pd_canvas.h"

#include <SDL.h>
#include <SDL_ttf.h>
#include <switch.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define MAX_GAMES_UI 1024

/* ---- palette: OptionColors / DaisyBackdrop / CategoryArt, from app/ ---- */
typedef struct {
  uint32_t page_top, page_bottom;
  uint32_t panel, panel_alt, border, text, muted, selected_fill, accent, danger, shadow;
  uint32_t blob[3];
} Palette;

static const Palette LIGHT = {
    0xFBFAFE, 0xF2EEF8, 0xFFFFFF, 0xF4F2F8, 0xD8D4E3, 0x3A3A44, 0x7C7C88, 0xFFF9EC, 0xFFB238, 0xCB0707, 0xD6D6CE,
    {0xFFD2CC, 0xFFF0B0, 0xD6E2FF}};
static const Palette DARK = {
    0x171925, 0x0E1016, 0x1D2128, 0x242A35, 0x3A4150, 0xE3E6EC, 0x8F95A3, 0x2A2F3A, 0xFFB238, 0xFF6A5C, 0x0B0D11,
    {0x6A2F45, 0x6A4418, 0x233A7A}};

static const uint32_t PILL_COLOR[8] = {0x4A5670, 0xE0A010, 0x2F7FD8, 0x8A8A94,
                                       0xF5C524, 0x6A35A8, 0x1FB8AA, 0xD9302E};
static const char *const PILL_LABEL[8] = {"ALL", "FAVORITES", "RECENT", "GB", "GBC", "GBA", "DS", "HACKS"};

static int W, H, ui;
static bool active, dirty;
static TTF_Font *fontSmall, *fontTitle;
static uint32_t *bg, *bgBlur, *frame;
static int frameW, frameH;

static int focus;      // 0 games, 1 pills, 2 header
static int headerSel;  // 0 sort, 1 view, 2 add, 3 refresh, 4 help, 5 settings
static int sel, scroll;
static bool optionsOpen, settingsOpen;
static int optionsSel, settingsSel;
static bool touchWasDown, touchLong;
static Uint32 touchAt;
static int touchCard;
static char notice[160];
static Uint32 noticeUntil;
static bool infoOpen;
static bool deleteOpen, backupOpen, sortOpen, backupConfirm;
static int deleteSel, backupSel, backupN, sortSel;
enum {
  MA_FAVORITE, MA_INFO, MA_RENAME, MA_RESTORE, MA_HIDE, MA_DELETE
};
struct MenuEntry { const char *label; int action; bool enabled; };
static struct MenuEntry menu[16];
static int menuN;
static const void *lastCovers[MAX_GAMES_UI];
static int lastCount;
static bool lastDark;
static int lastView;
static bool lastGrid;
static unsigned lastSelected;

/* ---- small drawing helpers (ARGB canvas: pd_canvas keeps 0xRRGGBB; alpha is blended here) ---- */
static uint32_t mix(uint32_t a, uint32_t b, int k) {
  int ar = a >> 16 & 255, ag = a >> 8 & 255, ab = a & 255;
  int br = b >> 16 & 255, bgc = b >> 8 & 255, bb = b & 255;
  int r = ar + (br - ar) * k / 255, g = ag + (bgc - ag) * k / 255, bl = ab + (bb - ab) * k / 255;
  return (uint32_t)r << 16 | (uint32_t)g << 8 | (uint32_t)bl;
}
static void put(struct pd_canvas *c, int x, int y, uint32_t col) {
  if (!c || !c->px || x < c->cx0 || x >= c->cx1 || y < c->cy0 || y >= c->cy1)
    return;
  c->px[y * c->w + x] = col & 0xFFFFFF;
}
static void blend(struct pd_canvas *c, int x, int y, uint32_t col, int a) {
  if (a <= 0 || !c || !c->px || x < c->cx0 || x >= c->cx1 || y < c->cy0 || y >= c->cy1)
    return;
  if (a >= 255) {
    c->px[y * c->w + x] = col & 0xFFFFFF;
    return;
  }
  uint32_t d = c->px[y * c->w + x];
  c->px[y * c->w + x] = mix(d, col, a);
}
static int cov(int x, int y, int w, int h, int r) {
  if (x < 0 || y < 0 || x >= w || y >= h)
    return 0;
  int cx = x < r ? r : x >= w - r ? w - r - 1 : x;
  int cy = y < r ? r : y >= h - r ? h - r - 1 : y;
  float d = sqrtf((float)(x - cx) * (x - cx) + (float)(y - cy) * (y - cy));
  float a = (float)r + 0.5f - d;
  return a <= 0 ? 0 : a >= 1 ? 255 : (int)(a * 255);
}
static void round_fill(struct pd_canvas *c, int x, int y, int w, int h, int r, uint32_t col, int alpha) {
  if (w <= 0 || h <= 0)
    return;
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++) {
      int a = cov(xx, yy, w, h, r);
      if (a)
        blend(c, x + xx, y + yy, col, a * alpha / 255);
    }
}
static void round_stroke(struct pd_canvas *c, int x, int y, int w, int h, int r, int t, uint32_t col, int alpha) {
  if (w <= 0 || h <= 0)
    return;
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++) {
      int a = cov(xx, yy, w, h, r);
      int b = cov(xx - t, yy - t, w - 2 * t, h - 2 * t, r - t);
      int ring = a - b;
      if (ring > 0)
        blend(c, x + xx, y + yy, col, ring * alpha / 255);
    }
}
static void line(struct pd_canvas *c, int x0, int y0, int x1, int y1, int t, uint32_t col, int a) {
  int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1, err = dx + dy;
  for (;;) {
    for (int yy = -t / 2; yy <= t / 2; yy++)
      for (int xx = -t / 2; xx <= t / 2; xx++)
        blend(c, x0 + xx, y0 + yy, col, a);
    if (x0 == x1 && y0 == y1)
      break;
    int e2 = 2 * err;
    if (e2 >= dy)
      err += dy, x0 += sx;
    if (e2 <= dx)
      err += dx, y0 += sy;
  }
}
static void fill_circle(struct pd_canvas *c, int cx, int cy, int r, uint32_t col, int a) {
  for (int y = -r; y <= r; y++)
    for (int x = -r; x <= r; x++)
      if (x * x + y * y <= r * r)
        blend(c, cx + x, cy + y, col, a);
}
static void stroke_circle(struct pd_canvas *c, int cx, int cy, int r, int t, uint32_t col, int a) {
  for (int y = -r - t; y <= r + t; y++)
    for (int x = -r - t; x <= r + t; x++) {
      int d2 = x * x + y * y;
      if (d2 <= (r + t / 2) * (r + t / 2) && d2 >= (r - t / 2) * (r - t / 2))
        blend(c, cx + x, cy + y, col, a);
    }
}
static void fill_tri(struct pd_canvas *c, int x1, int y1, int x2, int y2, int x3, int y3, uint32_t col, int a) {
  int minx = x1 < x2 ? x1 < x3 ? x1 : x3 : x2 < x3 ? x2 : x3;
  int maxx = x1 > x2 ? x1 > x3 ? x1 : x3 : x2 > x3 ? x2 : x3;
  int miny = y1 < y2 ? y1 < y3 ? y1 : y3 : y2 < y3 ? y2 : y3;
  int maxy = y1 > y2 ? y1 > y3 ? y1 : y3 : y2 > y3 ? y2 : y3;
  int d = (y2 - y3) * (x1 - x3) + (x3 - x2) * (y1 - y3);
  if (!d)
    return;
  for (int y = miny; y <= maxy; y++)
    for (int x = minx; x <= maxx; x++) {
      int a1 = (y2 - y3) * (x - x3) + (x3 - x2) * (y - y3);
      int b1 = (y3 - y1) * (x - x3) + (x1 - x3) * (y - y3);
      int c1 = d - a1 - b1;
      if ((a1 >= 0 && b1 >= 0 && c1 >= 0) || (a1 <= 0 && b1 <= 0 && c1 <= 0))
        blend(c, x, y, col, a);
    }
}

/* ---- TTF text cache ---- */
#define TC_MAX 512
typedef struct {
  char text[192];
  int font, px;
  uint32_t color;
  SDL_Surface *surf;
  unsigned used;
} TextCache;
static TextCache tc[TC_MAX];
static unsigned tcClock;

static int font_for(const char *text, int font) {
  if (font == 0 && text)
    for (const unsigned char *p = (const unsigned char *)text; *p; p++)
      if (*p >= 0x80)
        return 1; // PixelSmall has Latin-1 gaps in places; PixelOperator keeps Pokémon/é whole
  return font;
}
static SDL_Surface *tc_get(const char *text, int font, int px, uint32_t color) {
  if (!text || !*text)
    return NULL;
  font = font_for(text, font);
  for (int i = 0; i < TC_MAX; i++)
    if (tc[i].surf && tc[i].font == font && tc[i].px == px && tc[i].color == color && !strcmp(tc[i].text, text)) {
      tc[i].used = ++tcClock;
      return tc[i].surf;
    }
  TTF_Font *f = font ? fontTitle : fontSmall;
  if (!f || TTF_SetFontSize(f, px) < 0)
    return NULL;
  SDL_Color col = {(Uint8)(color >> 16), (Uint8)(color >> 8), (Uint8)color, 255};
  SDL_Surface *raw = TTF_RenderUTF8_Blended(f, text, col);
  if (!raw)
    return NULL;
  SDL_Surface *surf = SDL_ConvertSurfaceFormat(raw, SDL_PIXELFORMAT_ARGB8888, 0);
  SDL_FreeSurface(raw);
  if (!surf)
    return NULL;
  int slot = -1;
  unsigned oldest = ~0u;
  for (int i = 0; i < TC_MAX; i++)
    if (!tc[i].surf) {
      slot = i;
      break;
    } else if (tc[i].used < oldest) {
      oldest = tc[i].used;
      slot = i;
    }
  if (tc[slot].surf) {
    SDL_FreeSurface(tc[slot].surf);
    tc[slot].surf = NULL;
  }
  snprintf(tc[slot].text, sizeof tc[slot].text, "%s", text);
  tc[slot].font = font;
  tc[slot].px = px;
  tc[slot].color = color;
  tc[slot].surf = surf;
  tc[slot].used = ++tcClock;
  return surf;
}
static int text_width(const char *text, int font, int px) {
  if (!text || !*text)
    return 0;
  font = font_for(text, font);
  TTF_Font *f = font ? fontTitle : fontSmall;
  if (!f || TTF_SetFontSize(f, px) < 0)
    return 0;
  int w = 0, h = 0;
  return TTF_SizeUTF8(f, text, &w, &h) == 0 ? w : 0;
}
static bool keyboard_text(const char *guide, const char *initial, char *out, size_t outsz) {
  if (!out || outsz < 2)
    return false;
  out[0] = 0;
  const size_t cap = outsz > 128 ? 128 : outsz; // leave room for a ROM's extension and FAT limits
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0)))
    return false;
  swkbdConfigMakePresetDefault(&kbd);
  swkbdConfigSetType(&kbd, SwkbdType_Normal);
  if (guide && *guide)
    swkbdConfigSetGuideText(&kbd, guide);
  swkbdConfigSetInitialText(&kbd, initial ? initial : "");
  swkbdConfigSetStringLenMax(&kbd, (u32)(cap - 1));
  const Result rc = swkbdShow(&kbd, out, cap);
  swkbdClose(&kbd);
  fprintf(stderr, "[swkbd] guide=\"%s\" rc=0x%x\n", guide ? guide : "", (unsigned)rc);
  if (R_FAILED(rc)) {
    out[0] = 0;
    return false;
  }
  return true;
}
static void text_blit(struct pd_canvas *c, SDL_Surface *s, int x, int y) {
  if (!s)
    return;
  for (int yy = 0; yy < s->h; yy++)
    for (int xx = 0; xx < s->w; xx++) {
      uint32_t p = ((uint32_t *)s->pixels)[(yy * s->pitch + xx * 4) / 4];
      int a = p >> 24;
      if (a)
        blend(c, x + xx, y + yy, p & 0xFFFFFF, a);
    }
}
static void text_draw(struct pd_canvas *c, int x, int y, const char *text, int font, int px, uint32_t color,
                      uint32_t shadow, int align) {
  int w = text_width(text, font, px);
  int dx = align == 1 ? x - w / 2 : align == 2 ? x - w : x;
  if (shadow != 0xFFFFFFFFu) {
    SDL_Surface *s = tc_get(text, font, px, shadow);
    text_blit(c, s, dx + ui, y + ui);
  }
  SDL_Surface *s = tc_get(text, font, px, color);
  text_blit(c, s, dx, y);
}
static void text_fit(struct pd_canvas *c, int x, int y, int maxw, const char *text, int font, int px, uint32_t color,
                     uint32_t shadow) {
  if (!text)
    return;
  char buf[192];
  snprintf(buf, sizeof buf, "%s", text);
  if (text_width(buf, font, px) > maxw) {
    size_t n = strlen(buf);
    while (n > 1 && text_width(buf, font, px) > maxw)
      buf[--n] = 0;
  }
  text_draw(c, x, y, buf, font, px, color, shadow, 0);
}

/* ---- background and cached glass ---- */
static void bg_blend(uint32_t *b, int x, int y, uint32_t col, int a) {
  if (a <= 0 || x < 0 || y < 0 || x >= W || y >= H)
    return;
  b[y * W + x] = mix(b[y * W + x], col, a);
}
static void flower(uint32_t *b, int cx, int cy, int r, uint32_t petal, uint32_t heart, int alpha) {
  for (int k = 0; k < 5; k++) {
    float a = (float)k * 2 * (float)M_PI / 5 - (float)M_PI / 2;
    int px = cx + (int)(cosf(a) * r), py = cy + (int)(sinf(a) * r);
    for (int y = -r / 2; y <= r / 2; y++)
      for (int x = -r / 2; x <= r / 2; x++)
        if (x * x + y * y <= (r / 2) * (r / 2))
          bg_blend(b, px + x, py + y, petal, alpha);
  }
  for (int y = -r / 3; y <= r / 3; y++)
    for (int x = -r / 3; x <= r / 3; x++)
      if (x * x + y * y <= (r / 3) * (r / 3))
        bg_blend(b, cx + x, cy + y, heart, alpha);
}
static void blur_h(const uint32_t *in, uint32_t *out, int w, int h, int r) {
  for (int y = 0; y < h; y++) {
    uint64_t sr = 0, sg = 0, sb = 0;
    int cnt = 0;
    for (int x = -r; x <= r; x++) {
      int xx = x < 0 ? 0 : x >= w ? w - 1 : x;
      uint32_t p = in[y * w + xx];
      sr += p >> 16 & 255, sg += p >> 8 & 255, sb += p & 255, cnt++;
    }
    for (int x = 0; x < w; x++) {
      out[y * w + x] = (uint32_t)(sr / cnt) << 16 | (uint32_t)(sg / cnt) << 8 | (uint32_t)(sb / cnt);
      int add = x + r + 1, sub = x - r;
      add = add >= w ? w - 1 : add;
      sub = sub < 0 ? 0 : sub;
      uint32_t pa = in[y * w + add], ps = in[y * w + sub];
      sr += (pa >> 16 & 255) - (ps >> 16 & 255);
      sg += (pa >> 8 & 255) - (ps >> 8 & 255);
      sb += (pa & 255) - (ps & 255);
    }
  }
}
static void blur_v(const uint32_t *in, uint32_t *out, int w, int h, int r) {
  for (int x = 0; x < w; x++) {
    uint64_t sr = 0, sg = 0, sb = 0;
    int cnt = 0;
    for (int y = -r; y <= r; y++) {
      int yy = y < 0 ? 0 : y >= h ? h - 1 : y;
      uint32_t p = in[yy * w + x];
      sr += p >> 16 & 255, sg += p >> 8 & 255, sb += p & 255, cnt++;
    }
    for (int y = 0; y < h; y++) {
      out[y * w + x] = (uint32_t)(sr / cnt) << 16 | (uint32_t)(sg / cnt) << 8 | (uint32_t)(sb / cnt);
      int add = y + r + 1, sub = y - r;
      add = add >= h ? h - 1 : add;
      sub = sub < 0 ? 0 : sub;
      uint32_t pa = in[add * w + x], ps = in[sub * w + x];
      sr += (pa >> 16 & 255) - (ps >> 16 & 255);
      sg += (pa >> 8 & 255) - (ps >> 8 & 255);
      sb += (pa & 255) - (ps & 255);
    }
  }
}
static void build_background(void) {
  free(bg);
  free(bgBlur);
  bg = malloc((size_t)W * H * 4);
  bgBlur = malloc((size_t)W * H * 4);
  uint32_t *tmp = malloc((size_t)W * H * 4);
  if (!bg || !bgBlur || !tmp) {
    free(bg);
    free(bgBlur);
    free(tmp);
    bg = bgBlur = NULL;
    return;
  }
  bool dark = library_native_dark();
  const Palette *p = dark ? &DARK : &LIGHT;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      bg[y * W + x] = mix(p->page_top, p->page_bottom, y * 255 / (H - 1));
  struct {
    float x, y, r;
    int c;
  } blobs[3] = {{0.11f, -0.02f, 0.36f, 0}, {0.90f, 0.20f, 0.34f, 1}, {0.45f, 0.98f, 0.40f, 2}};
  int big = W > H ? W : H;
  for (int i = 0; i < 3; i++) {
    int cx = (int)(blobs[i].x * W), cy = (int)(blobs[i].y * H), r = (int)(blobs[i].r * big);
    for (int y = -r; y <= r; y++)
      for (int x = -r; x <= r; x++) {
        int d2 = x * x + y * y;
        if (d2 > r * r)
          continue;
        float f = 1.0f - sqrtf((float)d2) / r;
        bg_blend(bg, cx + x, cy + y, p->blob[blobs[i].c], (int)(f * 70));
      }
  }
  /* The faint petals of DaisyBackdrop, placed like the site's. */
  flower(bg, (int)(W * 0.83f), (int)(H * 0.74f), (int)(H * 0.055f), p->blob[0], p->blob[1], dark ? 18 : 30);
  flower(bg, (int)(W * 0.15f), (int)(H * 0.87f), (int)(H * 0.045f), p->blob[1], p->blob[2], dark ? 16 : 26);
  flower(bg, (int)(W * 0.94f), (int)(H * 0.36f), (int)(H * 0.035f), p->blob[2], p->blob[0], dark ? 14 : 22);
  int r = 7 * ui;
  blur_h(bg, tmp, W, H, r);
  blur_v(tmp, bgBlur, W, H, r);
  free(tmp);
}

/* ---- layout ---- */
typedef struct {
  int margin, header_x, header_y, header_w, header_h, btn, btn_gap;
  int pills_y, pill_h;
  int content_x, content_y, content_w, content_h;
  int list_h, list_cover, list_gap;
  int cols, grid_gap, grid_w, grid_cover, grid_h;
  int legend_w, legend_h;
} Layout;
static Layout L;
static void layout(void) {
  L.margin = 12 * ui;
  L.header_x = L.margin;
  L.header_y = 8 * ui;
  L.header_w = W - 2 * L.margin;
  L.header_h = 38 * ui;
  L.btn = 27 * ui;
  L.btn_gap = 6 * ui;
  L.pills_y = L.header_y + L.header_h + 8 * ui;
  L.pill_h = 23 * ui;
  L.content_x = L.margin;
  L.content_y = L.pills_y + L.pill_h + 9 * ui;
  L.content_w = W - 2 * L.margin;
  L.content_h = H - L.content_y - 8 * ui;
  L.list_h = 62 * ui;
  L.list_cover = 46 * ui;
  L.list_gap = 6 * ui;
  L.cols = W >= 1700 ? 6 : W >= 1100 ? 5 : 4;
  L.grid_gap = 7 * ui;
  L.grid_w = (L.content_w - (L.cols - 1) * L.grid_gap) / L.cols;
  L.grid_cover = L.grid_w - 12 * ui;
  L.grid_h = L.grid_cover + 20 * ui;
  L.legend_w = 220 * ui;
  L.legend_h = 24 * ui;
}
static void header_rect(int i, int *x, int *y, int *w, int *h) {
  layout();
  int rx = L.header_x + L.header_w - L.margin - 5 * L.btn - 4 * L.btn_gap;
  *x = rx + i * (L.btn + L.btn_gap);
  *y = L.header_y + (L.header_h - L.btn) / 2;
  *w = L.btn;
  *h = L.btn;
}
static int pill_width(int v) {
  int px = 8 * ui;
  int w = 8 * ui + text_width(PILL_LABEL[v], 0, px) + 5 * ui;
  if (v == 1 || v == 2)
    w += 9 * ui;
  char n[16];
  snprintf(n, sizeof n, "%d", library_native_view_count_for(v));
  return w + text_width(n, 0, px) + 8 * ui;
}
static void pill_rect(int v, int *x, int *w) {
  layout();
  int xx = L.content_x;
  for (int i = 0; i < v; i++)
    xx += pill_width(i) + 5 * ui;
  *x = xx;
  *w = pill_width(v);
}
static void card_rect(int i, int *x, int *y, int *w, int *h) {
  layout();
  int first = scroll * (library_native_grid() ? L.cols : 1);
  int rel = i - first;
  if (rel < 0)
    return;
  if (library_native_grid()) {
    *x = L.content_x + (rel % L.cols) * (L.grid_w + L.grid_gap);
    *y = L.content_y + (rel / L.cols) * (L.grid_h + L.grid_gap);
    *w = L.grid_w;
    *h = L.grid_h;
  } else {
    *x = L.content_x;
    *y = L.content_y + rel * (L.list_h + L.list_gap);
    *w = L.content_w;
    *h = L.list_h;
  }
}
static int card_at(int x, int y) {
  if (y < L.content_y || y >= L.content_y + L.content_h)
    return -1;
  int n = library_native_count();
  int first = scroll * (library_native_grid() ? L.cols : 1);
  for (int i = first; i < n; i++) {
    int bx, by, bw, bh;
    card_rect(i, &bx, &by, &bw, &bh);
    if (y >= by && y < by + bh) {
      if (x >= bx && x < bx + bw)
        return i;
      return -1;
    }
  }
  return -1;
}

/* ---- icons ---- */
static void icon_sort(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  int t = (s > 18 ? 3 : 2);
  line(c, cx - s / 2, cy - s / 3, cx + s / 2, cy - s / 3, t, col, 255);
  line(c, cx - s / 2, cy, cx + s / 4, cy, t, col, 255);
  line(c, cx - s / 2, cy + s / 3, cx, cy + s / 3, t, col, 255);
}
static void icon_search(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  int r = s / 3;
  stroke_circle(c, cx - s / 8, cy - s / 8, r, 2 * ui, col, 255);
  line(c, cx + r / 2, cy + r / 2, cx + s / 2, cy + s / 2, 2 * ui, col, 255);
}
static void icon_grid(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  int q = s / 3, g = s / 8;
  for (int y = 0; y < 2; y++)
    for (int x = 0; x < 2; x++)
      round_fill(c, cx - s / 2 + x * (q + g), cy - s / 2 + y * (q + g), q, q, 2 * ui, col, 255);
}
static void icon_refresh(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  int r = s / 2 - 2 * ui;
  stroke_circle(c, cx, cy, r, 2 * ui, col, 255);
  fill_tri(c, cx + r - 2 * ui, cy - r - 2 * ui, cx + r + 4 * ui, cy - r + 2 * ui, cx + r - 2 * ui, cy - r + 6 * ui, col, 255);
}
static void icon_help(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  stroke_circle(c, cx, cy, s / 2 - 2 * ui, 2 * ui, col, 255);
  text_draw(c, cx, cy - s / 3, "?", 0, s / 2, col, 0xFFFFFFFFu, 1);
}
static void icon_star(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  int r = s / 2;
  for (int k = 0; k < 5; k++) {
    float a = -M_PI / 2 + k * 2 * M_PI / 5;
    float b = a + M_PI / 5;
    fill_tri(c, cx, cy, cx + (int)(cosf(a) * r), cy + (int)(sinf(a) * r),
             cx + (int)(cosf(b) * r / 2), cy + (int)(sinf(b) * r / 2), col, 255);
  }
}
static void icon_clock(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  int r = s / 2 - 1 * ui;
  stroke_circle(c, cx, cy, r, 2 * ui, col, 255);
  line(c, cx, cy, cx, cy - r + 2 * ui, 2, col, 255);
  line(c, cx, cy, cx + r - 2 * ui, cy, 2, col, 255);
}
static void icon_dots(struct pd_canvas *c, int cx, int cy, int r, uint32_t col) {
  for (int k = -1; k <= 1; k++)
    fill_circle(c, cx, cy + k * r * 3, r, col, 255);
}
static void icon_disk(struct pd_canvas *c, int cx, int cy, int s, uint32_t col) {
  round_fill(c, cx - s / 2, cy - s / 2, s, s, 2 * ui, col, 255);
  round_fill(c, cx - s / 4, cy - s / 2 + 2 * ui, s / 2, s / 3, ui, 0xFFFFFF, 255);
  round_fill(c, cx - s / 3, cy + s / 6, s / 3, 2 * ui, ui, 0xFFFFFF, 255);
}
static void draw_button_icon(struct pd_canvas *c, int i, int cx, int cy, int s, uint32_t col) {
  switch (i) {
  case 0: icon_sort(c, cx, cy, s, col); break;
  case 1: icon_search(c, cx, cy, s, col); break;
  case 2: icon_grid(c, cx, cy, s, col); break;
  case 3: icon_refresh(c, cx, cy, s, col); break;
  default: icon_help(c, cx, cy, s, col); break;
  }
}
static void draw_flower(struct pd_canvas *c, int cx, int cy, int r, bool dark) {
  for (int k = 0; k < 5; k++) {
    float a = (float)k * 2 * (float)M_PI / 5 - (float)M_PI / 2;
    fill_circle(c, cx + (int)(cosf(a) * r), cy + (int)(sinf(a) * r), r * 2 / 3, dark ? 0xE86A7A : 0xE84A5F, 255);
  }
  fill_circle(c, cx, cy, r / 2, 0xFFD54A, 255);
  fill_circle(c, cx, cy, r / 5, 0xFFFFFF, 255);
}

/* ---- panels ---- */
static void glass_panel(struct pd_canvas *c, int x, int y, int w, int h, int r, uint32_t border, uint32_t fill,
                        bool selected) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  int t = selected ? 3 * ui : 2 * ui;
  for (int yy = 0; yy < h; yy++)
    for (int xx = 0; xx < w; xx++) {
      int a = cov(xx, yy, w, h, r);
      if (!a)
        continue;
      int inner = cov(xx - t, yy - t, w - 2 * t, h - 2 * t, r - t);
      int ring = a - inner;
      if (inner > 0) {
        uint32_t base = bgBlur ? bgBlur[(y + yy) * W + x + xx] : p->panel;
        uint32_t col = mix(base, fill, 220);
        blend(c, x + xx, y + yy, col, inner);
      }
      if (ring > 0)
        blend(c, x + xx, y + yy, border, ring);
    }
}
static void draw_divider(struct pd_canvas *c, int x, int y, int w) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  blend(c, x, y, p->border, 160);
  for (int i = 0; i < w; i++)
    blend(c, x + i, y, p->border, 160);
}

/* ---- game art ---- */
static const uint32_t CAT_COLOR[5] = {0x8A8A94, 0xF5C524, 0x6A35A8, 0x1FB8AA, 0xD9302E};
static const char *const CAT_NAME[5] = {"GB", "GBC", "GBA", "DS", "HACK"};
static void draw_cover(struct pd_canvas *c, int x, int y, int s, const struct library_native_game *g) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  if (g && g->cover && g->coverSize > 0) {
    for (int yy = 0; yy < s; yy++)
      for (int xx = 0; xx < s; xx++) {
        int sx = xx * g->coverSize / s, sy = yy * g->coverSize / s;
        put(c, x + xx, y + yy, g->cover[sy * g->coverSize + sx]);
      }
  } else {
    int cat = g ? g->category : 0;
    if (cat < 0 || cat > 4)
      cat = 4;
    uint32_t col = CAT_COLOR[cat];
    round_fill(c, x, y, s, s, 6 * ui, col, 255);
    for (int yy = 0; yy < s; yy++)
      for (int xx = 0; xx < s; xx++)
        if (((xx + yy) / (4 * ui)) % 4 == 0)
          blend(c, x + xx, y + yy, 0xFFFFFF, 24);
    text_draw(c, x + s / 2, y + s / 2 - 6 * ui, CAT_NAME[cat], 0, s / 7, 0xFFFFFF, 0x000000, 1);
  }
  round_stroke(c, x, y, s, s, 6 * ui, 2 * ui, p->border, 220);
}

/* ---- header, pills, cards, legend ---- */
static void draw_header(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  layout();
  glass_panel(c, L.header_x, L.header_y, L.header_w, L.header_h, 14 * ui, p->border, p->panel, false);
  draw_flower(c, L.header_x + 18 * ui, L.header_y + L.header_h / 2, 5 * ui, library_native_dark());
  char title[96];
  const char *q = library_native_search();
  if (q && *q)
    snprintf(title, sizeof title, "SEARCH: %s", q);
  else
    snprintf(title, sizeof title, "POKéDAISY");
  text_fit(c, L.header_x + 32 * ui, L.header_y + (L.header_h - 15 * ui) / 2, L.header_w - 32 * ui - 5 * L.btn - 4 * L.btn_gap - 30 * ui,
           title, 1, 15 * ui, p->text, p->shadow);
  for (int i = 0; i < 5; i++) {
    int x, y, w, h;
    header_rect(i, &x, &y, &w, &h);
    uint32_t border = (focus == 2 && headerSel == i) ? p->accent : p->border;
    glass_panel(c, x, y, w, h, 8 * ui, border, p->panel_alt, focus == 2 && headerSel == i);
    draw_button_icon(c, i, x + w / 2, y + h / 2, w * 3 / 5, p->text);
  }
}
static void draw_pills(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  layout();
  int px = L.content_x;
  int view = library_native_view();
  for (int v = 0; v < 8; v++) {
    int w = pill_width(v);
    if (px + w > L.content_x + L.content_w)
      break;
    bool on = v == view;
    uint32_t col = PILL_COLOR[v];
    glass_panel(c, px, L.pills_y, w, L.pill_h, 12 * ui, on ? col : col, on ? col : p->panel, on);
    if (on) {
      /* CategoryArt's diagonal stripes, as in QuickViewPills. */
      for (int yy = 3 * ui; yy < L.pill_h - 3 * ui; yy++)
        for (int xx = 3 * ui; xx < w - 3 * ui; xx++)
          if (((xx + yy) / (4 * ui)) % 4 == 0)
            blend(c, px + xx, L.pills_y + yy, 0xFFFFFF, 36);
    }
    int tx = px + 8 * ui;
    if (v == 1 || v == 2) {
      if (v == 1)
        icon_star(c, tx + 4 * ui, L.pills_y + L.pill_h / 2, 9 * ui, on ? 0xFFFFFF : col);
      else
        icon_clock(c, tx + 4 * ui, L.pills_y + L.pill_h / 2, 9 * ui, on ? 0xFFFFFF : col);
      tx += 11 * ui;
    }
    uint32_t ink = on ? 0xFFFFFF : (library_native_dark() ? col : mix(col, 0x000000, 90));
    text_draw(c, tx, L.pills_y + (L.pill_h - 8 * ui) / 2, PILL_LABEL[v], 0, 8 * ui, ink, on ? 0x000000 : p->shadow, 0);
    tx += text_width(PILL_LABEL[v], 0, 8 * ui) + 5 * ui;
    char n[16];
    snprintf(n, sizeof n, "%d", library_native_view_count_for(v));
    text_draw(c, tx, L.pills_y + (L.pill_h - 8 * ui) / 2, n, 0, 8 * ui, on ? 0xFFFFFF : p->muted, 0xFFFFFFFFu, 0);
    if (focus == 1 && on)
      round_stroke(c, px, L.pills_y, w, L.pill_h, 12 * ui, 2 * ui, p->accent, 255);
    px += w + 5 * ui;
  }
}
static void draw_list_card(struct pd_canvas *c, int i, int x, int y, int w, int h) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  const struct library_native_game *g = library_native_at(i);
  if (!g)
    return;
  bool on = i == sel && focus == 0;
  glass_panel(c, x, y, w, h, 12 * ui, on ? p->accent : p->border, on ? p->selected_fill : p->panel, on);
  draw_cover(c, x + 8 * ui, y + (h - L.list_cover) / 2, L.list_cover, g);
  int tx = x + L.list_cover + 18 * ui;
  text_fit(c, tx, y + 9 * ui, w - (tx - x) - 56 * ui, g->title, 0, 12 * ui, p->text, p->shadow);
  text_fit(c, tx, y + 33 * ui, w - (tx - x) - 56 * ui, g->path, 0, 7 * ui, p->muted, 0xFFFFFFFFu);
  if (g->favorite)
    icon_star(c, x + w - 44 * ui, y + 16 * ui, 12 * ui, library_native_dark() ? 0xF2C24A : 0xE0A010);
  if (g->hasSave)
    icon_disk(c, x + w - 18 * ui, y + h - 16 * ui, 9 * ui, p->muted);
  icon_dots(c, x + w - 16 * ui, y + h / 2, 2 * ui, p->muted);
  if (on)
    round_stroke(c, x, y, w, h, 12 * ui, 3 * ui, p->accent, 255);
}
static void draw_grid_card(struct pd_canvas *c, int i, int x, int y, int w, int h) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  const struct library_native_game *g = library_native_at(i);
  if (!g)
    return;
  bool on = i == sel && focus == 0;
  glass_panel(c, x, y, w, h, 12 * ui, on ? p->accent : p->border, on ? p->selected_fill : p->panel, on);
  draw_cover(c, x + 6 * ui, y + 6 * ui, L.grid_cover, g);
  text_fit(c, x + 8 * ui, y + L.grid_cover + 9 * ui, w - 30 * ui, g->title, 0, 9 * ui, p->text, p->shadow);
  if (g->favorite)
    icon_star(c, x + w - 24 * ui, y + L.grid_cover + 16 * ui, 10 * ui, library_native_dark() ? 0xF2C24A : 0xE0A010);
  if (g->hasSave)
    icon_disk(c, x + w - 18 * ui, y + h - 13 * ui, 9 * ui, p->muted);
  if (on)
    round_stroke(c, x, y, w, h, 12 * ui, 3 * ui, p->accent, 255);
}
static void draw_legend(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  layout();
  int w = L.legend_w, h = L.legend_h;
  int x = W - L.margin - w, y = H - L.margin - h;
  glass_panel(c, x, y, w, h, h / 2, p->border, p->panel, false);
  int px = x + 12 * ui;
  struct { const char *letter, *label; uint32_t col; } items[3] = {
      {"A", "OPEN", 0xD9302E}, {"B", "OPTIONS", 0xF5C524}, {"Y", "SETTINGS", 0x2F9E44}};
  for (int i = 0; i < 3; i++) {
    fill_circle(c, px + 6 * ui, y + h / 2, 6 * ui, items[i].col, 255);
    text_draw(c, px + 6 * ui, y + h / 2 - 4 * ui, items[i].letter, 0, 7 * ui, 0xFFFFFF, 0x000000, 1);
    px += 14 * ui;
    text_draw(c, px, y + (h - 7 * ui) / 2, items[i].label, 0, 7 * ui, p->text, p->shadow, 0);
    px += text_width(items[i].label, 0, 7 * ui) + 12 * ui;
  }
}
static void draw_notice(struct pd_canvas *c) {
  if (!notice[0] || SDL_GetTicks() >= noticeUntil)
    return;
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  int w = text_width(notice, 0, 8 * ui) + 28 * ui, h = 22 * ui;
  int x = (W - w) / 2, y = H - 42 * ui;
  glass_panel(c, x, y, w, h, h / 2, p->border, p->panel, false);
  text_draw(c, W / 2, y + (h - 8 * ui) / 2, notice, 0, 8 * ui, p->text, p->shadow, 1);
}
static void draw_options(struct pd_canvas *c);
static void draw_info(struct pd_canvas *c);
static void draw_delete(struct pd_canvas *c);
static void draw_backup(struct pd_canvas *c);
static void draw_sort(struct pd_canvas *c);
static void draw_settings(struct pd_canvas *c);

/* ---- frame ---- */
static void render_frame(void) {
  if (!frame || !bg)
    return;
  memcpy(frame, bg, (size_t)W * H * 4);
  struct pd_canvas fc;
  pd_canvas_init(&fc, W, H, frame);
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  layout();
  draw_header(&fc);
  draw_pills(&fc);
  int n = library_native_count();
  sel = library_native_selected();
  if (sel < 0)
    sel = 0;
  if (sel >= n)
    sel = n ? n - 1 : 0;
  bool grid = library_native_grid();
  int cols = grid ? L.cols : 1;
  int rowH = grid ? L.grid_h + L.grid_gap : L.list_h + L.list_gap;
  int visible = L.content_h / (rowH ? rowH : 1);
  if (visible < 1)
    visible = 1;
  if (n) {
    int row = sel / cols;
    if (row < scroll)
      scroll = row;
    if (row >= scroll + visible)
      scroll = row - visible + 1;
    if (scroll < 0)
      scroll = 0;
  } else
    scroll = 0;
  pd_clip(&fc, L.content_x, L.content_y, L.content_w, L.content_h);
  if (n == 0) {
    glass_panel(&fc, L.content_x, L.content_y, L.content_w, 42 * ui, 12 * ui, p->border, p->panel, false);
    text_draw(&fc, L.content_x + L.content_w / 2, L.content_y + 14 * ui, "No games found. Put your ROMs in roms/ and press refresh.",
              0, 8 * ui, p->muted, p->shadow, 1);
  } else if (grid) {
    int first = scroll * L.cols;
    for (int i = first; i < n; i++) {
      int x, y, w, h;
      card_rect(i, &x, &y, &w, &h);
      if (y >= L.content_y + L.content_h)
        break;
      draw_grid_card(&fc, i, x, y, w, h);
    }
  } else {
    int first = scroll;
    for (int i = first; i < n; i++) {
      int x, y, w, h;
      card_rect(i, &x, &y, &w, &h);
      if (y >= L.content_y + L.content_h)
        break;
      draw_list_card(&fc, i, x, y, w, h);
    }
  }
  pd_unclip(&fc);
  draw_legend(&fc);
  draw_notice(&fc);
  if (optionsOpen)
    draw_options(&fc);
  if (infoOpen)
    draw_info(&fc);
  if (deleteOpen)
    draw_delete(&fc);
  if (backupOpen)
    draw_backup(&fc);
  if (sortOpen)
    draw_sort(&fc);
  if (settingsOpen)
    draw_settings(&fc);
  dirty = false;
}

/* ---- overlays ---- */
static int overlay_row(int i, int total, int *x, int *y, int *w, int *h) {
  layout();
  int pw = 360 * ui, ph = 44 * ui + total * 38 * ui;
  int px = (W - pw) / 2, py = (H - ph) / 2;
  *x = px;
  *y = py;
  *w = pw;
  *h = ph;
  return i;
}
static void draw_overlay_base(struct pd_canvas *c, const char *title, const char *const *rows, const char *const *values,
                              int n, int selected, int *rowY) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      blend(c, x, y, 0x000000, 120);
  int x, y, w, h;
  overlay_row(0, n, &x, &y, &w, &h);
  glass_panel(c, x, y, w, h, 16 * ui, p->border, p->panel, false);
  text_draw(c, x + 18 * ui, y + 16 * ui, title, 1, 12 * ui, p->text, p->shadow, 0);
  int ry = y + 46 * ui;
  for (int i = 0; i < n; i++) {
    if (i == selected)
      round_fill(c, x + 12 * ui, ry, w - 24 * ui, 32 * ui, 8 * ui, p->selected_fill, 255);
    text_draw(c, x + 24 * ui, ry + 8 * ui, rows[i], 0, 9 * ui, p->text, p->shadow, 0);
    if (values && values[i])
      text_draw(c, x + w - 24 * ui, ry + 8 * ui, values[i], 0, 9 * ui, p->accent, p->shadow, 2);
    ry += 38 * ui;
  }
  if (rowY)
    *rowY = y + 46 * ui;
}
static void build_menu(void) {
  menuN = 0;
  const struct library_native_game *g = library_native_at(sel);
  if (!g)
    return;
  menu[menuN++] = (struct MenuEntry){g->favorite ? "UNFAVORITE" : "FAVORITE", MA_FAVORITE, true};
  menu[menuN++] = (struct MenuEntry){"INFO", MA_INFO, true};
  menu[menuN++] = (struct MenuEntry){"RENAME", MA_RENAME, true};
  menu[menuN++] = (struct MenuEntry){"RESTORE BACKUP", MA_RESTORE, true};
  menu[menuN++] = (struct MenuEntry){"HIDE", MA_HIDE, true};
  menu[menuN++] = (struct MenuEntry){"DELETE", MA_DELETE, true};
}
static void options_layout(int *px, int *py, int *pw, int *ph, int *cols, int *rows, int *itemW, int *itemH) {
  layout();
  int rowH = 26 * ui;
  int oneH = menuN * rowH + 16 * ui;
  int c = oneH > H - 2 * L.margin ? 2 : 1;
  int r = (menuN + c - 1) / c;
  int iw = 250 * ui;
  int w = c * iw + (c - 1) * 8 * ui + 20 * ui;
  int h = r * rowH + 16 * ui;
  *px = (W - w) / 2;
  *py = (H - h) / 2;
  *pw = w;
  *ph = h;
  *cols = c;
  *rows = r;
  *itemW = iw;
  *itemH = rowH;
}
static void menu_icon(struct pd_canvas *c, int action, int cx, int cy, int s, uint32_t col) {
  switch (action) {
  case MA_FAVORITE: icon_star(c, cx, cy, s, col); break;
  case MA_INFO:
    stroke_circle(c, cx, cy, s / 2 - ui, 2 * ui, col, 255);
    fill_circle(c, cx, cy - s / 5, ui + 1, col, 255);
    line(c, cx, cy, cx, cy + s / 4, 2 * ui, col, 255);
    break;
  case MA_RENAME:
    line(c, cx - s / 3, cy + s / 3, cx + s / 3, cy - s / 3, 2 * ui, col, 255);
    fill_tri(c, cx + s / 3, cy - s / 3, cx + s / 2, cy - s / 2, cx + s / 4, cy - s / 6, col, 255);
    break;
  case MA_RESTORE: icon_clock(c, cx, cy, s, col); break;
  case MA_HIDE:
    stroke_circle(c, cx, cy, s / 3, 2 * ui, col, 255);
    fill_circle(c, cx, cy, ui + 1, col, 255);
    line(c, cx - s / 2, cy - s / 2, cx + s / 2, cy + s / 2, 2 * ui, col, 255);
    break;
  case MA_DELETE:
    round_stroke(c, cx - s / 3, cy - s / 3, 2 * s / 3, 2 * s / 3, 2 * ui, 2 * ui, col, 255);
    line(c, cx - s / 4, cy - s / 3, cx - s / 4, cy + s / 3, 2 * ui, col, 255);
    line(c, cx + s / 4, cy - s / 3, cx + s / 4, cy + s / 3, 2 * ui, col, 255);
    break;
  default: break;
  }
}
static void draw_options(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  const struct library_native_game *g = library_native_at(sel);
  if (!g)
    return;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      blend(c, x, y, 0x000000, 120);
  build_menu();
  if (optionsSel >= menuN)
    optionsSel = menuN ? menuN - 1 : 0;
  if (optionsSel < 0)
    optionsSel = 0;
  int px, py, pw, ph, cols, rows, itemW, itemH;
  options_layout(&px, &py, &pw, &ph, &cols, &rows, &itemW, &itemH);
  glass_panel(c, px, py, pw, ph, 14 * ui, p->border, p->panel, false);
  int half = (menuN + 1) / 2;
  for (int i = 0; i < menuN; i++) {
    int col = i < half ? 0 : 1, row = i < half ? i : i - half;
    if (cols == 1)
      col = 0, row = i;
    int x = px + 10 * ui + col * (itemW + 8 * ui);
    int y = py + 8 * ui + row * itemH;
    if (i == optionsSel)
      round_fill(c, x, y, itemW, itemH - 2 * ui, 8 * ui, p->selected_fill, 255);
    uint32_t ink = menu[i].enabled ? p->text : p->muted;
    menu_icon(c, menu[i].action, x + 14 * ui, y + itemH / 2 - ui, 10 * ui, ink);
    text_draw(c, x + 30 * ui, y + (itemH - 8 * ui) / 2, menu[i].label, 0, 8 * ui, ink, p->shadow, 0);
  }
}
static void draw_info(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  const struct library_native_game *g = library_native_at(sel);
  if (!g)
    return;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      blend(c, x, y, 0x000000, 120);
  int w = 420 * ui, h = 150 * ui, x = (W - w) / 2, y = (H - h) / 2;
  glass_panel(c, x, y, w, h, 14 * ui, p->border, p->panel, false);
  text_draw(c, x + 18 * ui, y + 14 * ui, "INFO", 1, 11 * ui, p->text, p->shadow, 0);
  text_fit(c, x + 18 * ui, y + 44 * ui, w - 36 * ui, g->title, 1, 12 * ui, p->text, p->shadow);
  text_fit(c, x + 18 * ui, y + 70 * ui, w - 36 * ui, g->path, 0, 7 * ui, p->muted, 0xFFFFFFFFu);
  const char *cat = g->category == 0 ? "GAME BOY" : g->category == 1 ? "GAME BOY COLOR" : g->category == 2 ? "GAME BOY ADVANCE" : g->category == 3 ? "NINTENDO DS" : "HACK";
  char line[160];
  snprintf(line, sizeof line, "%s   %s   %s", cat, g->favorite ? "FAVORITE" : "", g->hasSave ? "SAVE" : "NO SAVE");
  text_draw(c, x + 18 * ui, y + 96 * ui, line, 0, 8 * ui, p->muted, 0xFFFFFFFFu, 0);
  text_draw(c, x + 18 * ui, y + h - 24 * ui, "B / A CLOSE", 0, 7 * ui, p->accent, p->shadow, 0);
}
static void draw_delete(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  const struct library_native_game *g = library_native_at(sel);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      blend(c, x, y, 0x000000, 120);
  int w = 430 * ui, h = 120 * ui, x = (W - w) / 2, y = (H - h) / 2;
  glass_panel(c, x, y, w, h, 14 * ui, p->border, p->panel, false);
  text_draw(c, x + 18 * ui, y + 14 * ui, "DELETE GAME?", 1, 11 * ui, p->danger, p->shadow, 0);
  text_fit(c, x + 18 * ui, y + 40 * ui, w - 36 * ui, g ? g->title : "", 0, 9 * ui, p->text, p->shadow);
  const char *rows[2] = {"DELETE", "CANCEL"};
  for (int i = 0; i < 2; i++) {
    int ry = y + 70 * ui + i * 20 * ui;
    if (i == deleteSel)
      round_fill(c, x + 12 * ui, ry - 2 * ui, w - 24 * ui, 18 * ui, 6 * ui, p->selected_fill, 255);
    text_draw(c, x + 24 * ui, ry, rows[i], 0, 8 * ui, i == 0 ? p->danger : p->text, p->shadow, 0);
  }
}
static void draw_backup(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      blend(c, x, y, 0x000000, 120);
  int entries = backupN > 10 ? 10 : backupN;
  int w = 520 * ui, h = (entries ? entries : 1) * 18 * ui + 56 * ui;
  int x = (W - w) / 2, y = (H - h) / 2;
  glass_panel(c, x, y, w, h, 14 * ui, p->border, p->panel, false);
  text_draw(c, x + 18 * ui, y + 14 * ui, "RESTORE BACKUP", 1, 11 * ui, p->text, p->shadow, 0);
  if (!backupN)
    text_draw(c, x + 18 * ui, y + 44 * ui, "NO BACKUPS YET", 0, 8 * ui, p->muted, p->shadow, 0);
  for (int i = 0; i < entries; i++) {
    int ry = y + 40 * ui + i * 18 * ui;
    if (i == backupSel)
      round_fill(c, x + 12 * ui, ry - 2 * ui, w - 24 * ui, 17 * ui, 5 * ui, p->selected_fill, 255);
    text_fit(c, x + 24 * ui, ry, w - 48 * ui, library_native_backup_name(sel, i), 0, 7 * ui, p->text, p->shadow);
  }
  text_draw(c, x + 18 * ui, y + h - 20 * ui,
            backupConfirm ? "A AGAIN: RESTORE THIS ONE   B CLOSE" : "A RESTORE   B CLOSE", 0, 7 * ui, p->accent,
            p->shadow, 0);
}
static void draw_sort(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      blend(c, x, y, 0x000000, 120);
  int w = 320 * ui, h = 92 * ui, x = (W - w) / 2, y = (H - h) / 2;
  glass_panel(c, x, y, w, h, 14 * ui, p->border, p->panel, false);
  text_draw(c, x + 18 * ui, y + 14 * ui, "SORT BY", 1, 11 * ui, p->text, p->shadow, 0);
  const char *rows[2] = {"NAME", "LAST PLAYED"};
  for (int i = 0; i < 2; i++) {
    int ry = y + 44 * ui + i * 18 * ui;
    if (i == sortSel)
      round_fill(c, x + 12 * ui, ry - 2 * ui, w - 24 * ui, 16 * ui, 5 * ui, p->selected_fill, 255);
    text_draw(c, x + 24 * ui, ry, rows[i], 0, 8 * ui, p->text, p->shadow, 0);
  }
}
static void draw_settings(struct pd_canvas *c) {
  const Palette *p = library_native_dark() ? &DARK : &LIGHT;
  const char *rows[3];
  const char *values[3];
  static char hiddenValue[32];
  int n = 0;
  rows[n] = "THEME";
  values[n] = library_native_dark() ? "DARK" : "LIGHT";
  n++;
  int hidden = library_native_hidden_count();
  if (hidden > 0) {
    snprintf(hiddenValue, sizeof hiddenValue, "%d  SHOW ALL", hidden);
    rows[n] = "HIDDEN GAMES";
    values[n] = hiddenValue;
    n++;
  }
  rows[n] = "CLOSE";
  values[n] = NULL;
  n++;
  if (settingsSel >= n)
    settingsSel = n - 1;
  (void)p;
  draw_overlay_base(c, "LAUNCHER SETTINGS", rows, values, n, settingsSel, NULL);
}

/* ---- input ---- */
static void set_notice(const char *text) {
  snprintf(notice, sizeof notice, "%s", text);
  noticeUntil = SDL_GetTicks() + 2600;
  dirty = true;
}
static void header_action(int i) {
  switch (i) {
  case 0:
    sortOpen = true;
    sortSel = library_native_sort();
    break;
  case 1: {
    char q[64];
    if (keyboard_text("SEARCH GAMES", library_native_search(), q, sizeof q)) {
      library_native_set_search(q);
      sel = 0;
      scroll = 0;
    }
    break;
  }
  case 2:
    library_native_toggle_grid();
    scroll = 0;
    break;
  case 3:
    library_native_refresh();
    set_notice("Rescanning games...");
    break;
  default:
    set_notice("A OPEN   B OPTIONS   Y SETTINGS");
    break;
  }
  dirty = true;
}
static void menu_action(void) {
  if (!menuN)
    return;
  if (optionsSel < 0)
    optionsSel = 0;
  if (optionsSel >= menuN)
    optionsSel = menuN - 1;
  struct MenuEntry it = menu[optionsSel];
  switch (it.action) {
  case MA_FAVORITE:
    library_native_toggle_favorite(sel);
    optionsOpen = false;
    set_notice(library_native_at(sel) && library_native_at(sel)->favorite ? "Added to favorites" : "Removed from favorites");
    break;
  case MA_INFO:
    optionsOpen = false;
    infoOpen = true;
    break;
  case MA_RENAME: {
    const struct library_native_game *g = library_native_at(sel);
    if (!g)
      break;
    char initial[200], out[200];
    snprintf(initial, sizeof initial, "%s", g->file);
    char *dot = strrchr(initial, '.');
    if (dot)
      *dot = 0;
    if (keyboard_text("RENAME GAME", initial, out, sizeof out)) {
      if (!library_native_rename(sel, out))
        set_notice("Rename failed");
      else
        set_notice("Renamed");
      optionsOpen = false;
    }
    break;
  }
  case MA_RESTORE:
    backupN = library_native_backup_count(sel);
    backupSel = 0;
    backupConfirm = false;
    backupOpen = true;
    optionsOpen = false;
    break;
  case MA_HIDE:
    library_native_hide(sel);
    optionsOpen = false;
    set_notice("Game hidden");
    break;
  case MA_DELETE:
    deleteOpen = true;
    deleteSel = 1; // CANCEL
    optionsOpen = false;
    break;
  default:
    optionsOpen = false;
    break;
  }
  dirty = true;
}
static void setting_action(void) {
  int hidden = library_native_hidden_count();
  if (settingsSel == 0) {
    library_native_toggle_dark();
    build_background();
    dirty = true;
  } else if (hidden > 0 && settingsSel == 1) {
    library_native_show_hidden();
    settingsOpen = false;
    set_notice("Hidden games are back");
  } else
    settingsOpen = false;
  dirty = true;
}
void launcher_ui_keys(unsigned down) {
  if (!active || !down)
    return;
  int n = library_native_count();
  sel = library_native_selected();
  if (sel >= n)
    sel = n ? n - 1 : 0;
  if (deleteOpen) {
    if (down & LIB_B) {
      deleteOpen = false;
      dirty = true;
    } else if (down & LIB_UP || down & LIB_DOWN) {
      deleteSel ^= 1;
      dirty = true;
    } else if (down & LIB_A) {
      bool ok = deleteSel == 0 && library_native_delete(sel);
      deleteOpen = false;
      set_notice(ok ? "Game deleted" : "Delete cancelled");
    }
    return;
  }
  if (backupOpen) {
    if (down & LIB_B) {
      backupOpen = false;
      backupConfirm = false;
      dirty = true;
    } else if (down & LIB_UP) {
      if (backupN)
        backupSel = (backupSel + backupN - 1) % backupN;
      backupConfirm = false;
      dirty = true;
    } else if (down & LIB_DOWN) {
      if (backupN)
        backupSel = (backupSel + 1) % backupN;
      backupConfirm = false;
      dirty = true;
    } else if (down & LIB_A) {
      if (backupN && !backupConfirm) {
        backupConfirm = true;
        set_notice("Press A again to restore this backup");
      } else {
        bool ok = backupN > 0 && library_native_restore_backup(sel, backupSel);
        backupOpen = false;
        backupConfirm = false;
        set_notice(ok ? "Save restored" : "No backup restored");
      }
    }
    return;
  }
  if (sortOpen) {
    if (down & LIB_B) {
      sortOpen = false;
      dirty = true;
    } else if (down & LIB_UP || down & LIB_DOWN) {
      sortSel ^= 1;
      dirty = true;
    } else if (down & LIB_A) {
      library_native_set_sort(sortSel);
      sortOpen = false;
      set_notice(sortSel ? "Sorted by last played" : "Sorted by name");
    }
    return;
  }
  if (infoOpen) {
    if (down & (LIB_B | LIB_A)) {
      infoOpen = false;
      dirty = true;
    }
    return;
  }
  if (optionsOpen) {
    build_menu();
    if (optionsSel >= menuN)
      optionsSel = menuN ? menuN - 1 : 0;
    if (down & LIB_B) {
      optionsOpen = false;
      dirty = true;
    } else if (down & LIB_UP) {
      optionsSel = (optionsSel + menuN - 1) % (menuN ? menuN : 1);
      dirty = true;
    } else if (down & LIB_DOWN) {
      optionsSel = (optionsSel + 1) % (menuN ? menuN : 1);
      dirty = true;
    } else if (down & LIB_A)
      menu_action();
    return;
  }
  if (settingsOpen) {
    int rows = 2 + (library_native_hidden_count() > 0 ? 1 : 0);
    if (down & LIB_B) {
      settingsOpen = false;
      dirty = true;
    } else if (down & LIB_UP) {
      settingsSel = (settingsSel + rows - 1) % rows;
      dirty = true;
    } else if (down & LIB_DOWN) {
      settingsSel = (settingsSel + 1) % rows;
      dirty = true;
    } else if (down & LIB_A)
      setting_action();
    return;
  }
  if (down & LIB_Y) {
    settingsOpen = true;
    settingsSel = 0;
    dirty = true;
    return;
  }
  if (focus == 2) {
    if (down & LIB_LEFT) headerSel = (headerSel + 4) % 5, dirty = true;
    else if (down & LIB_RIGHT) headerSel = (headerSel + 1) % 5, dirty = true;
    else if (down & LIB_DOWN) focus = 1, dirty = true;
    else if (down & LIB_B) focus = 0, dirty = true;
    else if (down & LIB_A) header_action(headerSel);
    return;
  }
  if (focus == 1) {
    int v = library_native_view();
    if (down & LIB_LEFT) {
      v = (v + 7) % 8;
      library_native_set_view(v);
      sel = 0, scroll = 0, dirty = true;
    } else if (down & LIB_RIGHT) {
      v = (v + 1) % 8;
      library_native_set_view(v);
      sel = 0, scroll = 0, dirty = true;
    } else if (down & LIB_UP) focus = 2, dirty = true;
    else if (down & LIB_DOWN || down & LIB_A) focus = 0, dirty = true;
    return;
  }
  if (down & LIB_B) {
    if (n) {
      optionsOpen = true;
      optionsSel = 0;
      dirty = true;
    }
    return;
  }
  if (down & LIB_A) {
    if (n)
      library_native_play(sel);
    return;
  }
  bool grid = library_native_grid();
  int cols = grid ? L.cols : 1;
  int next = sel;
  if (down & LIB_LEFT) next = sel - 1;
  else if (down & LIB_RIGHT) next = sel + 1;
  else if (down & LIB_UP) {
    if (sel / cols == 0) {
      focus = 1;
      dirty = true;
      return;
    }
    next = sel - cols;
  } else if (down & LIB_DOWN) {
    next = sel + cols;
    if (next >= n && !grid) {
      next = sel;
    }
  }
  if (next != sel && next >= 0 && next < n) {
    library_native_select(next);
    sel = next;
    dirty = true;
  }
}
void launcher_ui_pointer(int x, int y, bool click, int wheel) {
  if (!active)
    return;
  int n = library_native_count();
  if (wheel) {
    scroll -= wheel;
    if (scroll < 0)
      scroll = 0;
    dirty = true;
    return;
  }
  if (!click)
    return;
  sel = library_native_selected();
  if (deleteOpen) {
    int w = 430 * ui, h = 120 * ui, bx = (W - w) / 2, by = (H - h) / 2;
    for (int i = 0; i < 2; i++) {
      int ry = by + 70 * ui + i * 20 * ui;
      if (x >= bx + 12 * ui && x < bx + w - 12 * ui && y >= ry - 2 * ui && y < ry + 16 * ui) {
        deleteSel = i;
        if (i == 0) {
          bool ok = library_native_delete(sel);
          set_notice(ok ? "Game deleted" : "Delete failed");
        }
        deleteOpen = false;
        return;
      }
    }
    deleteOpen = false;
    return;
  }
  if (backupOpen) {
    int entries = backupN > 10 ? 10 : backupN;
    int w = 520 * ui, h = (entries ? entries : 1) * 18 * ui + 56 * ui;
    int bx = (W - w) / 2, by = (H - h) / 2;
    for (int i = 0; i < entries; i++) {
      int ry = by + 40 * ui + i * 18 * ui;
      if (x >= bx + 12 * ui && x < bx + w - 12 * ui && y >= ry - 2 * ui && y < ry + 16 * ui) {
        if (backupSel != i) {
          backupSel = i;
          backupConfirm = false;
        } else if (!backupConfirm) {
          backupConfirm = true;
          set_notice("Press again to restore this backup");
        } else {
          bool ok = library_native_restore_backup(sel, i);
          backupOpen = false;
          backupConfirm = false;
          set_notice(ok ? "Save restored" : "No backup restored");
        }
        return;
      }
    }
    backupOpen = false;
    return;
  }
  if (sortOpen) {
    int w = 320 * ui, h = 92 * ui, bx = (W - w) / 2, by = (H - h) / 2;
    for (int i = 0; i < 2; i++) {
      int ry = by + 44 * ui + i * 18 * ui;
      if (x >= bx + 12 * ui && x < bx + w - 12 * ui && y >= ry - 2 * ui && y < ry + 16 * ui) {
        sortSel = i;
        library_native_set_sort(sortSel);
        sortOpen = false;
        set_notice(sortSel ? "Sorted by last played" : "Sorted by name");
        return;
      }
    }
    sortOpen = false;
    return;
  }
  if (infoOpen) {
    infoOpen = false;
    dirty = true;
    return;
  }
  if (optionsOpen) {
    build_menu();
    int px, py, pw, ph, cols, rows, itemW, itemH;
    options_layout(&px, &py, &pw, &ph, &cols, &rows, &itemW, &itemH);
    if (x < px || x >= px + pw || y < py || y >= py + ph) {
      optionsOpen = false;
      dirty = true;
      return;
    }
    int half = (menuN + 1) / 2;
    for (int i = 0; i < menuN; i++) {
      int col = i < half ? 0 : 1, row = i < half ? i : i - half;
      if (cols == 1)
        col = 0, row = i;
      int ix = px + 10 * ui + col * (itemW + 8 * ui);
      int iy = py + 8 * ui + row * itemH;
      if (x >= ix && x < ix + itemW && y >= iy && y < iy + itemH - 2 * ui) {
        optionsSel = i;
        menu_action();
        return;
      }
    }
    return;
  }
  if (settingsOpen) {
    int total = 2 + (library_native_hidden_count() > 0 ? 1 : 0);
    int bx, by, bw, bh;
    overlay_row(0, total, &bx, &by, &bw, &bh);
    int ry = by + 46 * ui;
    for (int i = 0; i < total; i++) {
      if (x >= bx + 12 * ui && x < bx + bw - 12 * ui && y >= ry && y < ry + 32 * ui) {
        settingsSel = i;
        setting_action();
        return;
      }
      ry += 38 * ui;
    }
    return;
  }
  for (int i = 0; i < 5; i++) {
    int bx, by, bw, bh;
    header_rect(i, &bx, &by, &bw, &bh);
    if (x >= bx && x < bx + bw && y >= by && y < by + bh) {
      header_action(i);
      return;
    }
  }
  for (int v = 0; v < 8; v++) {
    int bx, bw;
    pill_rect(v, &bx, &bw);
    if (x >= bx && x < bx + bw && y >= L.pills_y && y < L.pills_y + L.pill_h) {
      library_native_set_view(v);
      focus = 0;
      sel = 0;
      scroll = 0;
      dirty = true;
      return;
    }
  }
  int first = scroll * (library_native_grid() ? L.cols : 1);
  for (int i = first; i < n; i++) {
    int bx, by, bw, bh;
    card_rect(i, &bx, &by, &bw, &bh);
    if (y < L.content_y || y >= L.content_y + L.content_h)
      break;
    if (x >= bx && x < bx + bw && y >= by && y < by + bh) {
      library_native_select(i);
      sel = i;
      dirty = true;
      if (x >= bx + bw - 40 * ui) {
        optionsOpen = true;
        optionsSel = 0;
      }
      return;
    }
  }
}
void launcher_ui_hold(int x, int y, bool held) {
  if (!active)
    return;
  if (optionsOpen || settingsOpen || infoOpen || deleteOpen || backupOpen || sortOpen) {
    touchWasDown = false;
    touchLong = false;
    return;
  }
  if (held) {
    if (!touchWasDown) {
      touchWasDown = true;
      touchAt = SDL_GetTicks();
      touchCard = card_at(x, y);
      touchLong = false;
    } else if (!touchLong && touchCard >= 0 && SDL_GetTicks() - touchAt >= 400) {
      sel = touchCard;
      library_native_select(sel);
      optionsOpen = true;
      optionsSel = 0;
      touchLong = true;
      dirty = true;
    }
  } else if (touchWasDown) {
    touchWasDown = false;
    if (!touchLong && touchCard >= 0) {
      sel = touchCard;
      library_native_select(sel);
      library_native_play(sel);
    }
    touchLong = false;
    touchCard = -1;
  }
}

/* ---- lifecycle ---- */
void launcher_ui_invalidate(void) { dirty = true; }
bool launcher_ui_active(void) { return active; }
void launcher_ui_resize(int width, int height) {
  if (width <= 0 || height <= 0)
    return;
  W = width;
  H = height;
  ui = H / 360;
  if (ui < 1)
    ui = 1;
  free(frame);
  frame = malloc((size_t)W * H * 4);
  frameW = W;
  frameH = H;
  build_background();
  dirty = true;
}
bool launcher_ui_init(int width, int height) {
  if (active)
    return true;
  if (R_FAILED(romfsInit()))
    fprintf(stderr, "[launcher] romfsInit failed: fonts unavailable\n");
  if (TTF_Init() != 0) {
    fprintf(stderr, "[launcher] TTF_Init: %s\n", TTF_GetError());
    return false;
  }
  fontSmall = TTF_OpenFont("romfs:/PixelSmall.ttf", 16);
  fontTitle = TTF_OpenFont("romfs:/PixelOperator.ttf", 16);
  if (!fontSmall || !fontTitle) {
    fprintf(stderr, "[launcher] fonts: %s\n", TTF_GetError());
    if (fontSmall)
      TTF_CloseFont(fontSmall);
    if (fontTitle)
      TTF_CloseFont(fontTitle);
    fontSmall = fontTitle = NULL;
    TTF_Quit();
    return false;
  }
  active = true;
  launcher_ui_resize(width, height);
  atexit(launcher_ui_shutdown);
  fprintf(stderr, "[launcher] native UI %dx%d, ui=%d, fonts ok\n", W, H, ui);
  return true;
}
void launcher_ui_shutdown(void) {
  if (!active)
    return;
  active = false;
  for (int i = 0; i < TC_MAX; i++)
    if (tc[i].surf) {
      SDL_FreeSurface(tc[i].surf);
      tc[i].surf = NULL;
    }
  if (fontSmall)
    TTF_CloseFont(fontSmall);
  if (fontTitle)
    TTF_CloseFont(fontTitle);
  fontSmall = fontTitle = NULL;
  TTF_Quit();
  free(bg);
  free(bgBlur);
  free(frame);
  bg = bgBlur = frame = NULL;
  romfsExit();
}
void launcher_ui_draw(struct pd_canvas *c) {
  if (!active || !c)
    return;
  if (c->w != W || c->h != H)
    launcher_ui_resize(c->w, c->h);
  int n = library_native_count();
  int s = library_native_selected();
  if (s != sel) {
    sel = s;
    dirty = true;
  }
  bool dark = library_native_dark();
  if (dark != lastDark) {
    lastDark = dark;
    build_background();
    dirty = true;
  }
  int view = library_native_view();
  if (view != lastView) {
    lastView = view;
    dirty = true;
  }
  bool grid = library_native_grid();
  if (grid != lastGrid) {
    lastGrid = grid;
    scroll = 0;
    dirty = true;
  }
  if (n != lastCount) {
    lastCount = n;
    dirty = true;
  }
  for (int i = 0; i < n && i < MAX_GAMES_UI; i++) {
    const struct library_native_game *g = library_native_at(i);
    const void *cover = g ? g->cover : NULL;
    if (cover != lastCovers[i]) {
      lastCovers[i] = cover;
      dirty = true;
    }
  }
  if (dirty)
    render_frame();
  if (frame && c->px)
    memcpy(c->px, frame, (size_t)W * H * 4);
}
