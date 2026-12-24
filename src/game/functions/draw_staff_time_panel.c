/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004650b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "control.h"
#include "team.h"

extern int staff_time_line;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int shade_area(int x, int y, int width, int height, int shade);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int sprintf();

void draw_staff_time_panel(void)
{
    unsigned int i;
    char this_text[12];

    shade_area(0xad, 0x52, 0x126, 0x23, 0x600);
    if (staff_time_line == 0) {
        i = draw_panel_text(load_text(0x26cb), 0x14, 0x1e, 0, 0xdc);
    }
    else if (staff_time_line == 1) {
        i = draw_panel_text(load_text(0x2776), 0x14, 0x1e, 0, 0xdc);
    }
    else {
        i = draw_panel_text(load_text(0x2230), 0x14, 0x1e, 0, 0xdc);
    }
    text_colour = 0xb;
    sprintf(this_text, "%d %%",
        100 - teams[player_team].line_share[staff_time_line].overall);
    i = draw_text(this_text, i, panel_y + 0x1e, 0);
    text_colour = -0x24;
    i = draw_text(load_text(0x2231), i, panel_y + 0x1e, 0);
    i = draw_panel_text(load_text(0x2232), 0x14, 0x2e, 0, (int)text_colour);
    text_colour = 0xb;
    sprintf(this_text, "%d %%",
        (int)teams[player_team].line_share[staff_time_line].overall);
    i = draw_text(this_text, i, panel_y + 0x2e, 0);
    text_colour = 0xdc;
    i = draw_text(load_text(0x2233), i, panel_y + 0x2e, 0);
    draw_bar(panel_controls[1].left, panel_controls[1].top, 0x66, 0x14,
        100 - teams[player_team].line_share[staff_time_line].overall, 100, 4);
}
