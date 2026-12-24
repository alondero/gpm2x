/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00440620.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern int panel_x;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_title(int as_heading);
int draw_customise_engine_row(int row, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_customise_engine_panel(void)
{
    int row_j;
    int rows;

    draw_panel_title(0);
    if (page_choice_2 != 5) {
        frame_controls(2, 2, 1);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x11e9), 0x24, (((page_choice_2 == 5) ? -1 : 0) & 0x23) + 0x172, 0);
    if (page_choice_2 == 5) {
        rows = 0x10;
    }
    else {
        rows = 0xd;
    }
    for (row_j = 0; row_j < rows; row_j = row_j + 1) {
        draw_customise_engine_row(row_j, 0);
    }
    text_colour = 0xdc;
    draw_text(load_text(0x11ea), 0x24, panel_y + 0x16, 0);
    if (page_choice_2 == 5) {
        draw_text(load_text(0x11eb), panel_x + 200, panel_y + 0x16, 0);
        draw_text(load_text(0x11ed), 0x1a9, panel_y + 0x16, 0);
    }
    else {
        draw_text(load_text(0x11ec), panel_x + 200, panel_y + 0x16, 0);
        draw_text(load_text(0x11ed), 0x145, panel_y + 0x16, 0);
    }
}
