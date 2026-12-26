/* Replaces src/game/functions/draw_menu_strip.c.
 *
 * Changed: notifies the reactive HD top bar when OPTION_MODERN_HUD is enabled.
 */
#include "../hud_bridge.h"

extern unsigned int main_framebuffer;
extern unsigned char menu_strip_file[];
unsigned int unpack_pcx(unsigned char *screen, unsigned char *data, int screen_width, int width, int height, unsigned int flags);

void draw_menu_strip(void)
{
    unpack_pcx(main_framebuffer, &menu_strip_file[0x80], 0, 0x280, 0x15, 0);
    if (option(OPTION_MODERN_HUD)) {
        hud_topbar_set_strip(hud_main_window_handle());
    }
}
