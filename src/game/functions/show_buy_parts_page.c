/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0300.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "engine.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern char text_buffer[];
extern short player_team;
extern int graphics_buffer;
extern int app_instance;
extern int control_count;
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int draw_buy_parts_page(void);
int buy_parts_page_action(void);

void show_buy_parts_page(void)
{
    int this_flag;
    int g;
    int this_row;
    int the_dead14;
    int the_dead8;

    the_dead8 = 0;
    the_dead14 = 0;
    g = 0x8f;
    this_flag = 0;
    load_file_block("resulcar.edy", graphics_buffer, 0xf00,
        teams[player_team].livery);
    page_choice_1 = 0;
    open_page(draw_buy_parts_page, buy_parts_page_action, no_key_action);
    add_control(1, "", 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
    if (engines[(unsigned int)teams[player_team].engine].price == 0) {
        this_flag = 1;
    }
    for (this_row = 0; this_row < 3; this_row = this_row + 1) {
        add_control(this_row, load_text(0x26e9), 0x10e, g, 3, 0, 0, 0, 0);
        add_control(this_row, load_text(0x26e8), 0x10e, g + 0x20, 3, 0, 0, 0, 0);
        if (this_flag != 0) {
            disable_control(control_count - 1);
        }
        g = g + 0x48;
    }
    if (page_context != 10) {
        add_icon_bar();
    }
    show_page(0);
}
