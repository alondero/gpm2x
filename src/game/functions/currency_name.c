/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043d6a0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int strcpy();

void currency_name(int currency, char *text)
{

    switch (currency) {
    case 0:
        strcpy(text, load_text(0x1180));
        break;
    case 1:
        strcpy(text, load_text(0x1181));
        break;
    case 2:
        strcpy(text, load_text(0x1182));
        break;
    }
}
