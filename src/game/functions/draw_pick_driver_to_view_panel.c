/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern int page_subject;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_team_driver(unsigned int team, int row, int seat, unsigned char colour, int y, char redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_pick_driver_to_view_panel(void)
{
    int the_colour;
    int colour_2;
    int row;
    int team_2;

    team_2 = 0;
    row = 0;
    frame_controls(2, panel_control_count - 1, 1);
    draw_panel_text(load_text(0x1915), 0x14, 0x24, 0, 0xdc);
    draw_panel_text(load_text(0x134), 0xb4, 0x24, 0, 0xdc);
    draw_panel_text(load_text(0x135), 0x140, 0x24, 0, 0xdc);
    draw_panel_text(load_text(0x136), 0x1cc, 0x24, 0, 0xdc);
    for (; team_2 < 0xd; team_2 = team_2 + 1) {
        if (teams[team_2].control != 2) {
            if (team_2 == page_subject) {
                the_colour = 0xdc;
                colour_2 = 0xdc;
            }
            else {
                the_colour = 0xdc;
                colour_2 = 0xb;
            }
            draw_panel_text(&team_names + (unsigned int)teams[team_2].name * 0x14, 0x14,
                row * 0x10 + 0x41, 0, the_colour);
            draw_team_driver(team_2, row, 0, colour_2, 0xffffffe2, 0);
            draw_team_driver(team_2, row, 1, colour_2, 0xffffffe2, 0);
            draw_team_driver(team_2, row, 2, colour_2, 0xffffffe2, 0);
            row = row + 1;
        }
    }
    draw_panel_text(load_text(0x1916), 0x14, 0x154, 0, 0xdc);
}
