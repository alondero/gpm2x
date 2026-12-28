/* Replaces src/game/functions/clear_screen.c.
 *
 * Changed: clears the retained HD HUD draw list alongside the game framebuffer, and takes the marks of the paint
 * layer off the screen (src/port/livery.c).
 */
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern int framebuffer;
int memset();

void clear_screen(void)
{
    hud_clear(hud_current_window_handle());
    memset(framebuffer, 0xa, 0x47b80);
    paint_clear((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
}
