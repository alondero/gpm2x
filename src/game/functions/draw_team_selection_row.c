/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043c0e0.

#include "control.h"
#include "team.h"

extern int page_choice_1[1];
extern char team_names;
extern int sponsor_order[];
extern int panel_y;
extern int panel_x;
extern short game_difficulty;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_team_selection_row(int row, int redraw)
{
    int this_colour;
    unsigned char the_table[8];
    int the_team;

    the_table[0] = 2;
    the_table[1] = 5;
    the_table[2] = 7;
    the_table[3] = 10;
    the_table[4] = 0xc;
    if (redraw != 0) {
        shade_area(panel_x + 0x16, row * 0x11 - -0x1e + panel_y, 0x42, 0x10, 0x700);
    }
    the_team = sponsor_order[row];
    if (((int)(unsigned int)the_table[game_difficulty] >= row) &&
        (row >= (int)(the_table[game_difficulty] - 2))) {
        this_colour = 100;
    }
    else {
        this_colour = 0xb;
    }
    if (the_team == page_choice_1[0]) {
        this_colour = 0xdc;
    }
    draw_panel_text(&team_names + (unsigned int)teams[the_team].name * 0x14,
        0x16, row * 0x11 + 0x1e, 0, this_colour);
    draw_line(panel_controls[2].left, row * 0x11 + panel_y + 0x2c, panel_controls[2].right,
        row * 0x11 + panel_y + 0x2c, 0xe);
    if (redraw != 0) {
        show_area(panel_x + 0x16, row * 0x11 - -0x1e + panel_y, 0x42, 0x11);
    }
}
