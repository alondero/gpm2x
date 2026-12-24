/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441290.

#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern unsigned char team_names;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int chosen_value;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_swap_team_row(int team, int redraw)
{
    int x;
    int y;

    x = panel_x + 0x14;
    y = team * 0x12 + 100;
    if (redraw != 0) {
        shade_area(x, y, 100, 0x10, 0x700);
    }
    if (chosen_value == team) {
        text_colour = 0xdc;
    }
    else {
        text_colour = 0xb;
    }
    draw_text(&team_names + (unsigned int)teams[team].name * 0x14, x + 3,
        y, 0);
    draw_line(panel_controls[2].left, y + 0x10, panel_controls[2].right, y + 0x10, 0xe);
    if (redraw != 0) {
        show_area(x, y, 100, 0x10);
    }
}
