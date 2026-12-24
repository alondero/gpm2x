/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f0a0.

#include "team.h"

extern short player_team;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_merchandising_time(int redraw)
{
    unsigned int x_2;
    unsigned int merchandising_time;
    char the_text[12];
    unsigned int i;

    merchandising_time = (unsigned int)teams[player_team].merchandising_time;
    x_2 = 0xd6;
    i = 0xeb;
    restore_area(x_2, 0x50, 0x28, 0x10);
    text_colour = 0xb;
    sprintf(the_text, "%d %%", (unsigned int)merchandising_time);
    draw_text(the_text, x_2, 0x50, 6);
    restore_area(i, 0x60, 0x28, 0x14);
    sprintf(the_text, "%d %%", 100 - (unsigned int)merchandising_time);
    draw_text(the_text, i, 0x60, 0);
    if (redraw != 0) {
        show_area(x_2, 0x49, 0x28, 0x23);
        show_area(i, 0x5f, 0x28, 0x14);
    }
}
