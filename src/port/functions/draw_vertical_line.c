/* Replaces src/game/functions/draw_vertical_line.c.
 *
 * Changed: tells the HD compositor which line was drawn, so that a box or panel recorded before
 * does not dim it, and takes the marks of the paint layer off the pixels it writes, so that a line drawn over a
 * picture of a car is not shown in the colours of a livery (src/port/livery.c).
 */
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern unsigned int framebuffer;
extern unsigned char glyph_index;

void draw_vertical_line(int x_2, int y_2, int length)
{
    int i;
    int y;
    char *this_position;

    this_position = (char *)framebuffer;
    i = x_2;
    y = y_2;
    this_position = this_position + (y * 0x280 + i);
    hud_drawn_on_page(hud_current_window_handle(), x_2, y_2, 1, length > 0 ? length : 1, 0, 0, 1);
    do {
        *this_position = glyph_index;
        paint_forget((unsigned char *)framebuffer, (unsigned char *)this_position);
        this_position = this_position + 0x280;
        --length;
    } while (0 < length);
}
