/* Replaces src/game/functions/draw_offer_bar.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders sponsor offer bars with smooth
 * HD shading and bevels via hud.c.
 */
#include "../hud_bridge.h"

extern int sponsor_order[];
int fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void draw_offer_bar(int x, int y, int width, int height, int value, int term,
    int drawn)
{
    int right;
    int full_length;
    int bar;

    right = width + x - 2;
    full_length = width - 5;
    if (sponsor_order[term + 2] != 0) {
        bar = ((value - sponsor_order[term]) * full_length) / sponsor_order[term + 2];
        bar = (bar < full_length ? bar : full_length) > 0 ? (bar < full_length ? bar : full_length) : 0;
    }
    else {
        if (value >= (int)(sponsor_order + 1)[term]) {
            bar = full_length;
        }
        else {
            bar = 0;
        }
    }
    restore_area(x, y, width, height);
    if (drawn != 0) {
        if (option(OPTION_VECTOR_UI)) {
            int fill_milli = full_length > 0 ? (bar * 1000) / full_length : 0;
            hud_add_stat_bar(hud_current_window_handle(), right - full_length, y + 2, full_length + 1, height - 4,
                fill_milli, 1, 2, 10, 0xe0, 1, "", 0, 0);
            return;
        }
        fill_rectangle(right - bar, y + 2, right + 1, height + y - 2, 0xe0);
        draw_bevel(right - bar, y + 1, right + 1, height + y - 1, 10, 10, 0);
    }
}
