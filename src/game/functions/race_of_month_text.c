/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475480.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strcpy
#include "text.h"

extern short race_index;
extern char text_buffer[];
extern int app_instance;
extern char race_days[];
extern char race_months[];
int sprintf();
int strcat();
int strcpy();

char * race_of_month_text(char *text)
{

    switch ((unsigned char)race_days[race_index]) {
    case 1:
        strcpy(text, load_text(0x17df));
        break;
    case 2:
        strcpy(text, load_text(0x17e0));
        break;
    case 3:
        strcpy(text, load_text(0x17e1));
        break;
    default:
        sprintf(text, load_text(0x17e2), (unsigned int)(unsigned char)race_days[race_index]);
        break;
    }
    strcat(text, load_text((unsigned char)race_months[race_index] + 0x840));
    return text;
}
