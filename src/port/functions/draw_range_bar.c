/* Replaces src/game/functions/draw_range_bar.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders range bars with crisp HD fills
 * and bevels via hud.c.
 */
#include "../hud_bridge.h"

int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int fill_area(int x, int y, int width, int height, int colour);

void draw_range_bar(int x, int y, int width, int height, unsigned int colour,
    unsigned int colour_2, int first, int value, int last, int flags)
{
    int range;
    int the_width;

    range = last - first;
    value = value - first;
    if (range == 0) {
        range = 1;
    }
    if (last == 0) {
        last = 1;
    }
    if (value < 0) {
        value = 0;
    }
    else if (last < value) {
        value = last;
    }
    if (option(OPTION_VECTOR_UI)) {
        int fill_milli = (value * 1000) / range;
        hud_add_stat_bar(hud_current_window_handle(), x, y, width, height, fill_milli,
            0, 1, (int)colour, (int)colour_2, 1, "", 0, 0);
        return;
    }
    the_width = (value * width) / range;
    if (flags != 0) {
        fill_area(x, y, width, height, colour);
    }
    fill_area(x, y, the_width, height, colour_2);
    draw_bevel(x, y, width + x, height + y, 10, 10, 0);
    draw_line(x + the_width, y, x + the_width, height + y, 10);
}
