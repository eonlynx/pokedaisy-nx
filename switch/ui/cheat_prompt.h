#ifndef POKEDAISY_CHEAT_PROMPT_H
#define POKEDAISY_CHEAT_PROMPT_H

#include <stdbool.h>
#include <stddef.h>

/* The system keyboard (Swkbd on the Switch), for ADD CODE's CODE and NAME rows. */
bool cheat_prompt_text(const char *guide, const char *initial, char *out, size_t outLen);

#endif
