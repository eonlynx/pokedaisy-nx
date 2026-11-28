#ifndef POKEDAISY_INPUT_H
#define POKEDAISY_INPUT_H

#include <stdbool.h>

/* One frame's normalized native-UI input. The host fills it from SDL and HID;
 * the active screen reads it once and claims it. */
struct ui_event {
  int x, y;
  int dx, dy;
  int wheel;
  bool down;
  bool clicked;
  bool released;
  unsigned held, pressed;
  bool consumed;
};

void ui_input_begin(int x, int y, bool down, bool clicked, int wheel, unsigned held, unsigned pressed);
const struct ui_event *ui_input_get(void);
void ui_input_claim(void);
bool ui_input_claimed(void);

#endif
