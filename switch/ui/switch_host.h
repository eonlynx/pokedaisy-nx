#ifndef POKEDAISY_SWITCH_HOST_H
#define POKEDAISY_SWITCH_HOST_H

#include <stdbool.h>

/* The Switch frontend's own playback settings, shared with the native
 * Companion's SETTINGS tab (host.ini on the SD card). */
int switch_host_ff_speed(void); // 0 = MAX, else 2..8
void switch_host_set_ff_speed(int v);
bool switch_host_rewind(void);
void switch_host_set_rewind(bool on);
bool switch_host_lcd(void);
void switch_host_set_lcd(bool on);
int switch_host_volume(void); // 0..100
void switch_host_set_volume(int v);
bool switch_host_muted(void);
void switch_host_set_muted(bool on);

#endif
