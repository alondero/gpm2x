/* Replaces src/game/functions/shade_page_area.c.
 *
 * Changed: takes the marks of the paint layer off the pixels it shades.
 */
#include "../../platform/paint.h"

extern unsigned char shading[];
extern unsigned int framebuffer;

void shade_page_area(int x, int y, int width, int height, int shade)
{
    int inner_2;
    int the_outer;
    int this_dead;
    unsigned char *this_ptr;

    this_dead = 0;
    this_ptr = (unsigned char *)framebuffer;
    this_ptr += y * 0x280 + x;
    for (the_outer = 0; the_outer < height; the_outer++) {
        for (inner_2 = 0; inner_2 < width; inner_2++) {
            *this_ptr = shading[shade + (unsigned int)*this_ptr];
            this_ptr++;
        }
        this_ptr += 0x280;
        this_ptr -= width;
    }
    paint_clear((unsigned char *)framebuffer, x, y, width, height);
}