/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045ee00.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern unsigned char team_names;
extern int panel_y;
extern unsigned char text_buffer[];
extern char text_colour;
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();

void draw_other_car_designs_row(unsigned int row, int redraw)
{
    int team;
    char this_text [40];

    if (redraw != 0) {
        shade_area(panel_x + 0x14, row * 0x12 - -0x32 + panel_y, 0x118, 0x12, 0x700);
    }
    team = panel_controls[row + 2].value;
    if (row == page_choice_1) {
        text_colour = -0x24;
    }
    else {
        text_colour = 11;
    }
    draw_panel_text(&team_names + (unsigned int)teams[team].name * 0x14, 0x14,
        row * 0x12 + 0x32, 0, (int)text_colour);
    if (teams[team].control == 2) {
        sprintf(this_text, load_text(0x17a5));
    }
    else {
        sprintf(this_text, load_text(0x1ac4), teams[team].position + 1);
    }
    draw_panel_text(this_text, 0xeb, row * 0x12 + 0x32, 0, (int)text_colour);
    if (redraw != 0) {
        show_area(panel_x + 0x14, row * 0x12 - -0x32 + panel_y, 0x118, 0x12);
    }
}
