/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043e940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int draw_driver_rating(int row, int redraw);

void draw_customise_driver_panel(void)
{
    int this_col1;
    int j;
    int i;
    int the_col2;

    this_col1 = 0x14;
    the_col2 = 0x10e;
    draw_panel_title(0);
    draw_panel_text(load_text(0x11b3), 0x14, 0x1e, 0, 0xdc);
    i = 0x34;
    for (j = 0; j < 6; j = j + 1) {
        draw_panel_text(load_text(j + 0x11b4), this_col1, i, 0, 0xdc);
        draw_driver_rating(j, 0);
        i = i + 0x14;
    }
    draw_panel_text(load_text(0x11bb), this_col1, 0xb1, 0, 0xdc);
    draw_panel_text(load_text(0x2674), this_col1, 0xd5, 0, 0xdc);
    draw_panel_text(load_text(0x2675), the_col2, 0xd1, 0, 0xdc);
    i = 0x34;
    for (j = 0; j < 6; j = j + 1) {
        draw_panel_text(load_text(j + 0x11bc), the_col2, i, 0, 0xdc);
        draw_driver_rating(j + 6, 0);
        i = i + 0x14;
    }
    draw_panel_text(load_text(0x11c2), the_col2, 0xb1, 0, 0xdc);
    draw_panel_text(load_text(0x2767), the_col2, 0xec, 0, 0xdc);
}
