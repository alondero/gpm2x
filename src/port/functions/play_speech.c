/* Replaces src/game/functions/play_speech.c.
 *
 * Changed: with the option mixer the speech is heard over the music. The original could play one sound at a time and
 * stopped the music for each sentence.
 */
#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
#undef strcpy
#include "settings.h"
#include "../../platform/audio.h"
#include "../../platform/options.h"

extern unsigned int current_music;
extern unsigned char commentary_text;
extern unsigned char speech_wave;
extern unsigned int speech_time;
extern int speech_length;
extern unsigned int music_wait;
extern unsigned int restart_sound;
extern unsigned int main_window;
extern unsigned int wanted_music;
extern unsigned char sound_after_speech;
extern unsigned char sound_after_effect;
unsigned int load_speech(unsigned int tune, char *text, unsigned int number);
int stop_wave(void);
int pause_for_sound();
int __stdcall sndPlaySoundA(int, int);
int strcpy();

void play_speech(int tune, int number)
{
    char text [100];

    /* Over the music: it goes on, more quietly, so what plays now and what comes next stay as they are. */
    if (option(OPTION_MIXER)) {
        if ((settings.game_options & 0x100) != 0 && (wanted_music == 0 || number == -1)
            && (char)load_speech(tune, &commentary_text, number) == 1) {
            music_wait = 0;
            wanted_music = speech_time;
            SetTimer(main_window, 0x47, 100, (TIMERPROC)0x0);
            audio_play_memory(CHANNEL_SPEECH, &speech_wave, speech_length);
        }
        return;
    }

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
