/* Replaces src/game/functions/draw_title_text.c.
 *
 * Changed: updates the reactive HD top bar title when OPTION_MODERN_HUD is enabled.
 */
#include "../hud_bridge.h"

extern char text_colour;
int draw_centred_text();
int draw_menu_strip();

void draw_title_text(int text)
{
    draw_menu_strip();
    if (option(OPTION_MODERN_HUD)) {
        hud_topbar_set_title(hud_main_window_handle(), (const char *)text);
        return;
    }
    text_colour = 10;
    draw_centred_text(text, 0x140, 4, 7);
}
