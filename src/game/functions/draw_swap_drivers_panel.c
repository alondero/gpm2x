/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00445980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"
#include "control.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int draw_swap_drivers_prompt(void);
int draw_team_driver(unsigned int team, int row, int seat, unsigned char colour, int y, char redraw);
int frame_controls(int first, int last, unsigned int flags);

void draw_swap_drivers_panel(void)
{
    int other_team;
    int i;

    other_team = 0;
    draw_panel_title(0);
    frame_controls(3, 3, 1);
    frame_controls(4, 4, 1);
    frame_controls(5, 5, 1);
    draw_panel_text(load_text(0x124c), 0x14, 0x38, 0, 0xdc);
    draw_panel_text(load_text(0x124d), 0xb4, 0x38, 0, 0xdc);
    draw_panel_text(load_text(0x124e), 0x140, 0x38, 0, 0xdc);
    draw_panel_text(load_text(0x124f), 0x1cc, 0x38, 0, 0xdc);
    for (; other_team < 0xd; other_team = other_team + 1) {
        text_colour = 0xdc;
        i = other_team * 0x10 + 0x7f;
        draw_text(&team_names + (unsigned int)teams[other_team].name * 0x14,
            panel_x + 0x14, i, 0);
        draw_team_driver(other_team, other_team, 0, 0xb, 0, 0);
        draw_team_driver(other_team, other_team, 1, 0xb, 0, 0);
        draw_team_driver(other_team, other_team, 2, 0xb, 0, 0);
    }
    for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
        i = other_team * 0x10 + 0x7f;
        draw_line(panel_controls[3].left - 1, i + 0xf, panel_controls[3].right - 1, i + 0xf, 0xe);
        draw_line(panel_controls[4].left - 1, i + 0xf, panel_controls[4].right - 1, i + 0xf, 0xe);
        draw_line(panel_controls[5].left - 1, i + 0xf, panel_controls[5].right - 1, i + 0xf, 0xe);
    }
    draw_swap_drivers_prompt(0);
}
