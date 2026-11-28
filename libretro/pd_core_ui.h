#ifndef POKEDAISY_CORE_UI_H
#define POKEDAISY_CORE_UI_H

#include "pd_game.h"
#include "pd_settings.h"
#include "pd_snapshot.h"
#include "pd_ui.h"
#include "quick_menu.h"

#include <stdbool.h>

/* The Switch host's native overlay: the core keeps emulation, snapshots and
 * field actions; the host draws the UI and sends semantic actions back. */
struct pd_ui *pd_core_ui(void);
const struct pd_snapshot *pd_core_snapshot(void);
const struct pd_game *pd_core_game(void);
struct pd_settings *pd_core_settings(void);
const struct pd_host_info *pd_core_host_info(void);

/* The host owns the pointer/quick-menu key: the core does not open its own
 * Quick Menu (L3) while this is on. */
void pd_core_native_pause(bool on);

/* The host owns the picture. The core keeps its gameplay canvas, does not draw
 * its own Companion/Quick Menu, and does not consume their input. */
void pd_core_native_overlay(bool on);
bool pd_core_native_overlay_active(void);

/* Opens the core Companion on a tab (interim for the native SETTINGS/COMPANION
 * rows until 4C replaces it). */
void pd_core_open_companion(int tab);

/* The quick actions built by the core, with their blocked reason. */
int pd_core_quick_items(const struct quick_item **out);
void pd_core_quick_activate(int index);

bool pd_core_state_exists(void);
bool pd_core_state_save(void);
bool pd_core_state_load(void);
bool pd_core_ff_on(void);
bool pd_core_toggle_ff(void);
void pd_core_leave_game(void);
bool pd_core_leave_requested(void);
void pd_core_clear_leave_request(void);

/* Persist and apply the current `pd_settings`, then refresh the core's look. */
void pd_core_settings_apply(void);
/* Back to the defaults, applied. */
void pd_core_settings_reset(void);
/* Swap two party records in the live game (GBA field, outside battle). False = refused. */
bool pd_core_party_swap(int a, int b);
/* Force the next frame to re-read party/battle data. */
void pd_core_refresh_snapshot(void);

#endif
