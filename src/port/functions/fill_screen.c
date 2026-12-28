/* Replaces src/game/functions/fill_screen.c.
 *
 * Changed: takes the marks of the paint layer off the screen it fills.
 */
#include "../../platform/paint.h"

extern char *framebuffer;

void fill_screen(char value)
{
    char *cursor;
    int index;

    cursor = framebuffer;
    for (index = 0; index < 0x47b80; index++) {
        *cursor = value;
        cursor++;
    }
    paint_clear((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
}