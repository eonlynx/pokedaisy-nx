/* Per-game cheats for the Switch core: mGBA .cheats files beside the saves,
 * the 15 built-in GBA cheats, and the master switch. GPL-3.0. */
#ifndef POCKET_PD_CHEATS_H
#define POCKET_PD_CHEATS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

struct mCore;

#define PD_CHEAT_NAME 64
#define PD_CHEAT_CODE 640

/* Opens a game's store: <dir>/cheats/<crc>.cheats and <crc>-on.txt.
 * masterDefault is used the first time; master.ini beside them wins after. */
void pd_cheats_open(uint32_t crc, const char *dir, bool gba, bool masterDefault);
/* The launcher: the ROM's CRC and header are read from the file. */
bool pd_cheats_open_rom(const char *romPath, const char *dir);
/* No game selected (the launcher's page says so). */
void pd_cheats_none(void);
void pd_cheats_attach(struct mCore *core);
void pd_cheats_reset(struct mCore *core);

bool pd_cheats_gba(void);
bool pd_cheats_master(void);
void pd_cheats_set_master(struct mCore *core, bool on);
const char *pd_cheats_message(void);

int pd_cheats_count(void);
const char *pd_cheats_name(int i);
const char *pd_cheats_code(int i);
bool pd_cheats_enabled(int i);
bool pd_cheats_toggle(struct mCore *core, int i);
bool pd_cheats_add(struct mCore *core, const char *name, const char *code, int type);
void pd_cheats_apply(struct mCore *core);

int pd_cheats_builtin_count(void);
const char *pd_cheats_builtin_name(int i);
const char *pd_cheats_builtin_note(int i);
bool pd_cheats_builtin_available(int i);
bool pd_cheats_builtin_on(int i);
bool pd_cheats_builtin_toggle(struct mCore *core, int i);

/* After each emulated GBA frame: keys are mGBA's key bits (B = 1 << 1). */
void pd_cheats_frame(struct mCore *core, uint32_t keys);

#endif
