/* Replaces src/game/functions/restore_screen.c.
 *
 * Changed: restores the retained HD HUD snapshot alongside saved_screen.
 */
#include "../hud_bridge.h"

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
    hud_restore_screen(hud_current_window_handle());
}
