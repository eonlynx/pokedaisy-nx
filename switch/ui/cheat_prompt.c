#include "cheat_prompt.h"

#include <string.h>

#ifdef __SWITCH__
#include <switch.h>
#endif

bool cheat_prompt_text(const char *guide, const char *initial, char *out, size_t outLen) {
  if (!out || outLen < 2)
    return false;
  out[0] = 0;
#ifdef __SWITCH__
  SwkbdConfig kbd;
  if (R_FAILED(swkbdCreate(&kbd, 0)))
    return false;
  swkbdConfigMakePresetDefault(&kbd);
  swkbdConfigSetType(&kbd, SwkbdType_Normal);
  swkbdConfigSetGuideText(&kbd, guide ? guide : "CHEAT");
  if (initial && *initial)
    swkbdConfigSetInitialText(&kbd, initial);
  swkbdConfigSetStringLenMax(&kbd, (u32) (outLen - 1));
  Result rc = swkbdShow(&kbd, out, outLen);
  swkbdClose(&kbd);
  return R_SUCCEEDED(rc) && out[0] != 0;
#else
  (void) guide;
  (void) initial;
  return false;
#endif
}
