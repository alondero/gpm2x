/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004497d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "text.h"

extern unsigned char text_buffer[];
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(int text, unsigned int x, unsigned int y, unsigned int font);
unsigned char * driver_name(int driver);
int find_driver(unsigned int team, unsigned int seat);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_customise_seat(unsigned int team, unsigned int seat, unsigned int x, unsigned int y,
    unsigned char colour, int redraw)
{
    int the_saved;
    int this_result;

    the_saved = (int)(char)text_colour;
    shade_box(x, y, 0x6a, 0xf, 0x700);
    text_colour = colour;
    this_result = find_driver(team, seat) - 1;
    if (this_result == -1) {
        draw_text(load_text(0x125c), x, y, 0);
    }
    else {
        draw_text((int)driver_name(this_result), x, y, 0);
    }
    text_colour = (unsigned char)the_saved;
    if (redraw != 0) {
        show_area(x, y, 0x7e, 0x10);
    }
}
