/* Replaces src/game/functions/draw_box.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders translucent shaded boxes with
 * crisp HD bevel borders via hud.c without 8-bit colour banding.
 */
#include "../hud_bridge.h"

int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);

void draw_box(int x, int y, int width, int height, int style)
{
    unsigned int light = 10;
    unsigned int dark = 0xb;
    int shade = style;

    switch (style) {
    case 0:
        dark = 0xb;
        light = 10;
        shade = 0x700;
        break;
    case 1:
        dark = 0x14;
        light = 10;
        shade = 0x700;
        break;
    case 3:
        dark = 0xb;
        light = 10;
        shade = 0x700;
        break;
    }
    if (option(OPTION_VECTOR_UI) && option(OPTION_MODERN_FONTS)) {
        hud_add_shaded_box(hud_current_window_handle(), x, y, width, height, shade, 1, (int)light, (int)dark);
        return;
    }
    shade_box(x, y, width, height, shade);
    draw_bevel(x, y, width + x, height + y, dark, light, 0);
}
