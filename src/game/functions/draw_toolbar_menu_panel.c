/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044a4c0.

#include "control.h"

extern unsigned short menu_left;
extern unsigned short menu_top;
extern unsigned char drop_down_menu;
extern int toolbar_menu_first_picture;
extern int toolbar_menu_strings[];
extern unsigned char toolbar_menu_lines[];
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int draw_toolbar_menu_row(int row, int redraw);

void draw_toolbar_menu_panel(void)
{
    int unused_global;
    int the_ycopy;
    int this_row;
    int h;
    int x;
    int width_a;
    int unused_table;

    this_row = 0;
    unused_table = toolbar_menu_strings[drop_down_menu];
    x = (unsigned int)menu_left;
    h = (unsigned int)menu_top;
    width_a = panel_controls[0].right - x;
    the_ycopy = h;
    unused_global = toolbar_menu_first_picture;
    for (; this_row < (int)(unsigned int)(unsigned char)toolbar_menu_lines[drop_down_menu]; this_row = this_row + 1) {
        draw_toolbar_menu_row(this_row, 0);
    }
    draw_bevel(x, the_ycopy, (width_a + x) - 2,
        (unsigned int)(unsigned char)toolbar_menu_lines[drop_down_menu] * 0x10 + the_ycopy + 1,
        10, 10, 0);
}
