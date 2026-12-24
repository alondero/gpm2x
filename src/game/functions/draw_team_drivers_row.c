/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416b90.

#include "team.h"

extern int unused_0;
extern unsigned char team_names;
extern unsigned int panel_x;
extern unsigned int panel_y;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_team_driver(unsigned int team, int row, int seat, unsigned char colour, int y, char redraw);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_team_drivers_row(int team, int highlighted)
{
    unsigned int colour_7;
    int row_j;
    int other_team;
    int colour_4;
    int i;

    i = 0x41;
    other_team = 0;
    row_j = 0;
    if (highlighted != 0) {
        colour_4 = 0xdc;
        colour_7 = 0xdc;
    }
    else {
        colour_4 = 0xdc;
        colour_7 = 0xb;
    }
    for (; other_team < team; other_team = other_team + 1) {
        if (teams[other_team].control != 2) {
            i = i + 0x10;
            row_j = row_j + 1;
        }
    }
    draw_panel_text(&team_names + (unsigned int)teams[other_team].name * 0x14, 0x14, i, 0,
        colour_4);
    draw_team_driver(team, row_j, 0, colour_7, 0xffffffe2, 0);
    draw_team_driver(team, row_j, 1, colour_7, 0xffffffe2, 0);
    draw_team_driver(team, row_j, 2, colour_7, 0xffffffe2, 0);
    show_area(panel_x + 0x14, panel_y + i, 600, 0x10);
}
