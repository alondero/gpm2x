/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453a20.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned char * newest_part(int team, int component);
int sprintf();

void load_external_part_pictures(void)
{
    char this_name[20];
    int i;
    unsigned int shown_part;

    for (i = 0; i < 8; i = i + 1) {
        sprintf(this_name, "part\\part%d.edy", i + 0xb);
        if (page_context == 6) {
            shown_part = newest_part(page_choice_1, i + 0xb);
            shown_part = (unsigned int)teams[page_choice_1].part_owned[i + 11][shown_part];
        }
        else {
            shown_part = fitted_part(page_choice_1, page_choice_2, i + 0xb, 0, 2);
        }
        load_file_block(this_name, i * 0x14a0 + control_pictures, 0x14a0, shown_part);
    }
}
