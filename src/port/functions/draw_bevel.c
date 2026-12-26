/* Replaces src/game/functions/draw_bevel.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders crisp resolution-scaled bevel
 * borders via hud.c.
 */
#include "../hud_bridge.h"

int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, int flags)
{
    if (option(OPTION_VECTOR_UI)) {
        hud_add_bevel(hud_current_window_handle(), (int)left, (int)top, (int)right, bottom,
            (int)dark, (int)light, (flags & 1) != 0);
        return;
    }
    if ((flags & 1) != 0) {
        draw_line(left, top, right, top, dark);
        draw_line(right, top, right, bottom + 1, light);
        draw_line(right, bottom, left, bottom, light);
        draw_line(left, bottom, left, top, dark);
    }
    else {
        draw_line(left, top, right, top, light);
        draw_line(right, top, right, bottom + 1, dark);
        draw_line(right, bottom, left, bottom, dark);
        draw_line(left, bottom, left, top, light);
    }
}
