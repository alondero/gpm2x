/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b33f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int music_wait;
extern int main_window;
extern int wanted_music;
int play_race_tune(void);

void count_down_to_music(void)
{
    music_wait = music_wait + 1;
    if (wanted_music <= music_wait) {
        KillTimer(main_window, 0x47);
        play_race_tune();
        wanted_music = 0;
    }
}
