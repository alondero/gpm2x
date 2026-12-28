/* Replaces src/game/functions/restore_screen.c.
 *
 * Changed: restores the retained HD HUD snapshot alongside saved_screen, and the marks of the paint layer with the
 * pixels that come back (src/port/livery.c).
 */
#include "../hud_bridge.h"
#include "../../platform/paint.h"

extern int saved_screen;
extern int framebuffer;
int memcpy();

void restore_screen(void)
{
    int saved_2;
    int screen;

    saved_2 = saved_screen;
    screen = framebuffer;
    memcpy(screen, saved_2, 0x47b80);
    paint_restore((unsigned char *)framebuffer, 0, 0, PAINT_WIDTH, PAINT_HEIGHT);
    hud_restore_screen(hud_current_window_handle());
}
