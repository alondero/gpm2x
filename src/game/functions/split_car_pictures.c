/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408670.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

int sprintf();

void split_car_pictures(void)
{
    CHAR the_buffer[3840];
    char this_name[32];
    HFILE hFile;
    int i;
    HFILE the_hFile;

    i = 0;
    the_hFile = _lopen("resulcar.edy", 0);
    for (; i < 0x10; i = i + 1) {
        _lread(the_hFile, the_buffer, 0xf00);
        sprintf(this_name, "tc\\rc%d.edy", i);
        hFile = _lcreat(this_name, 0);
        _lwrite(hFile, the_buffer, 0xf00);
        _lclose(hFile);
    }
    _lclose(the_hFile);
}
