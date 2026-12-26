/* Replaces src/game/functions/draw_main_button.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, adds a crisp HD metallic bevel frame and
 * hover highlight overlay onto each 60x44 main desk button while preserving its golden artwork.
 */
#include "settings.h"
#include "../hud_bridge.h"

extern int main_button_pictures;
extern unsigned int large_buttons;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_main_button(int button)
{
    int x = (int)settings.main_button_x[button];
    int y = (int)settings.main_button_y[button];

    if (button < 9) {
        draw_shadowed_picture(button * 2 + 1, x, y, 0x3c, 0x2c, main_button_pictures);
    }
    else {
        draw_shadowed_picture((button - 8) * 2 + 1, x, y, 0x3c, 0x2c, large_buttons);
    }
    if (option(OPTION_VECTOR_UI)) {
        hud_add_picture_frame(hud_current_window_handle(), x, y, 0x3c, 0x2c, 0, 0, 0);
    }
}
