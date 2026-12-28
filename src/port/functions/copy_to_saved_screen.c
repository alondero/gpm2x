/* Replaces src/game/functions/copy_to_saved_screen.c.
 *
 * Changed: keeps the marks of the paint layer with the pixels that are saved, which are the rows the loop
 * copied before it counted height down to nothing.
 */
#include "../../platform/paint.h"

extern unsigned int saved_screen;
extern unsigned int framebuffer;

void copy_to_saved_screen(int x, int row, int width, int height)
{
    char *screen;
    char *the_saved;
    int the_offset;
    int k;
    int orig_height = height;

    the_saved = (char *)saved_screen;
    screen = (char *)framebuffer;
    k = 0;
    the_offset = row * 0x280 + x;
    for (; height >= 0; height--) {
        for (k = width; k >= 0; k--) {
            the_saved[the_offset] = screen[the_offset];
            the_offset++;
        }
        the_offset += 0x27f;
        the_offset -= -(-width);
    }
    paint_save((unsigned char *)framebuffer, x, row, width + 1, orig_height + 1);
}