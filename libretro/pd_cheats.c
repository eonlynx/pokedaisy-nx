#include "pd_cheats.h"
#include "pk_cheats.h"

#include <mgba/core/core.h>
#include <mgba/internal/gba/gba.h>
#include <mgba/internal/gba/memory.h>

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

#define CHEAT_MAX 128
#define BUILTIN_COUNT 15

struct pd_cheat {
  char name[PD_CHEAT_NAME];
  char code[PD_CHEAT_CODE];
  char directive[24];
  bool enabled;
};

static struct pd_cheat cheats[CHEAT_MAX];
static int cheatCount;
static char storeDir[1024];
static char message[128];
static uint32_t storeCrc;
static bool isGba, master, hasCore, standalone;
static struct mCore *attached;

/* ---- the built-ins (fulldex/frontend/gba_cheats.h, in C over mGBA's bus) ---- */
enum { B_WALLS, B_MONEY, B_CANDY, B_MASTER, B_SHINY, B_CATCH, B_HP, B_PP, B_EXP, B_NOWILD, B_EGGS, B_BADGES,
       B_TMS, B_DEX, B_FLY };
static const char *const builtinName[BUILTIN_COUNT] = {
    "WALK THROUGH WALLS", "MAX MONEY", "99 RARE CANDIES", "99 MASTER BALLS", "WILD SHINY ENCOUNTERS",
    "ALWAYS CATCH POKEMON", "INFINITE HP IN BATTLE", "INFINITE PP", "DOUBLE EXP", "NO WILD ENCOUNTERS",
    "FAST EGG HATCH", "ALL BADGES", "ALL TMS AND HMS", "COMPLETE POKEDEX", "FLY ANYWHERE"};
static const char *const builtinNote[BUILTIN_COUNT] = {
    "HOLD B WHILE YOU WALK. NOT ONTO WATER OR OFF THE MAP.", "999999, KEPT THERE WHILE ON.",
    "IN THE ITEMS POCKET, KEPT AT 99 WHILE ON.", "IN THE POKE BALLS POCKET, KEPT AT 99 WHILE ON.",
    "EVERY WILD POKEMON IS SHINY (NOT UNOWN).", "ANY BALL CATCHES ANY WILD POKEMON.",
    "YOUR POKEMON KEEP FULL HP IN BATTLE.", "YOUR MOVES NEVER LOSE PP IN BATTLE.", "TWICE THE EXP FROM EVERY BATTLE.",
    "NONE WHEN WALKING OR SURFING. FISHING STILL WORKS.", "EGGS IN YOUR PARTY HATCH ON THE NEXT STEP.",
    "ALL 8. THEY STAY AFTER YOU TURN IT OFF.", "99 OF EVERY TM AND ALL 8 HMS (AND THE TM CASE), KEPT WHILE ON.",
    "ALL 386 SEEN AND CAUGHT, NATIONAL DEX ON. STAYS.", "EVERY TOWN AND CITY ON THE FLY MAP. STAYS."};

struct lay {
  uint32_t sb1Ptr, sb2Ptr, party, partyCount, enemyParty, battleMons, battlers, battlerParty, battleType, mainBits;
  uint32_t wildOff;
  uint16_t money, items, balls, tmhm, flags, vars, seen1, seen2, daycareStep;
  uint8_t itemsN, ballsN, tmhmN;
  uint16_t keyItems, keyItemsN, tmCase;
  uint16_t key, dexMagic;
  uint8_t dexMagicValue;
  uint16_t natDexVar, natDexValue, natDexFlag;
  uint16_t badge1, flyFirst, flyLast;
  uint16_t collisionFirst, ballOff, expBneOff, expMulOff;
};

static const struct lay layEmerald = {
    0x03005d8c, 0x03005d90, 0x020244ec, 0x020244e9, 0x02024744, 0x02024084, 0x0202406c, 0x0202406e,
    0x02022fec, 0x030022c0 + 0x439, 0x02038c00,
    0x490, 0x560, 0x650, 0x690, 0x1270, 0x139C, 0x988, 0x3B24, 0x3030 + 0x11C,
    30, 16, 64,
    0x5D8, 30, 0,
    0xAC, 0x18 + 2, 0xDA,
    0x4046, 0x0302, 0x860 + 0x36,
    0x860 + 0x7, 0x860 + 0xF, 0x860 + 0x1E,
    0xb510, 0x266, 0x350, 0x356};

static const struct lay layFRLG = {
    0x03005008, 0x0300500c, 0x02024284, 0x02024029, 0x0202402c, 0x02023be4, 0x02023bcc, 0x02023bce,
    0x02022b4c, 0x030030f0 + 0x439, 0x020386dc,
    0x290, 0x310, 0x430, 0x464, 0xEE0, 0x1000, 0x5F8, 0x3A18, 0x2F80 + 0x11A,
    42, 13, 58,
    0x3B8, 30, 364,
    0xF20, 0x18 + 3, 0xB9,
    0x404E, 0x6258, 0x800 + 0x40,
    0x800 + 0x20, 0x800 + 0x90, 0x800 + 0xA1,
    0xb5f0, 0x28a, 0x354, 0x35a};

struct version {
  const char *code;
  int rev;
  const char *name;
  bool emerald;
  uint32_t collision, ballThrow, getExp;
};

static const struct version versions[] = {
    {"BPEE", 0, "EMERALD", true, 0x080881b0, 0x08056300, 0x0804a32c},
    {"BPRE", 0, "FIRERED 1.0", false, 0x08058dc4, 0x0802d434, 0x08021a68},
    {"BPRE", 1, "FIRERED 1.1", false, 0x08058dd8, 0x0802d448, 0x08021a7c},
    {"BPGE", 0, "LEAFGREEN 1.0", false, 0x08058dc4, 0x0802d434, 0x08021a68},
    {"BPGE", 1, "LEAFGREEN 1.1", false, 0x08058dd8, 0x0802d448, 0x08021a7c},
    {"PUVV", 0, "ULTRA VIOLET", false, 0x08058dc4, 0x0802d434, 0x08021a68},
};

static const struct version *ver;
static const struct lay *lay;
static bool builtinStarted, has[BUILTIN_COUNT], on[BUILTIN_COUNT], applied[BUILTIN_COUNT], wildSet;
static int lastInBattle = -1, lastHp[4];
static uint32_t lastPid[4];
static int lastPP[4][4];

/* ---- files ---- */
static void ensure_dir(const char *path) {
  char tmp[1200];
  snprintf(tmp, sizeof tmp, "%s", path);
  for (char *p = tmp + 1; *p; p++)
    if (*p == '/' || *p == '\\') {
      char c = *p;
      *p = 0;
      mkdir(tmp, 0777);
      *p = c;
    }
  mkdir(tmp, 0777);
}

static bool read_file(const char *path, char **out) {
  *out = NULL;
  FILE *f = fopen(path, "rb");
  if (!f) return false;
  fseek(f, 0, SEEK_END);
  long n = ftell(f);
  fseek(f, 0, SEEK_SET);
  if (n < 0 || n > 1024 * 1024) { fclose(f); return false; }
  char *buf = malloc((size_t) n + 1);
  if (!buf) { fclose(f); return false; }
  size_t got = fread(buf, 1, (size_t) n, f);
  fclose(f);
  buf[got] = 0;
  *out = buf;
  return true;
}

static void trim(char *s) {
  char *p = s;
  while (*p && isspace((unsigned char) *p)) p++;
  if (p != s) memmove(s, p, strlen(p) + 1);
  size_t n = strlen(s);
  while (n && isspace((unsigned char) s[n - 1])) s[--n] = 0;
}

static void cheat_path(char *out, size_t n, const char *ext) {
  snprintf(out, n, "%s/cheats/%08x%s", storeDir, storeCrc, ext);
}

static void load_master(void) {
  char path[1300];
  snprintf(path, sizeof path, "%s/cheats/master.ini", storeDir);
  char *text = NULL;
  if (read_file(path, &text)) {
    master = strstr(text, "on=1") != NULL;
    free(text);
  }
}

static void save_master(void) {
  char path[1300], tmp[1350];
  snprintf(path, sizeof path, "%s/cheats/master.ini", storeDir);
  snprintf(tmp, sizeof tmp, "%s.tmp", path);
  ensure_dir(path);
  FILE *f = fopen(tmp, "w");
  if (!f) return;
  fprintf(f, "on=%d\n", master ? 1 : 0);
  fclose(f);
  remove(path);
  rename(tmp, path);
}

static void load_custom(void) {
  cheatCount = 0;
  char path[1300];
  cheat_path(path, sizeof path, ".cheats");
  char *text = NULL;
  if (!read_file(path, &text)) return;
  int cur = -1;
  bool nextDisabled = false;
  char directive[24] = "";
  char *p = text;
  while (p && *p) {
    char *line = p;
    char *nl = strpbrk(p, "\r\n");
    if (nl) {
      *nl = 0;
      p = nl + 1;
      while (*p == '\r' || *p == '\n') p++;
    } else {
      p = NULL;
    }
    trim(line);
    if (!*line) continue;
    if (line[0] == '#') {
      cur = -1;
      if (cheatCount < CHEAT_MAX) {
        cur = cheatCount++;
        snprintf(cheats[cur].name, sizeof cheats[cur].name, "%s", line + 1);
        trim(cheats[cur].name);
        if (!cheats[cur].name[0]) snprintf(cheats[cur].name, sizeof cheats[cur].name, "CHEAT");
        cheats[cur].code[0] = 0;
        snprintf(cheats[cur].directive, sizeof cheats[cur].directive, "%s", directive);
        cheats[cur].enabled = !nextDisabled;
        nextDisabled = false;
      }
    } else if (line[0] == '!') {
      const char *d = line + 1;
      trim((char *) d);
      if (!strcmp(d, "disabled")) nextDisabled = true;
      else if (!strcmp(d, "reset")) directive[0] = 0;
      else if (!strcmp(d, "GSAv1") || !strcmp(d, "GSAv1 raw") || !strcmp(d, "PARv3") || !strcmp(d, "PARv3 raw"))
        snprintf(directive, sizeof directive, "%s", d);
    } else {
      if (cur < 0 && cheatCount < CHEAT_MAX) {
        cur = cheatCount++;
        snprintf(cheats[cur].name, sizeof cheats[cur].name, "CHEAT");
        cheats[cur].code[0] = 0;
        snprintf(cheats[cur].directive, sizeof cheats[cur].directive, "%s", directive);
        cheats[cur].enabled = !nextDisabled;
        nextDisabled = false;
      }
      if (cur >= 0) {
        size_t used = strlen(cheats[cur].code);
        size_t room = sizeof cheats[cur].code - used - 2;
        if (room > 0) {
          if (used) strcat(cheats[cur].code, "\n");
          strncat(cheats[cur].code, line, room);
        }
      }
    }
  }
  free(text);
}

static void save_custom(void) {
  char path[1300], tmp[1350];
  cheat_path(path, sizeof path, ".cheats");
  if (!cheatCount) {
    remove(path);
    return;
  }
  ensure_dir(path);
  snprintf(tmp, sizeof tmp, "%s.tmp", path);
  FILE *f = fopen(tmp, "w");
  if (!f) return;
  for (int i = 0; i < cheatCount; i++) {
    fprintf(f, "!reset\n");
    if (!cheats[i].enabled) fprintf(f, "!disabled\n");
    if (cheats[i].directive[0]) fprintf(f, "!%s\n", cheats[i].directive);
    fprintf(f, "# %s\n%s\n", cheats[i].name, cheats[i].code);
  }
  fclose(f);
  remove(path);
  rename(tmp, path);
}

static void builtin_release(struct mCore *c);
static void load_builtin_on(void) {
  memset(on, 0, sizeof on);
  char path[1300];
  cheat_path(path, sizeof path, "-on.txt");
  char *text = NULL;
  if (!read_file(path, &text)) return;
  char *p = text;
  while (p && *p) {
    char *line = p;
    char *nl = strpbrk(p, "\r\n");
    if (nl) { *nl = 0; p = nl + 1; while (*p == '\r' || *p == '\n') p++; }
    else p = NULL;
    trim(line);
    for (int i = 0; i < BUILTIN_COUNT; i++)
      if (!strcmp(line, builtinName[i])) on[i] = true;
  }
  free(text);
}

static void save_builtin_on(void) {
  char path[1300], tmp[1350];
  cheat_path(path, sizeof path, "-on.txt");
  ensure_dir(path);
  snprintf(tmp, sizeof tmp, "%s.tmp", path);
  FILE *f = fopen(tmp, "w");
  if (!f) return;
  for (int i = 0; i < BUILTIN_COUNT; i++)
    if (on[i]) fprintf(f, "%s\n", builtinName[i]);
  fclose(f);
  remove(path);
  rename(tmp, path);
}

/* ---- custom cheats ---- */
static void build_apply_text(char **out) {
  *out = NULL;
  size_t need = 1;
  for (int i = 0; i < cheatCount; i++)
    if (cheats[i].enabled) need += strlen(cheats[i].name) + strlen(cheats[i].code) + 24;
  char *text = malloc(need ? need : 1);
  if (!text) return;
  text[0] = 0;
  for (int i = 0; i < cheatCount; i++) {
    if (!cheats[i].enabled) continue;
    strcat(text, "!reset\n");
    if (cheats[i].directive[0]) { strcat(text, "!"); strcat(text, cheats[i].directive); strcat(text, "\n"); }
    strcat(text, "# "); strcat(text, cheats[i].name); strcat(text, "\n");
    strcat(text, cheats[i].code); strcat(text, "\n");
  }
  *out = text;
}

void pd_cheats_apply(struct mCore *core) {
  if (!core) return;
  if (!isGba || !master) {
    pk_cheats_clear(core);
    if (!master) builtin_release(core);
    return;
  }
  char *text = NULL;
  build_apply_text(&text);
  pk_cheats_apply(core, text ? text : "", text ? strlen(text) : 0);
  free(text);
}

static bool file_is_gba(const char *path) {
  size_t n = strlen(path);
  return n >= 4 && !strcasecmp(path + n - 4, ".gba");
}

static uint32_t crc32_of_file(const char *path) {
  FILE *f = fopen(path, "rb");
  if (!f) return 0;
  uint32_t c = 0xFFFFFFFFu;
  unsigned char buf[16384];
  size_t n;
  while ((n = fread(buf, 1, sizeof buf, f)) > 0)
    for (size_t i = 0; i < n; i++) {
      c ^= buf[i];
      for (int k = 0; k < 8; k++) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
  fclose(f);
  return ~c;
}

static bool read_at(FILE *f, uint32_t gbaAddr, void *out, int len) {
  uint32_t off = gbaAddr - 0x08000000u;
  if (fseek(f, (long) off, SEEK_SET)) return false;
  return (int) fread(out, 1, (size_t) len, f) == len;
}

static void standalone_has(const char *path) {
  memset(has, 0, sizeof has);
  FILE *f = fopen(path, "rb");
  if (!f) return;
  char code[5] = {0};
  if (!read_at(f, 0x080000AC, code, 4)) { fclose(f); return; }
  int rev = 0;
  unsigned char r = 0;
  if (!read_at(f, 0x080000BC, &r, 1)) { fclose(f); return; }
  rev = r;
  const struct version *v = NULL;
  for (size_t i = 0; i < sizeof versions / sizeof versions[0]; i++)
    if (!strcmp(code, versions[i].code) && rev == versions[i].rev) v = &versions[i];
  if (!v) { fclose(f); return; }
  const struct lay *l = v->emerald ? &layEmerald : &layFRLG;
  uint16_t a = 0, b = 0;
  has[B_WALLS] = read_at(f, v->collision, &a, 2) && read_at(f, v->collision + 2, &b, 2) &&
                 a == l->collisionFirst && b == 0x1c02;
  has[B_CATCH] = read_at(f, v->ballThrow + l->ballOff, &a, 2) && a == 0xd92f;
  has[B_EXP] = read_at(f, v->getExp + l->expBneOff, &a, 2) && a == 0xd107 &&
               read_at(f, v->getExp + l->expMulOff, &b, 2) && b == 0x2096;
  for (int i = 0; i < BUILTIN_COUNT; i++)
    if (i != B_WALLS && i != B_CATCH && i != B_EXP) has[i] = true;
  fclose(f);
}

/* ---- built-in engine: bus over mGBA ---- */
static uint8_t r8(struct mCore *c, uint32_t a) { return (uint8_t) c->busRead8(c, a); }
static uint16_t r16(struct mCore *c, uint32_t a) { return (uint16_t) c->busRead16(c, a); }
static uint32_t r32(struct mCore *c, uint32_t a) { return c->busRead32(c, a); }
static void w8(struct mCore *c, uint32_t a, uint8_t v) { c->busWrite8(c, a, v); }
static void w16(struct mCore *c, uint32_t a, uint16_t v) { c->busWrite16(c, a, v); }
static void w32(struct mCore *c, uint32_t a, uint32_t v) { c->busWrite32(c, a, v); }

static void w16rom(struct mCore *c, uint32_t a, uint16_t v) {
  int16_t old = 0;
  GBAPatch16(((struct GBA *) c->board)->cpu, a, (int16_t) v, &old);
}

static uint32_t get32(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t) p[3] << 24; }
static uint16_t get16(const uint8_t *p) { return (uint16_t) (p[0] | p[1] << 8); }
static void put32(uint8_t *p, uint32_t v) { p[0] = (uint8_t) v; p[1] = (uint8_t) (v >> 8); p[2] = (uint8_t) (v >> 16); p[3] = (uint8_t) (v >> 24); }
static void put16(uint8_t *p, uint16_t v) { p[0] = (uint8_t) v; p[1] = (uint8_t) (v >> 8); }

static const uint8_t orderTable[24][4] = {
    {0,1,2,3},{0,1,3,2},{0,2,1,3},{0,2,3,1},{0,3,1,2},{0,3,2,1},
    {1,0,2,3},{1,0,3,2},{1,2,0,3},{1,2,3,0},{1,3,0,2},{1,3,2,0},
    {2,0,1,3},{2,0,3,1},{2,1,0,3},{2,1,3,0},{2,3,0,1},{2,3,1,0},
    {3,0,1,2},{3,0,2,1},{3,1,0,2},{3,1,2,0},{3,2,0,1},{3,2,1,0}};

struct mon {
  uint32_t addr, pid, otid;
  uint8_t raw[80], sec[48];
};

static bool mon_load(struct mCore *c, struct mon *m, uint32_t a) {
  m->addr = a;
  for (int i = 0; i < 20; i++) put32(m->raw + 4 * i, r32(c, a + 4u * (uint32_t) i));
  m->pid = get32(m->raw);
  m->otid = get32(m->raw + 4);
  uint32_t key = m->pid ^ m->otid;
  for (int i = 0; i < 12; i++) put32(m->sec + 4 * i, get32(m->raw + 32 + 4 * i) ^ key);
  if (!(m->raw[19] & 2) || (m->raw[19] & 1)) return false;
  uint16_t sum = 0;
  for (int i = 0; i < 24; i++) sum = (uint16_t) (sum + get16(m->sec + 2 * i));
  return sum == get16(m->raw + 28);
}
static uint8_t *mon_part(struct mon *m, int type) {
  const uint8_t *o = orderTable[m->pid % 24];
  for (int i = 0; i < 4; i++) if (o[i] == type) return m->sec + 12 * i;
  return m->sec;
}
static uint16_t mon_species(struct mon *m) { return get16(mon_part(m, 0)); }
static bool mon_egg(struct mon *m) { return (get32(mon_part(m, 3) + 4) >> 30) & 1; }
static void mon_store(struct mCore *c, struct mon *m) {
  uint16_t sum = 0;
  for (int i = 0; i < 24; i++) sum = (uint16_t) (sum + get16(m->sec + 2 * i));
  put16(m->raw + 28, sum);
  put32(m->raw, m->pid);
  uint32_t key = m->pid ^ m->otid;
  for (int i = 0; i < 12; i++) put32(m->raw + 32 + 4 * i, get32(m->sec + 4 * i) ^ key);
  for (int i = 0; i < 20; i++) {
    uint32_t v = get32(m->raw + 4 * i);
    if (r32(c, m->addr + 4u * (uint32_t) i) != v) w32(c, m->addr + 4u * (uint32_t) i, v);
  }
}
static bool mon_shiny(struct mon *m) {
  uint16_t sp = mon_species(m);
  if (!sp || sp == 201) return false;
  uint32_t tsv = (m->otid >> 16) ^ (m->otid & 0xFFFF);
  if (((m->pid >> 16) ^ (m->pid & 0xFFFF) ^ tsv) < 8) return false;
  for (uint32_t hiByte = 0; hiByte < 256; hiByte++)
    for (uint32_t s = 0; s < 8; s++) {
      uint32_t lo = (m->pid & 0xFF) | hiByte << 8;
      uint32_t hi = (tsv ^ lo ^ s) & 0xFFFF;
      uint32_t np = hi << 16 | lo;
      if (np % 25 != m->pid % 25) continue;
      uint8_t parts[4][12];
      const uint8_t *oo = orderTable[m->pid % 24];
      for (int i = 0; i < 4; i++) memcpy(parts[oo[i]], m->sec + 12 * i, 12);
      const uint8_t *no = orderTable[np % 24];
      for (int i = 0; i < 4; i++) memcpy(m->sec + 12 * i, parts[no[i]], 12);
      m->pid = np;
      return true;
    }
  return false;
}

static bool in_ewram(uint32_t a, uint32_t size) { return a >= 0x02000000 && a + size <= 0x02040000; }
static void set_bit(struct mCore *c, uint32_t a, uint8_t bit) {
  uint8_t v = r8(c, a);
  if (!(v & bit)) w8(c, a, (uint8_t) (v | bit));
}
static void set_flag(struct mCore *c, uint32_t sb1, int flag) { set_bit(c, sb1 + lay->flags + (uint32_t) flag / 8, (uint8_t) (1 << (flag & 7))); }
static int get_flag(struct mCore *c, uint32_t sb1, int flag) { return (r8(c, sb1 + lay->flags + (uint32_t) flag / 8) >> (flag & 7)) & 1; }

static void keep_item(struct mCore *c, uint32_t pocket, int n, uint16_t item, uint16_t qty, uint16_t key) {
  int empty = -1;
  for (int i = 0; i < n; i++) {
    uint16_t id = r16(c, pocket + 4u * (uint32_t) i);
    if (id == item) {
      if ((uint16_t) (r16(c, pocket + 4u * (uint32_t) i + 2) ^ key) != qty)
        w16(c, pocket + 4u * (uint32_t) i + 2, (uint16_t) (qty ^ key));
      return;
    }
    if (!id && empty < 0) empty = i;
  }
  if (empty < 0) return;
  w16(c, pocket + 4u * (uint32_t) empty, item);
  w16(c, pocket + 4u * (uint32_t) empty + 2, (uint16_t) (qty ^ key));
}

static void eggs(struct mCore *c, uint32_t sb1) {
  bool any = false;
  int count = r8(c, lay->partyCount);
  for (int i = 0; i < count && i < 6; i++) {
    struct mon m;
    if (!mon_load(c, &m, lay->party + 100u * (uint32_t) i) || !mon_egg(&m)) continue;
    any = true;
    if (mon_part(&m, 0)[9] != 0) {
      mon_part(&m, 0)[9] = 0;
      mon_store(c, &m);
    }
  }
  if (any && r8(c, sb1 + lay->daycareStep) < 254) w8(c, sb1 + lay->daycareStep, 254);
}

static void battle(struct mCore *c) {
  int battlers = r8(c, lay->battlers);
  for (int bt = 0; bt < battlers && bt < 4; bt += 2) {
    uint32_t m = lay->battleMons + 0x58u * (uint32_t) bt;
    uint32_t pid = r32(c, m + 0x48);
    int idx = r16(c, lay->battlerParty + 2u * (uint32_t) bt);
    uint32_t pm = lay->party + 100u * (uint32_t) idx;
    bool partyOk = idx < 6 && r32(c, pm) == pid;
    if (pid != lastPid[bt]) {
      lastPid[bt] = pid;
      lastHp[bt] = 0;
      for (int i = 0; i < 4; i++) lastPP[bt][i] = -1;
    }
    if (on[B_HP]) {
      uint16_t hp = r16(c, m + 0x28), max = r16(c, m + 0x2C);
      if (max && hp < max && (hp > 0 || lastHp[bt] > 0)) {
        w16(c, m + 0x28, max);
        if (partyOk && r16(c, pm + 86) != max) w16(c, pm + 86, max);
      }
      lastHp[bt] = r16(c, m + 0x28);
    }
    if (on[B_PP]) {
      bool lowered = false;
      for (int i = 0; i < 4; i++) {
        int pp = r8(c, m + 0x24 + (uint32_t) i);
        if (lastPP[bt][i] >= 0 && pp < lastPP[bt][i]) {
          w8(c, m + 0x24 + (uint32_t) i, (uint8_t) lastPP[bt][i]);
          lowered = true;
        } else {
          lastPP[bt][i] = pp;
        }
      }
      struct mon p;
      if (lowered && partyOk && mon_load(c, &p, pm)) {
        bool changed = false;
        uint8_t *at = mon_part(&p, 1);
        for (int i = 0; i < 4; i++)
          if (get16(at + 2 * i) == r16(c, m + 0x0C + 2u * (uint32_t) i) && at[8 + i] != r8(c, m + 0x24 + (uint32_t) i)) {
            at[8 + i] = (uint8_t) r8(c, m + 0x24 + (uint32_t) i);
            changed = true;
          }
        if (changed) mon_store(c, &p);
      }
    }
  }
}

struct change { uint32_t addr; uint16_t from, to; };

static void code_change(struct mCore *c, int id, bool want, const struct change *changes, int n) {
  if (!has[id] || want == applied[id]) return;
  for (int i = 0; i < n; i++) {
    uint16_t now = r16(c, changes[i].addr);
    uint16_t expect = want ? changes[i].from : changes[i].to;
    uint16_t target = want ? changes[i].to : changes[i].from;
    if (now == expect) w16rom(c, changes[i].addr, target);
  }
  applied[id] = want;
}

static void builtin_frame(struct mCore *c, uint32_t keys) {
  if (!ver) return;
  bool any = wildSet;
  for (int i = 0; i < BUILTIN_COUNT; i++) any |= on[i] || applied[i];
  if (!any) return;

  const struct change walls[2] = {{ver->collision, lay->collisionFirst, 0x2000},
                                  {ver->collision + 2, 0x1c02, 0x4770}};
  const struct change catchOne[1] = {{ver->ballThrow + lay->ballOff, 0xd92f, 0x46c0}};
  const struct change expTwo[2] = {{ver->getExp + lay->expBneOff, 0xd107, 0x46c0},
                                   {ver->getExp + lay->expMulOff, 0x2096, 0x20c8}};
  code_change(c, B_WALLS, on[B_WALLS] && (keys & 2u), walls, 2);
  code_change(c, B_CATCH, on[B_CATCH], catchOne, 1);
  code_change(c, B_EXP, on[B_EXP], expTwo, 2);

  if (on[B_NOWILD]) {
    if (r8(c, lay->wildOff) != 1) w8(c, lay->wildOff, 1);
    wildSet = true;
  } else if (wildSet) {
    w8(c, lay->wildOff, 0);
    wildSet = false;
  }

  uint32_t sb1 = r32(c, lay->sb1Ptr), sb2 = r32(c, lay->sb2Ptr);
  bool saveOk = in_ewram(sb1, 0x3D00) && in_ewram(sb2, 0xF30);
  if (saveOk) {
    uint32_t key = r32(c, lay->key);
    if (on[B_MONEY] && (r32(c, sb1 + lay->money) ^ key) != 999999) w32(c, sb1 + lay->money, 999999u ^ key);
    if (on[B_CANDY]) keep_item(c, sb1 + lay->items, lay->itemsN, 68, 99, (uint16_t) key);
    if (on[B_MASTER]) keep_item(c, sb1 + lay->balls, lay->ballsN, 1, 99, (uint16_t) key);
    if (on[B_TMS] && lay->tmCase) keep_item(c, sb1 + lay->keyItems, lay->keyItemsN, lay->tmCase, 1, (uint16_t) key);
    if (on[B_TMS])
      for (int i = 0; i < 58 && i < lay->tmhmN; i++) {
        uint32_t s = sb1 + lay->tmhm + 4u * (uint32_t) i;
        uint16_t id = (uint16_t) (289 + i), q = (uint16_t) ((id >= 339 ? 1 : 99) ^ (uint16_t) key);
        if (r16(c, s) != id) w16(c, s, id);
        if (r16(c, s + 2) != q) w16(c, s + 2, q);
      }
    if (on[B_BADGES])
      for (int i = 0; i < 8; i++) set_flag(c, sb1, lay->badge1 + i);
    if (on[B_FLY])
      for (int f = lay->flyFirst; f <= lay->flyLast; f++) set_flag(c, sb1, f);
    if (on[B_DEX]) {
      for (int i = 0; i < 386; i++) {
        uint32_t o = (uint32_t) i / 8;
        uint8_t bit = (uint8_t) (1 << (i & 7));
        set_bit(c, sb2 + 0x28 + o, bit);
        set_bit(c, sb2 + 0x5C + o, bit);
        set_bit(c, sb1 + lay->seen1 + o, bit);
        set_bit(c, sb1 + lay->seen2 + o, bit);
      }
      if (r8(c, sb2 + lay->dexMagic) != lay->dexMagicValue) w8(c, sb2 + lay->dexMagic, lay->dexMagicValue);
      uint32_t var = sb1 + lay->vars + 2u * (uint32_t) (lay->natDexVar - 0x4000);
      if (r16(c, var) != lay->natDexValue) w16(c, var, lay->natDexValue);
      set_flag(c, sb1, lay->natDexFlag);
    }
    if (on[B_EGGS]) eggs(c, sb1);
  }

  bool inBattle = (r8(c, lay->mainBits) & 2) != 0;
  uint32_t type = r32(c, lay->battleType);
  if (on[B_SHINY] && inBattle && lastInBattle == 0 && !(type & 8u)) {
    for (int i = 0; i < ((type & 1u) ? 2 : 1); i++) {
      struct mon m;
      if (mon_load(c, &m, lay->enemyParty + 100u * (uint32_t) i) && !mon_egg(&m) && mon_shiny(&m)) mon_store(c, &m);
    }
  }
  if (inBattle && lastInBattle == 0) {
    for (int i = 0; i < 4; i++) {
      lastHp[i] = 0;
      lastPid[i] = 0;
      for (int m = 0; m < 4; m++) lastPP[i][m] = -1;
    }
  }
  if (inBattle && (on[B_HP] || on[B_PP])) battle(c);
  lastInBattle = inBattle ? 1 : 0;
}

static void builtin_start(struct mCore *c) {
  ver = NULL;
  lay = NULL;
  builtinStarted = true;
  memset(has, 0, sizeof has);
  memset(applied, 0, sizeof applied);
  wildSet = false;
  lastInBattle = -1;
  char code[5] = {0};
  for (int i = 0; i < 4; i++) code[i] = (char) r8(c, 0x080000ACu + (uint32_t) i);
  int rev = r8(c, 0x080000BC);
  for (size_t i = 0; i < sizeof versions / sizeof versions[0]; i++)
    if (!strcmp(code, versions[i].code) && rev == versions[i].rev) ver = &versions[i];
  if (!ver) return;
  lay = ver->emerald ? &layEmerald : &layFRLG;
  for (int i = 0; i < BUILTIN_COUNT; i++) has[i] = true;
  has[B_WALLS] = r16(c, ver->collision) == lay->collisionFirst && r16(c, ver->collision + 2) == 0x1c02;
  has[B_CATCH] = r16(c, ver->ballThrow + lay->ballOff) == 0xd92f;
  has[B_EXP] = r16(c, ver->getExp + lay->expBneOff) == 0xd107 && r16(c, ver->getExp + lay->expMulOff) == 0x2096;
}

static void builtin_release(struct mCore *c) {
  if (!c || !ver) return;
  const struct change walls[2] = {{ver->collision, lay->collisionFirst, 0x2000},
                                  {ver->collision + 2, 0x1c02, 0x4770}};
  const struct change catchOne[1] = {{ver->ballThrow + lay->ballOff, 0xd92f, 0x46c0}};
  const struct change expTwo[2] = {{ver->getExp + lay->expBneOff, 0xd107, 0x46c0},
                                   {ver->getExp + lay->expMulOff, 0x2096, 0x20c8}};
  code_change(c, B_WALLS, false, walls, 2);
  code_change(c, B_CATCH, false, catchOne, 1);
  code_change(c, B_EXP, false, expTwo, 2);
  if (wildSet) { w8(c, lay->wildOff, 0); wildSet = false; }
  memset(applied, 0, sizeof applied);
}

/* ---- public ---- */
void pd_cheats_none(void) {
  cheatCount = 0;
  storeCrc = 0;
  isGba = false;
  standalone = true;
  ver = NULL;
  lay = NULL;
  builtinStarted = false;
  memset(has, 0, sizeof has);
  memset(on, 0, sizeof on);
  memset(applied, 0, sizeof applied);
  message[0] = 0;
}

void pd_cheats_open(uint32_t crc, const char *dir, bool gba, bool masterDefault) {
  storeCrc = crc;
  snprintf(storeDir, sizeof storeDir, "%s", dir ? dir : ".");
  isGba = gba;
  standalone = false;
  cheatCount = 0;
  message[0] = 0;
  memset(on, 0, sizeof on);
  memset(has, 0, sizeof has);
  memset(applied, 0, sizeof applied);
  ver = NULL;
  lay = NULL;
  builtinStarted = false;
  wildSet = false;
  master = masterDefault;
  if (!crc || !gba) {
    return;
  }
  load_master();
  load_custom();
  load_builtin_on();
}

bool pd_cheats_open_rom(const char *romPath, const char *dir) {
  pd_cheats_none();
  standalone = true;
  if (!romPath || !file_is_gba(romPath) || !dir)
    return false;
  uint32_t crc = crc32_of_file(romPath);
  if (!crc)
    return false;
  pd_cheats_open(crc, dir, true, false);
  standalone = true;
  load_master();
  load_custom();
  load_builtin_on();
  standalone_has(romPath);
  for (int i = 0; i < BUILTIN_COUNT; i++) if (!has[i]) on[i] = false;
  return true;
}

void pd_cheats_attach(struct mCore *core) {
  attached = core;
  hasCore = core != NULL;
  if (core && isGba) {
    if (!builtinStarted) builtin_start(core);
    if (master) pd_cheats_apply(core);
  }
}

void pd_cheats_reset(struct mCore *core) {
  if (core) {
    pk_cheats_clear(core);
    builtin_release(core);
  }
  cheatCount = 0;
  attached = NULL;
  hasCore = false;
  builtinStarted = false;
  ver = NULL;
  lay = NULL;
  memset(has, 0, sizeof has);
  memset(on, 0, sizeof on);
  memset(applied, 0, sizeof applied);
  wildSet = false;
  isGba = false;
  storeCrc = 0;
}

bool pd_cheats_gba(void) { return isGba; }
bool pd_cheats_master(void) { return master; }
const char *pd_cheats_message(void) { return message; }

void pd_cheats_set_master(struct mCore *core, bool enable) {
  master = enable;
  if (isGba && storeCrc) save_master();
  struct mCore *c = core ? core : attached;
  if (c && isGba) {
    if (master)
      pd_cheats_apply(c);
    else {
      pk_cheats_clear(c);
      builtin_release(c);
    }
  }
}

int pd_cheats_count(void) { return cheatCount; }
const char *pd_cheats_name(int i) { return i >= 0 && i < cheatCount ? cheats[i].name : ""; }
const char *pd_cheats_code(int i) { return i >= 0 && i < cheatCount ? cheats[i].code : ""; }
bool pd_cheats_enabled(int i) { return i >= 0 && i < cheatCount && cheats[i].enabled; }

bool pd_cheats_toggle(struct mCore *core, int i) {
  if (i < 0 || i >= cheatCount) return false;
  cheats[i].enabled = !cheats[i].enabled;
  save_custom();
  struct mCore *c = core ? core : attached;
  if (c) pd_cheats_apply(c);
  return true;
}

bool pd_cheats_add(struct mCore *core, const char *name, const char *code, int type) {
  if (!isGba || !storeCrc) {
    snprintf(message, sizeof message, "Start a GBA game first");
    return false;
  }
  if (!code || !*code) {
    snprintf(message, sizeof message, "Type a code first");
    return false;
  }
  if (cheatCount >= CHEAT_MAX) {
    snprintf(message, sizeof message, "The cheat list is full");
    return false;
  }
  struct pd_cheat *c = &cheats[cheatCount];
  snprintf(c->name, sizeof c->name, "%s", name && *name ? name : "CHEAT");
  trim(c->name);
  c->directive[0] = 0;
  if (type == 1) snprintf(c->directive, sizeof c->directive, "GSAv1");
  else if (type == 2) snprintf(c->directive, sizeof c->directive, "PARv3");
  c->code[0] = 0;
  const char *p = code;
  while (*p) {
    char line[PD_CHEAT_CODE];
    size_t n = 0;
    while (*p && *p != '\n' && *p != '\r' && n + 1 < sizeof line) line[n++] = *p++;
    while (*p == '\n' || *p == '\r') p++;
    line[n] = 0;
    trim(line);
    if (!*line) continue;
    for (size_t i = 0; line[i]; i++) line[i] = (char) toupper((unsigned char) line[i]);
    if (c->code[0]) strncat(c->code, "\n", sizeof c->code - strlen(c->code) - 1);
    strncat(c->code, line, sizeof c->code - strlen(c->code) - 1);
  }
  if (!c->code[0]) {
    snprintf(message, sizeof message, "Type a code first");
    return false;
  }
  c->enabled = true;
  cheatCount++;
  save_custom();
  struct mCore *cc = core ? core : attached;
  if (cc) pd_cheats_apply(cc);
  snprintf(message, sizeof message, "Cheat added");
  return true;
}

int pd_cheats_builtin_count(void) { return BUILTIN_COUNT; }
const char *pd_cheats_builtin_name(int i) { return i >= 0 && i < BUILTIN_COUNT ? builtinName[i] : ""; }
const char *pd_cheats_builtin_note(int i) { return i >= 0 && i < BUILTIN_COUNT ? builtinNote[i] : ""; }
bool pd_cheats_builtin_available(int i) { return isGba && i >= 0 && i < BUILTIN_COUNT && has[i]; }
bool pd_cheats_builtin_on(int i) { return pd_cheats_builtin_available(i) && on[i]; }

bool pd_cheats_builtin_toggle(struct mCore *core, int i) {
  if (!pd_cheats_builtin_available(i)) return false;
  on[i] = !on[i];
  save_builtin_on();
  struct mCore *c = core ? core : attached;
  if (!on[i] && c && applied[i] && ver) {
    /* Off at once rather than next frame: the caller may be paused. */
    const struct change walls[2] = {{ver->collision, lay->collisionFirst, 0x2000},
                                    {ver->collision + 2, 0x1c02, 0x4770}};
    const struct change catchOne[1] = {{ver->ballThrow + lay->ballOff, 0xd92f, 0x46c0}};
    const struct change expTwo[2] = {{ver->getExp + lay->expBneOff, 0xd107, 0x46c0},
                                     {ver->getExp + lay->expMulOff, 0x2096, 0x20c8}};
    if (i == B_WALLS) code_change(c, i, false, walls, 2);
    else if (i == B_CATCH) code_change(c, i, false, catchOne, 1);
    else if (i == B_EXP) code_change(c, i, false, expTwo, 2);
  }
  return true;
}

void pd_cheats_frame(struct mCore *core, uint32_t keys) {
  if (!core || !isGba || !master) return;
  if (!builtinStarted) builtin_start(core);
  if (ver) builtin_frame(core, keys);
}
