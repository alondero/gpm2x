/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00446680.

#include "control.h"
#include "team.h"

extern unsigned char team_to_select;
extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned int panel_width;
extern unsigned char * manager_names[];
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_select_team_row(unsigned int team, int redraw)
{
    unsigned int colour;

    if (redraw != 0) {
        shade_area(panel_x + 0x14, team * 0x10 - -0x20 + panel_y, panel_width - 0x28, 0x10,
            0x700);
    }
    if (team_to_select == team) {
        colour = 0xdc;
    }
    else {
        colour = 0xb;
    }
    draw_panel_text(&team_names + (unsigned int)teams[team].name * 0x14, 0x14,
        team * 0x10 + 0x20, 0, colour);
    draw_panel_text(manager_names[teams[team].manager], 0x96,
        team * 0x10 + 0x20, 0, colour);
    if (team != 0xc) {
        draw_line(panel_controls[2].left, team * 0x10 + panel_y + 0x2e, panel_controls[2].right,
            team * 0x10 + panel_y + 0x2e, 0xe);
    }
    if (redraw != 0) {
        show_area(panel_x + 0x14, team * 0x10 - -0x20 + panel_y, panel_width - 0x24, 0x10)
            ;
    }
}
