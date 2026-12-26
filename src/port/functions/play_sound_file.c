/* Replaces src/game/functions/play_sound_file.c.
 *
 * Changed: with the option mixer the sound plays in src/platform/audio.c.
 */
#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
#undef strcat
#undef strcpy
#include "settings.h"
#include "../../platform/audio.h"
#include "../../platform/options.h"

extern unsigned char media_folder;
int __stdcall sndPlaySoundA(int, int);
int strcat();
int strcpy();

unsigned int play_sound_file(LPCSTR name, unsigned int flags)
{
    char the_name [100];
    HFILE file;

    if ((settings.game_options & 1) != 0) {
        file = _lopen(name, 0);
        if (file == -1) {
            strcpy(the_name, &media_folder);
            strcat(the_name, "wal\\");
            strcat(the_name, name);
            file = _lopen(the_name, 0);
            if (file == -1) {
                return 0;
            }
        }
        else {
            strcpy(the_name, name);
        }
        _lclose(file);
        if (option(OPTION_MIXER)) {
            audio_stop(CHANNEL_SPEECH);
            audio_stop(CHANNEL_FILM); /* "null.wav" only ends the sound before it */
            return _stricmp(name, "null.wav") == 0 || audio_play_file(CHANNEL_FILM, the_name, 0);
        }
        sndPlaySoundA(the_name, flags | 2);
        return 1;
    }
    else {
        return 0;
    }
}
