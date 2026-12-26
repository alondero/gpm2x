/* Replaces src/game/functions/save_screen.c.
 *
 * Changed: snapshots the retained HD HUD draw list alongside saved_screen.
 */
#include "../hud_bridge.h"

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
    hud_save_screen(hud_current_window_handle());
}
