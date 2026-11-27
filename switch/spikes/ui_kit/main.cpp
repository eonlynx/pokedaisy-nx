/*
 * PokeDaisy UI Kit - Spike 1 (Phase 0)
 *
 * A deliberately isolated NRO. It does not touch linux/main.c or the real port.
 *
 * Goals:
 *   - a real native window: 1280x720 handheld / 1920x1080 dock;
 *   - CPU boost through clkrst (1785 MHz), restored on exit;
 *   - native touch through libnx hidInitializeTouchScreen();
 *   - TTF text from PokeDaisy's own fonts (PixelOperator / PixelSmall / Atkinson);
 *   - a cached Glass panel (background pattern blurred once, not every frame);
 *   - on-screen UI/frame timings and touch coordinates.
 */

#include <switch.h>

#include <SDL.h>
#include <SDL_ttf.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#if defined(__SWITCH__)
#define PD_LOG(...)                         \
  do {                                      \
    std::fprintf(stderr, __VA_ARGS__);      \
    std::fflush(stderr);                    \
  } while (0)
#else
#define PD_LOG(...) std::fprintf(stderr, __VA_ARGS__)
#endif

namespace {

constexpr u32 kBoostHz = 1785000000;
constexpr int kDesignHeight = 720;

SDL_Window *gWindow = nullptr;
SDL_Renderer *gRenderer = nullptr;
int gOutW = 1280;
int gOutH = 720;
float gScale = 1.0f;
bool gVsync = false;
bool gRunning = true;
bool gNeedsRebuild = false;

bool gClockReady = false;
bool gBoosted = false;
u32 gCpuBefore = 1020000000;
u32 gCpuNow = 1020000000;
AppletHookCookie gClockHook;
int gLastOperationMode = -1;

bool gTouchDown = false;
bool gHidTouchSeen = false;
int gTouchX = 0;
int gTouchY = 0;
const char *gTouchSource = "none";

struct Fonts {
  TTF_Font *pixelTitle = nullptr;
  TTF_Font *pixelBody = nullptr;
  TTF_Font *sansTitle = nullptr;
  TTF_Font *sansBody = nullptr;
  TTF_Font *sansSmall = nullptr;
};
Fonts gFonts;

struct Label {
  SDL_Texture *tex = nullptr;
  int w = 0;
  int h = 0;
};

Label gTitle, gSubtitle, gPixelSample, gSansSample, gHint;
Label gOutLabel, gCpuLabel, gTouchLabel, gFrameLabel, gUiLabel, gGlassLabel;
std::string gLastOut, gLastCpu, gLastTouch, gLastFrame, gLastUi, gLastGlass;

SDL_Texture *gBackground = nullptr;
SDL_Texture *gGlass = nullptr;
SDL_Rect gGlassRect = {0, 0, 0, 0};
double gGlassMs = 0.0;

double gUiMs = 0.0;
double gFrameMs = 0.0;
double gFps = 0.0;
int gFrameCount = 0;

const SDL_Color kText = {245, 248, 252, 255};
const SDL_Color kMuted = {176, 188, 205, 255};
const SDL_Color kAccent = {255, 215, 94, 255};
const SDL_Color kGood = {126, 222, 162, 255};

// ---------------------------------------------------------------------------------------------------------
// CPU clock: copied from the mkxp-z Switch port pattern (clkrst, 8.0+), re-applied when focus returns.
// ---------------------------------------------------------------------------------------------------------

u32 cpu_clock_hz(void) {
  if (!gClockReady)
    return 0;
  ClkrstSession session;
  u32 hz = 0;
  if (R_SUCCEEDED(clkrstOpenSession(&session, PcvModuleId_CpuBus, 3))) {
    clkrstGetClockRate(&session, &hz);
    clkrstCloseSession(&session);
  }
  return hz;
}

bool set_cpu_clock(u32 hz) {
  if (!gClockReady)
    return false;
  ClkrstSession session;
  if (R_FAILED(clkrstOpenSession(&session, PcvModuleId_CpuBus, 3)))
    return false;
  const Result rc = clkrstSetClockRate(&session, hz);
  clkrstCloseSession(&session);
  return R_SUCCEEDED(rc);
}

void clock_hook(AppletHookType hook, void *) {
  if (hook == AppletHookType_OnExitRequest)
    return;
  if (appletGetFocusState() == AppletFocusState_InFocus)
    set_cpu_clock(kBoostHz);
  else
    set_cpu_clock(gCpuBefore);
}

void boost_cpu(void) {
  if (!hosversionAtLeast(8, 0, 0)) {
    PD_LOG("[clock] clkrst needs firmware 8.0 or newer; leaving the stock clock\n");
    return;
  }
  gClockReady = R_SUCCEEDED(clkrstInitialize());
  if (!gClockReady) {
    PD_LOG("[clock] clkrstInitialize failed; leaving the stock clock\n");
    return;
  }
  gCpuBefore = cpu_clock_hz();
  if (!gCpuBefore)
    gCpuBefore = 1020000000;
  gBoosted = set_cpu_clock(kBoostHz);
  if (gBoosted)
    appletHook(&gClockHook, clock_hook, nullptr);
  gCpuNow = cpu_clock_hz();
  PD_LOG("[clock] CPU %u MHz -> %u MHz (%s)\n", gCpuBefore / 1000000, gCpuNow / 1000000,
         gBoosted ? "boost" : "FAILED");
}

void restore_cpu(void) {
  if (gBoosted) {
    appletUnhook(&gClockHook);
    set_cpu_clock(gCpuBefore);
  }
  if (gClockReady) {
    clkrstExit();
    gClockReady = false;
  }
}

// ---------------------------------------------------------------------------------------------------------
// Native touch (libnx). SDL2's Switch backend can synthesize mouse/finger events, but this spike asks the
// HID touchscreen directly so the result does not depend on SDL's input translation.
// ---------------------------------------------------------------------------------------------------------

void touch_init(void) {
  hidInitializeTouchScreen();
  PD_LOG("[touch] hidInitializeTouchScreen done\n");
}

void touch_poll(void) {
  HidTouchScreenState state = {};
  const s32 count = hidGetTouchScreenStates(&state, 1);
  if (count > 0 && state.count > 0) {
    const int x = static_cast<int>(state.touches[0].x);
    const int y = static_cast<int>(state.touches[0].y);
    if (!gTouchDown)
      PD_LOG("[touch] down %d,%d (HID)\n", x, y);
    gHidTouchSeen = true;
    gTouchDown = true;
    gTouchSource = "HID";
    gTouchX = x;
    gTouchY = y;
  } else if (gTouchDown && !strcmp(gTouchSource, "HID")) {
    PD_LOG("[touch] up (HID)\n");
    gTouchDown = false;
    gTouchSource = "none";
  }
}

// ---------------------------------------------------------------------------------------------------------
// TTF and labels
// ---------------------------------------------------------------------------------------------------------

TTF_Font *open_font(const char *path, int size) {
  TTF_Font *font = TTF_OpenFont(path, std::max(8, size));
  if (!font)
    PD_LOG("[font] cannot open %s at %d px: %s\n", path, size, TTF_GetError());
  return font;
}

void close_fonts(void) {
  TTF_Font **all[] = {&gFonts.pixelTitle, &gFonts.pixelBody, &gFonts.sansTitle, &gFonts.sansBody, &gFonts.sansSmall};
  for (TTF_Font **font : all) {
    if (*font)
      TTF_CloseFont(*font);
    *font = nullptr;
  }
}

bool load_fonts(void) {
  close_fonts();
  const auto px = [](float base) { return static_cast<int>(std::lround(base * gScale)); };
  gFonts.pixelTitle = open_font("romfs:/PixelOperator.ttf", px(34));
  gFonts.pixelBody = open_font("romfs:/PixelSmall.ttf", px(20));
  if (!gFonts.pixelBody)
    gFonts.pixelBody = open_font("romfs:/PixelOperator.ttf", px(20));
  gFonts.sansTitle = open_font("romfs:/AtkinsonHyperlegible-Bold.ttf", px(26));
  gFonts.sansBody = open_font("romfs:/AtkinsonHyperlegible-Regular.ttf", px(18));
  gFonts.sansSmall = open_font("romfs:/AtkinsonHyperlegible-Regular.ttf", px(14));
  // Distinct fallbacks: close_fonts() must never close the same TTF_Font twice.
  if (!gFonts.sansBody)
    gFonts.sansBody = open_font("romfs:/PixelOperator.ttf", px(18));
  if (!gFonts.sansSmall)
    gFonts.sansSmall = open_font("romfs:/PixelOperator.ttf", px(14));
  return gFonts.pixelTitle && gFonts.pixelBody && gFonts.sansBody;
}

Label make_label(const std::string &text, TTF_Font *font, SDL_Color color) {
  Label label;
  if (!font || text.empty())
    return label;
  SDL_Surface *surface = TTF_RenderUTF8_Blended(font, text.c_str(), color);
  if (!surface)
    return label;
  label.tex = SDL_CreateTextureFromSurface(gRenderer, surface);
  label.w = surface->w;
  label.h = surface->h;
  SDL_FreeSurface(surface);
  if (label.tex)
    SDL_SetTextureBlendMode(label.tex, SDL_BLENDMODE_BLEND);
  return label;
}

void free_label(Label &label) {
  if (label.tex)
    SDL_DestroyTexture(label.tex);
  label = {};
}

void draw_label(const Label &label, int x, int y) {
  if (!label.tex)
    return;
  SDL_Rect dst = {x, y, label.w, label.h};
  SDL_RenderCopy(gRenderer, label.tex, nullptr, &dst);
}

void set_label(Label &label, std::string &last, const std::string &text, TTF_Font *font, SDL_Color color) {
  if (text == last && label.tex)
    return;
  free_label(label);
  label = make_label(text, font, color);
  last = text;
}

void free_all_labels(void) {
  Label *labels[] = {&gTitle, &gSubtitle, &gPixelSample, &gSansSample, &gHint, &gOutLabel, &gCpuLabel,
                     &gTouchLabel, &gFrameLabel, &gUiLabel, &gGlassLabel};
  for (Label *label : labels)
    free_label(*label);
  gLastOut.clear();
  gLastCpu.clear();
  gLastTouch.clear();
  gLastFrame.clear();
  gLastUi.clear();
  gLastGlass.clear();
}

// ---------------------------------------------------------------------------------------------------------
// Cached Glass: a deterministic colour field, blurred once when the output size changes.
// The real port will use the FullDex Glass/Canvas code; this spike proves the native-size + cached blur path.
// ---------------------------------------------------------------------------------------------------------

uint32_t pattern_pixel(int x, int y, int w, int h) {
  const float u = static_cast<float>(x) / static_cast<float>(std::max(1, w));
  const float v = static_cast<float>(y) / static_cast<float>(std::max(1, h));
  float r = 22.0f + 52.0f * (0.5f + 0.5f * std::sin(6.2831853f * (u * 2.0f + v * 0.7f)));
  float g = 30.0f + 76.0f * (0.5f + 0.5f * std::sin(6.2831853f * (u * 1.3f + v * 1.8f + 0.35f)));
  float b = 45.0f + 95.0f * (0.5f + 0.5f * std::sin(6.2831853f * (u * 0.8f + v * 2.4f + 0.70f)));

  const auto blob = [&](float cx, float cy, float radius, float br, float bg, float bb) {
    const float dx = u - cx;
    const float dy = v - cy;
    const float d2 = dx * dx + dy * dy;
    const float k = std::max(0.0f, 1.0f - std::sqrt(d2) / radius);
    const float kk = k * k;
    r += br * kk;
    g += bg * kk;
    b += bb * kk;
  };
  blob(0.18f, 0.22f, 0.35f, 110.0f, 40.0f, 20.0f);
  blob(0.82f, 0.28f, 0.30f, 25.0f, 110.0f, 70.0f);
  blob(0.68f, 0.82f, 0.38f, 30.0f, 40.0f, 130.0f);
  blob(0.30f, 0.78f, 0.25f, 120.0f, 90.0f, 20.0f);

  const int cell = std::max(16, h / 36);
  if (((x / cell) + (y / cell)) & 1) {
    r += 8.0f;
    g += 8.0f;
    b += 10.0f;
  }

  const auto c = [](float value) { return static_cast<uint32_t>(std::clamp(value, 0.0f, 255.0f)); };
  return 0xFF000000u | (c(r) << 16) | (c(g) << 8) | c(b);
}

void box_blur(std::vector<uint32_t> &image, int w, int h, int radius) {
  if (radius <= 0 || w <= 0 || h <= 0)
    return;
  std::vector<uint32_t> tmp(image.size());

  for (int y = 0; y < h; ++y) {
    long sr = 0, sg = 0, sb = 0;
    int n = 0;
    for (int k = -radius; k <= radius; ++k) {
      const int x = std::clamp(k, 0, w - 1);
      const uint32_t p = image[static_cast<size_t>(y) * w + x];
      sr += (p >> 16) & 255;
      sg += (p >> 8) & 255;
      sb += p & 255;
      ++n;
    }
    for (int x = 0; x < w; ++x) {
      tmp[static_cast<size_t>(y) * w + x] =
          0xFF000000u | (static_cast<uint32_t>(sr / n) << 16) | (static_cast<uint32_t>(sg / n) << 8) |
          static_cast<uint32_t>(sb / n);
      const int add = std::clamp(x + radius + 1, 0, w - 1);
      const int sub = std::clamp(x - radius, 0, w - 1);
      const uint32_t pa = image[static_cast<size_t>(y) * w + add];
      const uint32_t ps = image[static_cast<size_t>(y) * w + sub];
      sr += static_cast<long>((pa >> 16) & 255) - static_cast<long>((ps >> 16) & 255);
      sg += static_cast<long>((pa >> 8) & 255) - static_cast<long>((ps >> 8) & 255);
      sb += static_cast<long>(pa & 255) - static_cast<long>(ps & 255);
    }
  }

  for (int x = 0; x < w; ++x) {
    long sr = 0, sg = 0, sb = 0;
    int n = 0;
    for (int k = -radius; k <= radius; ++k) {
      const int y = std::clamp(k, 0, h - 1);
      const uint32_t p = tmp[static_cast<size_t>(y) * w + x];
      sr += (p >> 16) & 255;
      sg += (p >> 8) & 255;
      sb += p & 255;
      ++n;
    }
    for (int y = 0; y < h; ++y) {
      image[static_cast<size_t>(y) * w + x] =
          0xFF000000u | (static_cast<uint32_t>(sr / n) << 16) | (static_cast<uint32_t>(sg / n) << 8) |
          static_cast<uint32_t>(sb / n);
      const int add = std::clamp(y + radius + 1, 0, h - 1);
      const int sub = std::clamp(y - radius, 0, h - 1);
      const uint32_t pa = tmp[static_cast<size_t>(add) * w + x];
      const uint32_t ps = tmp[static_cast<size_t>(sub) * w + x];
      sr += static_cast<long>((pa >> 16) & 255) - static_cast<long>((ps >> 16) & 255);
      sg += static_cast<long>((pa >> 8) & 255) - static_cast<long>((ps >> 8) & 255);
      sb += static_cast<long>(pa & 255) - static_cast<long>(ps & 255);
    }
  }
}

SDL_Texture *texture_from_pixels(std::vector<uint32_t> &pixels, int w, int h) {
  if (w <= 0 || h <= 0 || pixels.size() != static_cast<size_t>(w) * h)
    return nullptr;
  SDL_Surface *surface = SDL_CreateRGBSurfaceFrom(pixels.data(), w, h, 32, w * 4, 0x00FF0000u, 0x0000FF00u,
                                                  0x000000FFu, 0xFF000000u);
  if (!surface)
    return nullptr;
  SDL_Texture *texture = SDL_CreateTextureFromSurface(gRenderer, surface);
  SDL_FreeSurface(surface);
  return texture;
}

SDL_Texture *make_background(int w, int h) {
  std::vector<uint32_t> pixels(static_cast<size_t>(w) * h);
  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x)
      pixels[static_cast<size_t>(y) * w + x] = pattern_pixel(x, y, w, h);
  SDL_Texture *texture = texture_from_pixels(pixels, w, h);
  if (texture)
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_NONE);
  return texture;
}

SDL_Texture *make_glass(const SDL_Rect &rect, double *build_ms) {
  const int w = rect.w;
  const int h = rect.h;
  if (w <= 0 || h <= 0)
    return nullptr;

  const uint64_t start = SDL_GetPerformanceCounter();
  std::vector<uint32_t> pixels(static_cast<size_t>(w) * h);
  for (int y = 0; y < h; ++y)
    for (int x = 0; x < w; ++x)
      pixels[static_cast<size_t>(y) * w + x] = pattern_pixel(rect.x + x, rect.y + y, gOutW, gOutH);

  const int radius = std::max(2, static_cast<int>(gOutH / 180));
  for (int pass = 0; pass < 3; ++pass)
    box_blur(pixels, w, h, radius);

  for (uint32_t &p : pixels) {
    const uint32_t r = (p >> 16) & 255;
    const uint32_t g = (p >> 8) & 255;
    const uint32_t b = p & 255;
    p = 0xE8000000u | (((r * 7 + 255) / 8) << 16) | (((g * 7 + 255) / 8) << 8) | ((b * 7 + 255) / 8);
  }

  SDL_Texture *texture = texture_from_pixels(pixels, w, h);
  if (texture)
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
  if (build_ms)
    *build_ms = (SDL_GetPerformanceCounter() - start) * 1000.0 / SDL_GetPerformanceFrequency();
  return texture;
}

// ---------------------------------------------------------------------------------------------------------
// Layout, labels and rendering
// ---------------------------------------------------------------------------------------------------------

void rebuild_ui(void) {
  free_all_labels();
  close_fonts();
  if (gBackground)
    SDL_DestroyTexture(gBackground);
  if (gGlass)
    SDL_DestroyTexture(gGlass);
  gBackground = nullptr;
  gGlass = nullptr;
  gGlassRect = {};

  int ow = 1280, oh = 720;
  SDL_GetRendererOutputSize(gRenderer, &ow, &oh);
  if (ow <= 0 || oh <= 0) {
    ow = 1280;
    oh = 720;
  }
  gOutW = ow;
  gOutH = oh;
  gScale = static_cast<float>(gOutH) / kDesignHeight;

  load_fonts();

  gGlassRect.w = static_cast<int>(gOutW * 0.84f);
  gGlassRect.h = static_cast<int>(gOutH * 0.72f);
  gGlassRect.x = (gOutW - gGlassRect.w) / 2;
  gGlassRect.y = (gOutH - gGlassRect.h) / 2;

  gBackground = make_background(gOutW, gOutH);
  gGlass = make_glass(gGlassRect, &gGlassMs);

  gTitle = make_label("PokeDaisy UI Kit", gFonts.pixelTitle, kText);
  gSubtitle = make_label("Spike 1: native output, TTF, touch, clkrst, cached glass", gFonts.sansBody, kMuted);
  gPixelSample = make_label("PixelOperator / PixelSmall: PARTY  BAG  MAP  DEX  GUIDE", gFonts.pixelBody, kAccent);
  gSansSample = make_label("Atkinson: Companion, settings, launcher, save states", gFonts.sansBody, kText);
  gHint = make_label("Handheld: touch the panel. Dock: no touchscreen. + quits.", gFonts.sansSmall, kMuted);

  gNeedsRebuild = false;
  PD_LOG("[video] output %dx%d, scale %.2f, glass %.1f ms\n", gOutW, gOutH, gScale, gGlassMs);
}

void update_dynamic_labels(bool force) {
  static uint32_t last_update = 0;
  const uint32_t now = SDL_GetTicks();
  if (!force && now - last_update < 80)
    return;
  last_update = now;

  char buffer[256];
  const int operation = static_cast<int>(appletGetOperationMode());
  const char *mode = operation == AppletOperationMode_Console ? "DOCK" : "HANDHELD";

  std::snprintf(buffer, sizeof buffer, "OUTPUT  %dx%d  %s", gOutW, gOutH, mode);
  set_label(gOutLabel, gLastOut, buffer, gFonts.pixelBody, kGood);

  if (gBoosted)
    std::snprintf(buffer, sizeof buffer, "CPU  %u MHz  (stock %u)", gCpuNow / 1000000, gCpuBefore / 1000000);
  else
    std::snprintf(buffer, sizeof buffer, "CPU  boost unavailable  (%u MHz)", gCpuNow / 1000000);
  set_label(gCpuLabel, gLastCpu, buffer, gFonts.pixelBody, gBoosted ? kGood : kAccent);

  if (gTouchDown)
    std::snprintf(buffer, sizeof buffer, "TOUCH  %d,%d  (%s)", gTouchX, gTouchY, gTouchSource);
  else
    std::snprintf(buffer, sizeof buffer, "TOUCH  none");
  set_label(gTouchLabel, gLastTouch, buffer, gFonts.pixelBody, gTouchDown ? kAccent : kMuted);

  std::snprintf(buffer, sizeof buffer, "FRAME  %.2f ms  %.1f fps", gFrameMs, gFps);
  set_label(gFrameLabel, gLastFrame, buffer, gFonts.pixelBody, kText);

  std::snprintf(buffer, sizeof buffer, "UI  %.2f ms", gUiMs);
  set_label(gUiLabel, gLastUi, buffer, gFonts.pixelBody, kText);

  std::snprintf(buffer, sizeof buffer, "GLASS  cached %.1f ms", gGlassMs);
  set_label(gGlassLabel, gLastGlass, buffer, gFonts.pixelBody, kMuted);
}

void draw_circle(int cx, int cy, int radius) {
  constexpr int kSegments = 48;
  float px = static_cast<float>(cx + radius);
  float py = static_cast<float>(cy);
  for (int i = 1; i <= kSegments; ++i) {
    const float angle = 6.2831853f * static_cast<float>(i) / kSegments;
    const float x = cx + std::cos(angle) * radius;
    const float y = cy + std::sin(angle) * radius;
    SDL_RenderDrawLine(gRenderer, static_cast<int>(px), static_cast<int>(py), static_cast<int>(x), static_cast<int>(y));
    px = x;
    py = y;
  }
}

void draw_frame(void) {
  SDL_SetRenderDrawColor(gRenderer, 8, 10, 16, 255);
  SDL_RenderClear(gRenderer);

  if (gBackground) {
    SDL_Rect dst = {0, 0, gOutW, gOutH};
    SDL_RenderCopy(gRenderer, gBackground, nullptr, &dst);
  }

  if (gGlass) {
    SDL_RenderCopy(gRenderer, gGlass, nullptr, &gGlassRect);
  } else {
    SDL_SetRenderDrawColor(gRenderer, 20, 28, 42, 230);
    SDL_RenderFillRect(gRenderer, &gGlassRect);
  }

  SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 90);
  SDL_RenderDrawRect(gRenderer, &gGlassRect);
  SDL_Rect inner = {gGlassRect.x + 2, gGlassRect.y + 2, gGlassRect.w - 4, gGlassRect.h - 4};
  SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 28);
  SDL_RenderDrawRect(gRenderer, &inner);

  SDL_Rect header = {gGlassRect.x, gGlassRect.y, gGlassRect.w, static_cast<int>(66 * gScale)};
  SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 18);
  SDL_RenderFillRect(gRenderer, &header);

  const int pad = static_cast<int>(34 * gScale);
  const int x = gGlassRect.x + pad;
  int y = gGlassRect.y + static_cast<int>(24 * gScale);

  draw_label(gTitle, x, y);
  y += gTitle.h + static_cast<int>(4 * gScale);
  draw_label(gSubtitle, x, y);
  y += gSubtitle.h + static_cast<int>(14 * gScale);

  SDL_SetRenderDrawColor(gRenderer, 255, 255, 255, 60);
  SDL_RenderDrawLine(gRenderer, x, y, gGlassRect.x + gGlassRect.w - pad, y);
  y += static_cast<int>(16 * gScale);

  const Label *metrics[] = {&gOutLabel, &gCpuLabel, &gTouchLabel, &gFrameLabel, &gUiLabel, &gGlassLabel};
  for (const Label *label : metrics) {
    draw_label(*label, x, y);
    y += std::max(label->h, static_cast<int>(22 * gScale)) + static_cast<int>(4 * gScale);
  }

  y += static_cast<int>(12 * gScale);
  draw_label(gPixelSample, x, y);
  y += gPixelSample.h + static_cast<int>(8 * gScale);
  draw_label(gSansSample, x, y);

  draw_label(gHint, x, gGlassRect.y + gGlassRect.h - pad - gHint.h);

  if (gTouchDown) {
    const int tx = gTouchX * gOutW / 1280;
    const int ty = gTouchY * gOutH / 720;
    SDL_SetRenderDrawColor(gRenderer, 255, 215, 94, 255);
    draw_circle(tx, ty, static_cast<int>(18 * gScale));
    SDL_RenderDrawLine(gRenderer, tx - static_cast<int>(26 * gScale), ty, tx + static_cast<int>(26 * gScale), ty);
    SDL_RenderDrawLine(gRenderer, tx, ty - static_cast<int>(26 * gScale), tx, ty + static_cast<int>(26 * gScale));
  }
}

void poll_events(void) {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    switch (event.type) {
    case SDL_QUIT:
      gRunning = false;
      break;
    case SDL_KEYDOWN:
      if (event.key.keysym.sym == SDLK_ESCAPE || event.key.keysym.sym == SDLK_q)
        gRunning = false;
      break;
    case SDL_CONTROLLERBUTTONDOWN:
      if (event.cbutton.button == SDL_CONTROLLER_BUTTON_START)
        gRunning = false;
      break;
    case SDL_FINGERDOWN:
    case SDL_FINGERMOTION:
      // Fallback only if libnx HID never reported a touch: SDL's Switch backend can own touch too, and seeing which
      // source works is part of this spike. The on-screen label names HID or SDL.
      if (!gHidTouchSeen) {
        const int x = static_cast<int>(event.tfinger.x * gOutW);
        const int y = static_cast<int>(event.tfinger.y * gOutH);
        if (!gTouchDown)
          PD_LOG("[touch] down %d,%d (SDL)\n", x, y);
        gTouchDown = true;
        gTouchSource = "SDL";
        gTouchX = x;
        gTouchY = y;
      }
      break;
    case SDL_FINGERUP:
      if (!gHidTouchSeen && gTouchDown) {
        PD_LOG("[touch] up (SDL)\n");
        gTouchDown = false;
        gTouchSource = "none";
      }
      break;
    case SDL_WINDOWEVENT:
      if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED || event.window.event == SDL_WINDOWEVENT_RESIZED)
        gNeedsRebuild = true;
      break;
    default:
      break;
    }
  }
}

void update_timings(uint64_t frame_start, uint64_t render_start, uint64_t render_end, uint64_t frame_end) {
  const double frequency = static_cast<double>(SDL_GetPerformanceFrequency());
  if (frequency <= 0.0)
    return;
  const double ui = (render_end - render_start) * 1000.0 / frequency;
  const double frame = (frame_end - frame_start) * 1000.0 / frequency;
  gUiMs = gUiMs == 0.0 ? ui : (gUiMs * 0.85 + ui * 0.15);
  gFrameMs = gFrameMs == 0.0 ? frame : (gFrameMs * 0.85 + frame * 0.15);
  gFps = gFrameMs > 0.0 ? 1000.0 / gFrameMs : 0.0;
}

} // namespace

int main(int argc, char **argv) {
  (void)argc;
  (void)argv;

  if (R_FAILED(romfsInit())) {
    PD_LOG("[init] romfsInit failed; fonts are not available\n");
    return 1;
  }

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) {
    PD_LOG("[init] SDL_Init: %s\n", SDL_GetError());
    romfsExit();
    return 1;
  }

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1");

  SDL_DisplayMode desktop = {};
  SDL_DisplayMode current = {};
  SDL_GetDesktopDisplayMode(0, &desktop);
  SDL_GetCurrentDisplayMode(0, &current);
  // The operation mode is the authoritative handheld/dock answer; the desktop mode is logged as a second check.
  gLastOperationMode = static_cast<int>(appletGetOperationMode());
  const bool docked = gLastOperationMode == AppletOperationMode_Console;
  const int expected_w = docked ? 1920 : 1280;
  const int expected_h = docked ? 1080 : 720;
  const int window_w = expected_w;
  const int window_h = expected_h;

  gWindow = SDL_CreateWindow("PokeDaisy UI Kit - Spike 1", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, window_w,
                             window_h, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!gWindow) {
    PD_LOG("[init] SDL_CreateWindow: %s\n", SDL_GetError());
    SDL_Quit();
    romfsExit();
    return 1;
  }

  gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
  gVsync = gRenderer != nullptr;
  if (!gRenderer)
    gRenderer = SDL_CreateRenderer(gWindow, -1, SDL_RENDERER_ACCELERATED);
  if (!gRenderer)
    gRenderer = SDL_CreateRenderer(gWindow, -1, 0);
  if (!gRenderer) {
    PD_LOG("[init] SDL_CreateRenderer: %s\n", SDL_GetError());
    SDL_DestroyWindow(gWindow);
    SDL_Quit();
    romfsExit();
    return 1;
  }

  SDL_SetRenderDrawBlendMode(gRenderer, SDL_BLENDMODE_BLEND);
  SDL_RendererInfo info = {};
  if (SDL_GetRendererInfo(gRenderer, &info) == 0)
    PD_LOG("[video] renderer %s, vsync %s\n", info.name ? info.name : "?", gVsync ? "on" : "off");
  PD_LOG("[video] operation %s, desktop %dx%d, current %dx%d, window %dx%d\n",
         docked ? "DOCK" : "HANDHELD", desktop.w, desktop.h, current.w, current.h, window_w, window_h);

  if (TTF_Init() != 0) {
    PD_LOG("[init] TTF_Init: %s\n", TTF_GetError());
    SDL_DestroyRenderer(gRenderer);
    SDL_DestroyWindow(gWindow);
    SDL_Quit();
    romfsExit();
    return 1;
  }

  boost_cpu();
  touch_init();
  SDL_ShowCursor(SDL_DISABLE);
  rebuild_ui();
  update_dynamic_labels(true);

  uint64_t last_start = SDL_GetPerformanceCounter();
  while (gRunning) {
    const uint64_t frame_start = SDL_GetPerformanceCounter();
    const double frame_gap_ms = (frame_start - last_start) * 1000.0 / SDL_GetPerformanceFrequency();
    last_start = frame_start;

    poll_events();
    touch_poll();
    if (++gFrameCount % 30 == 0) {
      gCpuNow = cpu_clock_hz();
      const int operation = static_cast<int>(appletGetOperationMode());
      if (operation != gLastOperationMode) {
        gLastOperationMode = operation;
        const bool now_docked = operation == AppletOperationMode_Console;
        PD_LOG("[video] operation changed to %s; rebuilding UI\n", now_docked ? "DOCK" : "HANDHELD");
        SDL_SetWindowSize(gWindow, now_docked ? 1920 : 1280, now_docked ? 1080 : 720);
        gNeedsRebuild = true;
      }
    }
    if (gNeedsRebuild)
      rebuild_ui();
    update_dynamic_labels(false);

    const uint64_t render_start = SDL_GetPerformanceCounter();
    draw_frame();
    const uint64_t render_end = SDL_GetPerformanceCounter();
    SDL_RenderPresent(gRenderer);
    const uint64_t frame_end = SDL_GetPerformanceCounter();

    update_timings(frame_start, render_start, render_end, frame_end);
    update_dynamic_labels(false);

    if (gFrameCount % 120 == 0)
      PD_LOG("[perf] ui %.2f ms, frame %.2f ms, %.1f fps, gap %.2f ms\n", gUiMs, gFrameMs, gFps, frame_gap_ms);

    if (!gVsync) {
      const double frame_ms = (SDL_GetPerformanceCounter() - frame_start) * 1000.0 / SDL_GetPerformanceFrequency();
      if (frame_ms < 16.6)
        SDL_Delay(static_cast<Uint32>(16.6 - frame_ms));
    }
  }

  restore_cpu();
  free_all_labels();
  close_fonts();
  if (gBackground)
    SDL_DestroyTexture(gBackground);
  if (gGlass)
    SDL_DestroyTexture(gGlass);
  TTF_Quit();
  SDL_DestroyRenderer(gRenderer);
  SDL_DestroyWindow(gWindow);
  SDL_Quit();
  romfsExit();
  return 0;
}
