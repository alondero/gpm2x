/* Replaces src/game/functions/resume_music.c.
 *
 * Changed: with the option mixer the music plays in src/platform/audio.c.
 */
#include "../../platform/audio.h"
#include "../../platform/options.h"
extern unsigned short music_device;
extern char music_is_paused;
int __stdcall mciSendCommandA(int, int, int, int);

void resume_music()
{
    if (option(OPTION_MIXER)) {
        audio_pause(CHANNEL_MUSIC, 0);
        audio_pause(CHANNEL_SPEECH, 0);
        music_is_paused = 0;
        return;
    }
    if (music_device != 0) {
        mciSendCommandA(music_device, 0x855, 2, 0);
        music_is_paused = 0;
    }
}
