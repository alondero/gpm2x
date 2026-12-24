/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eeb90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

int no_key_action(void);
int fade_to_black(code *callback);
unsigned int play_sound_file(LPCSTR name, unsigned int flags);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int start_title_show(void);

void play_intro_movie(void)
{
    fade_to_black(no_key_action);
    play_sound_file("rintrolo.wav", 1);
    if (play_movie("flis\\intro.fli", "NULL", 10, 0x136, 0x82, 2, start_title_show) == 0) {
        start_title_show();
    }
}
