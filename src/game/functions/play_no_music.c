/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b39b0.

#include "settings.h"

extern char sound_after_speech[];
extern int restart_sound;
extern int current_music;
extern int main_window;
void play_with_mci();

void play_no_music()
{
    restart_sound = 0;
    current_music = 0;
    if ((settings.game_options & 1) != 0) {
        play_with_mci(0, main_window, sound_after_speech);
    }
}
