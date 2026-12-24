/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004adac0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef strcpy
#undef strlen

int strcpy();
int strlen();

unsigned int write_names(HFILE file, int names, int count)
{
    short the_len;
    char the_text[52];

    while (count-- > 0) {
        the_len = (short)(strlen(*(char **)(names + count * 4)) + 1);
        if (_lwrite(file, (LPCCH)&the_len, 2) == 0xffffffff) {
            return 0;
        }
        strcpy(the_text, *(char **)(names + count * 4));
        if (_lwrite(file, the_text, (int)the_len) == 0xffffffff) {
            return 0;
        }
    }
    return 1;
}
