/* Replaces src/game/functions/count_down_to_music.c.
 *
 * Changed: with the option mixer the music went on under the speech and need not start again.
 */
#include "../../platform/audio.h"
#include "../../platform/options.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int music_wait;
extern int main_window;
extern int wanted_music;
extern unsigned short race_flags;
int play_race_tune(void);

void count_down_to_music(void)
{
    music_wait = music_wait + 1;
    if (wanted_music <= music_wait) {
        KillTimer(main_window, 0x47);
        if (!option(OPTION_MIXER) || (race_flags & 0x100) != 0 && !audio_is_playing(CHANNEL_MUSIC)) {
            play_race_tune();
        }
        wanted_music = 0;
    }
}
