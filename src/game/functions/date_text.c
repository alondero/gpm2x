/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475400.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strchr
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int sprintf();
int strchr();

char * date_text(char *text_2, unsigned int day, int month, int year)
{

    sprintf(text_2, "%d %s", day, load_text(month + 0x834));
    sprintf(strchr(text_2, 0), " %.2d", year % 100);
    return text_2;
}
