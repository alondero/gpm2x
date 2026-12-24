/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044f3c0.

#include "control.h"

extern unsigned char red_button_pictures;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_red_button(int control, char flags, int redraw)
{
    unsigned int x;
    unsigned int y;

    x = page_controls[control].left;
    y = page_controls[control].top;
    if (control != 0) {
        if ((flags & 0x40) == 0x40) {
            draw_picture(0, x, y, 0x3c, 0x2c, &red_button_pictures);
        }
        else {
            draw_picture(1, x, y, 0x3c, 0x2c, &red_button_pictures);
        }
        if (redraw != 0) {
            show_area(x, y, 0x3c, 0x2c);
        }
    }
}
