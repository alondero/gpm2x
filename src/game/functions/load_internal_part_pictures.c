/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453b20.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"
#include "window.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned char * newest_part(int team, int component);
int sprintf();

void load_internal_part_pictures(void)
{
    int part_index;
    char this_text[20];
    int this_loop;
    for (this_loop = 0; this_loop < 8; this_loop = this_loop + 1) {
        sprintf(this_text, "part\\part%d.edy", this_loop);
        if (page_context == 6) {
            part_index = (int)newest_part(page_choice_1, this_loop);
            part_index = (unsigned int)(unsigned char)*(&teams[page_choice_1].part_owned[this_loop][part_index]);
        }
        else {
            part_index = fitted_part(page_choice_1, page_choice_2, this_loop, 0, 2);
        }
        load_file_block(this_text, this_loop * 0x14a0 + control_pictures, 0x14a0, part_index);
    }
    load_file_block("part\\part10.edy", control_pictures + 0xa500, 0x14a0, fitted_part(page_choice_1, page_choice_2, 10, 0, 2));
}
