/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004494d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned int panel_y;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int draw_customise_seat(unsigned int team, unsigned int seat, unsigned int x, unsigned int y, unsigned char colour, int redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_customise_drivers_panel(void)
{
    int the_position;
    int x1_3;
    int x2_3;
    int x3_3;
    int team;

    team = 0;
    x1_3 = 0xb4;
    x2_3 = 0x140;
    x3_3 = 0x1cc;
    draw_panel_title(0);
    frame_controls(1, 1, 1);
    frame_controls(2, 2, 1);
    frame_controls(3, 3, 1);
    draw_panel_text(load_text(0x2689), 0x14, 0x14, 0, 0xdc);
    draw_panel_text(load_text(0x124c), 0x14, 0x28, 0, 0xdc);
    draw_panel_text(load_text(0x124d), 0xb4, 0x28, 0, 0xdc);
    draw_panel_text(load_text(0x124e), 0x140, 0x28, 0, 0xdc);
    draw_panel_text(load_text(0x124f), 0x1cc, 0x28, 0, 0xdc);
    for (; team < 0xd; team = team + 1) {
        the_position = team * 0x10 + 0x40 + panel_y;
        text_colour = 0xdc;
        draw_text(&team_names + (unsigned int)teams[team].name * 0x14,
            panel_x + 0x14, the_position, 0);
        draw_customise_seat(team, 0, x1_3 + panel_x, the_position, 0xb, 0);
        draw_customise_seat(team, 1, x2_3 + panel_x, the_position, 0xb, 0);
        draw_customise_seat(team, 2, x3_3 + panel_x, the_position, 0xb, 0);
    }
    for (team = 0; team < 0xd; team = team + 1) {
        the_position = team * 0x10 + 0x40 + panel_y;
        draw_line(panel_controls[1].left - 1, the_position + 0x10, panel_controls[1].right - 1, the_position + 0x10, 0xe);
        draw_line(panel_controls[2].left - 1, the_position + 0x10, panel_controls[2].right - 1, the_position + 0x10, 0xe);
        draw_line(panel_controls[3].left - 1, the_position + 0x10, panel_controls[3].right - 1, the_position + 0x10, 0xe);
    }
}
