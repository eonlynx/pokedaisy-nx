#ifndef POKEDAISY_LIBRARY_ANDROID_H
#define POKEDAISY_LIBRARY_ANDROID_H

#include <stdbool.h>

struct pd_canvas;

/* The literal C translation of app/'s LibraryScreen composables, drawn at the
 * Switch's native size. Data and actions come from linux/library.c through
 * library_native_*(). */
bool library_android_init(int width, int height);
void library_android_shutdown(void);
bool library_android_active(void);
void library_android_resize(int width, int height);
/* Draws when something changed; true = the canvas was redrawn. */
bool library_android_draw(struct pd_canvas *c);
/* Puts the last clean launcher frame in [c] (for a host page drawn over it); false = no frame yet. */
bool library_android_clean_frame(struct pd_canvas *c);
void library_android_keys(unsigned down);
void library_android_pointer(int x, int y, bool click, int wheel);
void library_android_drag(int x, int y, int dx, int dy);
void library_android_hold(int x, int y, bool held);
void library_android_invalidate(void);

#endif
