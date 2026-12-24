/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b3e90.

#define WIN32_LEAN_AND_MEAN
#define sndPlaySoundA sndPlaySoundA_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sndPlaySoundA
#undef strcat
#undef strcpy
#include "settings.h"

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
        sndPlaySoundA(the_name, flags | 2);
        return 1;
    }
    else {
        return 0;
    }
}
