/* Replaces src/game/functions/draw_red_button.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, draws the focused button highlight as a
 * crisp HD motorsport-red vector frame via hud.c instead of stretching red_over.edy.
 */
#include "control.h"
#include "../hud_bridge.h"

extern unsigned char red_button_pictures;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_red_button(int control, char flags, int redraw)
{
    unsigned int x;
    unsigned int y;

    x = page_controls[control].left;
    y = page_controls[control].top;
    if (control != 0) {
        if (option(OPTION_VECTOR_UI)) {
            hud_add_picture_frame(hud_current_window_handle(), (int)x, (int)y, 0x3c, 0x2c,
                (flags & 0x40) == 0x40, 1, (page_controls[control].flags & 2) != 0);
        }
        else {
            if ((flags & 0x40) == 0x40) {
                draw_picture(0, x, y, 0x3c, 0x2c, &red_button_pictures);
            }
            else {
                draw_picture(1, x, y, 0x3c, 0x2c, &red_button_pictures);
            }
        }
        if (redraw != 0) {
            show_area(x, y, 0x3c, 0x2c);
        }
    }
}
