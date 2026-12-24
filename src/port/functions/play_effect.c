/* Replaces src/game/functions/play_effect.c.
 *
 * Changed: the original reads the local variable the_result before it has a value. It starts as 0 here, the value
 * for success.
 */
#define WIN32_LEAN_AND_MEAN
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
#undef mciSendCommandA
#include "settings.h"

extern unsigned int sound_result;
extern unsigned int sound_is_playing;
extern unsigned int restart_sound;
extern unsigned short music_device;
int play_wave_file(unsigned int unused_flag, LPCSTR name);
int pause_for_sound(void);
int __stdcall mciSendCommandA(int, int, int, int);

void play_effect(unsigned int name, int unused_flag)
{
    int pad_high;
    int command_2;
    int the_result = 0;
    int pad_low;

    if ((settings.game_options & 2) != 0) {
        if (sound_is_playing != 0) {
            unused_flag = 1;
        }
        else {
            unused_flag = 0;
        }
        command_2 = 2;
        mciSendCommandA((unsigned int)music_device, 0x814, 2, 0);
        sound_result = the_result;
        restart_sound = 1;
        pause_for_sound("play_fx_sample");
        play_wave_file(unused_flag, name);
    }
}
