/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00458be0.

#include "chassis.h"

extern unsigned char slider_pictures;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_centre_of_gravity(int redraw)
{
    restore_area(0xf, 0x65, 200, 0xc);
    draw_picture(0, (int)chassis[page_choice_1][page_choice_2].centre_of_gravity, 0x65,
        0x14, 0xc, &slider_pictures);
    if (redraw != 0) {
        show_area(0xf, 0x65, 200, 0xd);
    }
}
