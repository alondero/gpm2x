/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043ebd0.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned char * short_rating_bars[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_driver_rating(int row, int redraw)
{
    int the_ypos;
    int the_xpos;
    int this_xlow;
    int xhigh_2;

    this_xlow = 0x9a;
    xhigh_2 = 0x171;
    the_ypos = row * 0x14 + 0x34;
    if (row < 6) {
        the_xpos = this_xlow;
    }
    else {
        the_xpos = xhigh_2;
        the_ypos = the_ypos - 0x78;
    }
    if (redraw != 0) {
        shade_area(the_xpos + panel_x, the_ypos + panel_y, 0x4b, 0x10, 0x400);
    }
    draw_panel_text(short_rating_bars[(char)(&drivers[page_choice_2].character)[row]],
        the_xpos, the_ypos, 0, 0xdc);
    if (redraw != 0) {
        show_area(the_xpos + panel_x, the_ypos + panel_y, 0x50, 0x10);
    }
}
