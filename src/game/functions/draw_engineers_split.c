/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00461de0.

#include "team.h"

extern short player_team;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_engineers_split(int redraw)
{
    char this_text[12];
    int this_percent;

    this_percent = 100 - (int)teams[player_team].line_share[1].overall;
    restore_area(0xb4, 0x55, 0x28, 0x10);
    text_colour = 0xb;
    sprintf(this_text, "%d %%", this_percent);
    draw_text(this_text, 0xb4, 0x55, 6);
    restore_area(0x119, 0x65, 0x28, 0x14);
    sprintf(this_text, "%d %%", 100 - this_percent);
    draw_text(this_text, 0x119, 0x65, 0);
    if (redraw != 0) {
        show_area(0xb4, 0x50, 0x28, 0x10);
        show_area(0x119, 0x5f, 0x28, 0x14);
    }
}
