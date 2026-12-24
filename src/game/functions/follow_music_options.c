/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00481050.

#include "settings.h"

extern unsigned int current_music;
extern unsigned short race_flags;
extern unsigned int wanted_music;
int play_race_tune(void);

void follow_music_options(void)
{
    if (!(((((int)current_music >= 0x27) && ((int)current_music <= 0x2e)) || (wanted_music != 0)) && ((settings.game_options & 0x100) != 0))) {
        if ((race_flags & 8) != 0) {
        }
        else {
            play_race_tune();
        }
    }
    else {
        if ((((int)current_music >= 0x27) && ((int)current_music <= 0x2e))) {
            play_race_tune();
        }
    }
}
