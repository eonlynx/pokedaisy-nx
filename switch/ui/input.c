#include "input.h"

static struct ui_event ev;
static int lastX = -1, lastY = -1;
static bool lastDown;

void ui_input_begin(int x, int y, bool down, bool clicked, int wheel, unsigned held, unsigned pressed) {
  ev.x = x;
  ev.y = y;
  ev.dx = lastX >= 0 ? x - lastX : 0;
  ev.dy = lastY >= 0 ? y - lastY : 0;
  ev.wheel = wheel;
  ev.down = down;
  ev.clicked = clicked;
  ev.released = lastDown && !down;
  ev.held = held;
  ev.pressed = pressed;
  ev.consumed = false;
  lastX = x;
  lastY = y;
  lastDown = down;
}

const struct ui_event *ui_input_get(void) { return &ev; }
void ui_input_claim(void) { ev.consumed = true; }
bool ui_input_claimed(void) { return ev.consumed; }
