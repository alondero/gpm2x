/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3530.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"
#include "settings.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned int restart_sound;
extern unsigned int current_music;
int play_wave_file(unsigned int unused_flag, LPCSTR name);
int pause_for_sound(void);
int strcpy();

void play_music(int tune)
{
    char text [20];

    tune = tune > 0 ? tune : 0;
    if ((settings.game_options & 1) != 0) {
        if ((tune == current_music) && (restart_sound == 0)) {
            pause_for_sound("play_music_sample: early exit");
            return;
        }
        restart_sound = 1;
        strcpy(text, load_text(tune + 16999));
        play_wave_file(0, text);
        current_music = tune;
    }
    else {
        restart_sound = 0;
    }
    pause_for_sound("end play_music_sample");
}
