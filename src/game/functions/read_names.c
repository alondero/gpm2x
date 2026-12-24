/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ada40.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef strcpy
#undef strlen

int strcpy();
int strlen();

void read_names(HFILE file, int names, int count)
{
    char this_text[52];
    short the_len[2];

    while (count-- > 0) {
        the_len[0] = (short)(strlen(*(char **)(names + count * 4)) + 1);
        _lread(file, the_len, 2);
        _lread(file, this_text, (int)the_len[0]);
        strcpy(*(char **)(names + count * 4), this_text);
    }
}
