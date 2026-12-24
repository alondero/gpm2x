/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040f7c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"

extern unsigned char text_buffer[];
extern int app_instance;
int sprintf();

char * ordinal_text(int number, char *text)
{
    switch (number) {
    case 1:
        sprintf(text, load_text(0x12ce), number);
        break;
    case 2:
        sprintf(text, load_text(0x12cf), number);
        break;
    case 3:
        sprintf(text, load_text(0x12d0), number);
        break;
    default:
        sprintf(text, load_text(0x12d1), number);
        break;
    }
    return text;
}
