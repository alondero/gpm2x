/* Replaces src/game/functions/save_screen.c.
 *
 * Changed: snapshots the retained HD HUD draw list alongside saved_screen, and the marks of the paint layer with
 * the pixels that are saved (src/port/livery.c).
 */
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void save_screen(void)
{
    int source_2;
    int the_destination;

    source_2 = framebuffer;
    the_destination = saved_screen;
    memcpy(the_destination, source_2, 0x47b80);
    paint_save((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    hud_save_screen(hud_current_window_handle());
}
