/* Replaces src/game/functions/restore_area.c.
 *
 * Changed: restores retained HD HUD primitives inside the restored rectangle, and the marks of the paint layer with
 * the pixels that come back (src/port/livery.c).
 */
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern unsigned int saved_screen;
extern unsigned int framebuffer;

void restore_area(int x, int row, int width, int height)
{
    char *saved_2;
    char *screen;
    int the_offset;
    int k;
    int orig_height = height;

    saved_2 = (char *)saved_screen;
    screen = (char *)framebuffer;
    k = 0;
    the_offset = row * 0x280 + x;
    for (; height >= 0; height--) {
        for (k = width; k >= 0; k--) {
            screen[the_offset] = saved_2[the_offset];
            the_offset++;
        }
        the_offset += 0x27f;
        the_offset -= -(-width);
    }
    paint_restore((unsigned char *)framebuffer, x, row, width + 1, orig_height + 1);
    hud_restore_area(hud_current_window_handle(), x, row, width, orig_height);
}
