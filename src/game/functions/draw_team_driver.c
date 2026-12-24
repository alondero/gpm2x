/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00445cf0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text();
unsigned char * driver_name();
int find_driver(unsigned int team, unsigned int seat);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);
int fill_with_pattern(int x, int y, int width, int height, int front_colour, int back_colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_team_driver(unsigned int team, int row, int seat, unsigned char colour, int y, unsigned char redraw)
{
    int the_index;
    int i;
    int the_width;

    i = row * 0x10 + y + 0x7f;
    switch (seat) {
    case 0:
        the_width = 0xb4;
        break;
    case 1:
        the_width = 0x140;
        break;
    case 2:
        the_width = 0x1cc;
        break;
    }
    text_colour = colour;
    fill_with_pattern(the_width + panel_x, i, 0x6a, 0xf, 0x13, 0x12);
    shade_box(the_width + panel_x, i, 0x6a, 0xf, 0x700);
    the_index = find_driver(team, seat) - 1;
    if (the_index == -1) {
        draw_text(load_text(0x125c), the_width + panel_x, i, 0);
    }
    else {
        draw_text(driver_name(the_index), the_width + panel_x, i, 0);
    }
    if (redraw != 0) {
        show_area(the_width + panel_x, i, 0x7e, 0x10);
    }
}
