/* Replaces src/game/functions/pause_music.c.
 *
 * Changed: with the option mixer the music plays in src/platform/audio.c.
 */
#include "../../platform/audio.h"
#include "../../platform/options.h"
extern unsigned short music_device;
extern char music_is_paused;
int __stdcall mciSendCommandA(int, int, int, int);

void pause_music()
{
    if (option(OPTION_MIXER)) {
        if (audio_is_playing(CHANNEL_MUSIC)) {
            audio_pause(CHANNEL_MUSIC, 1);
            music_is_paused = 1;
        }
        audio_pause(CHANNEL_SPEECH, 1);
        return;
    }
    if (music_device != 0) {
        mciSendCommandA(music_device, 0x809, 2, 0);
        music_is_paused = 1;
    }
}
