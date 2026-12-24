/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern unsigned int panel_y;
extern unsigned char title_buffer[];
extern unsigned int app_instance;
extern unsigned int page_choice_1;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_difficulty_row(int row, int redraw)
{

    int colour;

    colour = 0xb;
    if (page_choice_1 == row) {
        colour = 0xdc;
    }
    draw_panel_text(load_title(row + 0x1cbb), 0x16, row * 0x11 + 0x1e, 0, colour);
    draw_line(panel_controls[2].left, row * 0x11 + panel_y + 0x2d, panel_controls[2].right,
        row * 0x11 + panel_y + 0x2d, 0xe);
    if (redraw != 0) {
        show_area(panel_controls[2].left, row * 0x11 + panel_y + 0x1e, panel_controls[2].right - panel_controls[2].left, 0x10)
            ;
    }
}
