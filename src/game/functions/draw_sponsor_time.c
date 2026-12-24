/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047f320.

#include "team.h"

extern int unused_0;
extern int page_choice_1;
extern int sponsor_order[];
extern short player_team;
extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_bar(int x, int y, int width, int height, int value, int maximum, unsigned char flags);
int restore_area(int x, int y, int width, int height);
int sprintf();

void draw_sponsor_time(int row, int redraw)
{
    int sponsor_seconds;
    char this_text[12];
    int the_row;
    int this_left;

    this_left = 0x131;
    the_row = row * 0x14 + 0x9b;
    sponsor_seconds = (unsigned int)teams[player_team].sponsor_time[sponsor_order[page_choice_1 + row]][0];
    restore_area(this_left, the_row, 100, 0x10);
    restore_area(this_left + 0x96, the_row, 0x22, 0x10);
    draw_bar(this_left, the_row, 100, 0x10, sponsor_seconds, 100, 4);
    text_colour = 0xb;
    sprintf(this_text, "%d %%", sponsor_seconds);
    draw_text(this_text, this_left + 0x96, the_row, 0);
    if (redraw != 0) {
        show_area(this_left, the_row, 200, 0x11);
    }
}
