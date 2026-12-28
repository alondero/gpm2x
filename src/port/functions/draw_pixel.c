/* Replaces src/game/functions/draw_pixel.c.
 *
 * Changed: takes the mark of the paint layer off the pixel it writes, so that a pixel drawn over a picture of a car is
 * not shown in the colours of a livery (src/port/livery.c).
 */
#include "../../platform/paint.h"

extern int framebuffer;
extern char glyph_index;

void draw_pixel(int x, int y)
{
    char *screen;
    int x_2;
    int this_y;

    screen = (char *)framebuffer;
    x_2 = x;
    this_y = y;
    screen += this_y * 640 + x_2;
    *screen = (char *)glyph_index;
    paint_forget((unsigned char *)framebuffer, (unsigned char *)screen);
}
