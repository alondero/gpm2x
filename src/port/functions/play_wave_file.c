/* Replaces src/game/functions/play_wave_file.c.
 *
 * Changed: the original took the files from the folders gpm2\wav and gpm2\wal of its CD. They are the folders wav and
 * wal of the game folder now. A file that only wal has is found with either setting.
 */
#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include "settings.h"
typedef DWORD MCIERROR;
#undef strcat
#undef strcpy

extern unsigned int main_window;
extern unsigned char sound_after_speech;
extern unsigned char sound_after_effect;
MCIERROR play_with_mci(unsigned char flags, unsigned int handle, unsigned int file_name);
int strcat();
int strcpy();

void play_wave_file(unsigned int unused_flag, LPCSTR name)
{
    char text [100];
    HFILE file;

    file = _lopen(name, 0);
    text[0] = 0;
    if (file == -1) {
        /* The switch "effects" chooses between the music in 16 bits and stereo and the smaller files. */
        strcpy(text, (settings.game_options & 2) != 0 ? "wav\\" : "wal\\");
        strcat(text, name);
        file = _lopen(text, 0);
        strcpy(text, file == -1 || (settings.game_options & 2) == 0 ? "wal\\" : "wav\\");
    }
    _lclose(file);
    strcat(text, name);
    strcpy(&sound_after_effect, text);
    strcpy(&sound_after_speech, text);
    play_with_mci(0, main_window, text);
    return;
}
