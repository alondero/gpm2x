/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2e70.

#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
#undef strcpy
#include "settings.h"

extern unsigned int current_music;
extern unsigned char commentary_text;
extern unsigned char speech_wave;
extern unsigned int speech_time;
extern unsigned int music_wait;
extern unsigned int restart_sound;
extern unsigned int main_window;
extern unsigned int wanted_music;
extern unsigned char sound_after_speech;
extern unsigned char sound_after_effect;
unsigned int load_speech(unsigned int tune, char *text, unsigned int number);
int stop_wave(void);
int pause_for_sound(void);
int __stdcall sndPlaySoundA(int, int);
int strcpy();

void play_speech(int tune, int number)
{
    char text [100];

    if ((settings.game_options & 0x100) != 0) {
        if (((tune == current_music) && (restart_sound == 0)) && (number != -1)) {
            return;
        }
        if ((char)load_speech(tune, &commentary_text, number) == 1) {
            strcpy(text, &commentary_text);
            strcpy(&sound_after_effect, text);
            strcpy(&sound_after_speech, text);
            music_wait = 0;
            wanted_music = speech_time;
            SetTimer(main_window, 0x47, 100, (TIMERPROC)0x0);
            restart_sound = 0;
            stop_wave();
            *(unsigned int *)((char *)&speech_wave + 0x34) = *(unsigned int *)((char *)&speech_wave + 0x34) - 9;
            sndPlaySoundA(&speech_wave, 7);
        }
        current_music = tune;
    }
    else {
        restart_sound = 0;
    }
    pause_for_sound("end of play_speech");
}
