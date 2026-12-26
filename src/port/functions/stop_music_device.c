/* Replaces src/game/functions/stop_music_device.c.
 *
 * Changed: with the option mixer the music plays in src/platform/audio.c.
 */
#include "../../platform/audio.h"
#include "../../platform/options.h"
extern unsigned int sound_is_playing;
extern unsigned short music_device;
int __stdcall mciSendCommandA(int, int, int, int);

void stop_music_device(void)
{
    if (option(OPTION_MIXER)) {
        audio_stop(CHANNEL_MUSIC);
        sound_is_playing = 0;
        return;
    }
    if (music_device != 0) {
        mciSendCommandA((unsigned int)music_device, 0x808, 2, 0);
    }
    sound_is_playing = 0;
}
