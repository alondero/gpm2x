/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int large_buttons;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int load_internal_part_pictures(void);
int show_internals_page(void);
int next_running_seat(unsigned int team, int seat);

void load_internals_page(void)
{
    load_file("windtunn.edy", page_button_pictures + 0xce40, 0x14a0);
    load_file("thermom.edy", page_button_pictures + 0xe2e0, 0xa00);
    load_file("plusneg.edy", large_buttons + 0x9060, 0x300);
    control_pictures = page_button_pictures;
    if (page_context == 5) {
        page_choice_2 = next_running_seat(page_choice_1, page_choice_2);
    }
    else if (page_context == 7) {
    }
    else {
        page_choice_2 = 0;
    }
    load_file("eng_ad.edy", control_pictures + 0xb9a0, 0x14a0);
    load_file("extext.edy", large_buttons + 0x3de0, 0x2940);
    if (page_context == 6) {
        load_file("engine.edy", large_buttons + 0x5280, 0x2940);
        load_file_block("general.edy", large_buttons + 0x5280, 0x14a0, 4);
    }
    else {
        load_file("newparts.edy", large_buttons + 0x6720, 0x14a0);
    }
    load_internal_part_pictures();
    show_internals_page();
}
