/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3690.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include "settings.h"
typedef DWORD MCIERROR;
#undef strcat
#undef strcpy

extern unsigned int main_window;
extern unsigned char media_folder;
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
    if (file == -1) {
        strcpy(text, &media_folder);
        text[3] = 0;
        if ((settings.game_options & 2) != 0) {
            strcat(text, "gpm2\\wav\\");
        }
        else {
            strcat(text, "gpm2\\wal\\");
        }
    }
    else {
        text[0] = 0;
    }
    _lclose(file);
    strcat(text, name);
    strcpy(&sound_after_effect, text);
    strcpy(&sound_after_speech, text);
    play_with_mci(0, main_window, text);
    return;
}
