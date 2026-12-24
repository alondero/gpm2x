/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00414a10.

#include "text.h"

extern char no_key_action[];
extern char driver_options_panel_action[];
extern int page_choice_2;
extern char text_buffer[];
extern int page_subject;
extern int app_instance;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int contract_is_signed();
extern int find_driver();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void show_driver_options_panel(void)
{
    int the_tiles;
    int g;
    int the_height;
    int width_9;
    int the_next_label;

    the_tiles = 5;
    width_9 = 0xe1;
    the_next_label = 0x1fd7;
    g = 0x25;
    the_height = 0xdc;
    if (page_choice_2 == 2) {
        the_height += 0x20;
    }
    if (contract_is_signed(page_subject, page_choice_2) != 0) {
        the_height += 0x20;
    }
    open_panel(load_text(0x79), width_9, the_height, 0, (int)no_key_action, (int)driver_options_panel_action);
    add_panel_control(0, load_text(0x12f0), 0, 0, 2, 0x6f, 1, 0, 0x4100);
    add_panel_control(0, load_text(the_next_label++), 0, g, the_tiles, 0x65, 1, 0, 0x200);
    g += 0x22;
    add_panel_control(0, load_text(the_next_label++), 0, g, the_tiles, 0x6e, 1, 0, 0x200);
    g += 0x22;
    add_panel_control(0, load_text(the_next_label++), 0, g, the_tiles, 0x73, 1, 0, 0x200);
    if (contract_is_signed(page_subject, page_choice_2) != 0) {
        g += 0x22;
        add_panel_control(1, load_text(0x1fdc), 0, g, the_tiles, 0x6e, 1, 0, 0x200);
    }
    if (page_choice_2 == 2 && find_driver(page_subject, page_choice_2) > 0) {
        g += 0x22;
        add_panel_control(2, load_text(0x1fdd), 0, g, the_tiles, 0x73, 2, 0, 0x200);
    }
    show_panel(0);
}
