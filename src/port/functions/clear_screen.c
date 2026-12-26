/* Replaces src/game/functions/clear_screen.c.
 *
 * Changed: clears the retained HD HUD draw list alongside the game framebuffer.
 */
#include "../hud_bridge.h"

extern int framebuffer;
int memset();

void clear_screen(void)
{
    hud_clear(hud_current_window_handle());
    memset(framebuffer, 0xa, 0x47b80);
}
