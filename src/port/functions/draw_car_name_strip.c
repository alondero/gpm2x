/* Replaces src/game/functions/draw_car_name_strip.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, draws the recessed car name strip as a
 * crisp HD frosted glass strip via hud.c.
 */
#include "control.h"
#include "../hud_bridge.h"

extern short page_context;
extern char panel_pictures;
int draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures);

void draw_car_name_strip(int control, int count)
{
    int picture_4;
    int h;
    int i;

    h = page_controls[control].left;
    i = page_controls[control].top;
    picture_4 = 0xc;
    if (((int)(short)page_context == 5) || ((int)(short)page_context == 7)) {
        count = count + 1;
        h = h - 0x20;
    }
    h = h + 0x20;
    if (option(OPTION_VECTOR_UI) && option(OPTION_MODERN_FONTS)) {
        int tiles = count < 1 ? 2 : count + 1;
        hud_add_car_strip(hud_current_window_handle(), h, i, tiles * 0x20, 0x1a);
        return;
    }
    draw_shadowed_picture(picture_4++, h, i, 0x20, 0x20, &panel_pictures);
    while (0 < --count) {
        h = h + 0x20;
        draw_shadowed_picture(picture_4, h, i, 0x20, 0x20, &panel_pictures);
    }
    h = h + 0x20;
    draw_shadowed_picture(picture_4 + 1, h, i, 0x20, 0x20, &panel_pictures);
}
