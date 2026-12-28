/* Replaces src/game/functions/draw_split.c.
 *
 * Changed: takes away the HD items under the whole strip. The game shades it in seven pieces, none of which
 * covers a panel box alone, so the box that the original paints over stayed, with its title a second time.
 */
#include "../hud_bridge.h"

int shade_area(int x, int y, int width, int height, int shade);

void draw_split(int x, int width)
{
    if (7 < x) {
        x = x - 7;
    }
    hud_clear_rect(hud_current_window_handle(), x, 0, width + 14, 0x1cb);
    shade_area(x, 0, 1, 0x1cb, 0);
    shade_area(x + 1, 0, 5, 0x1cb, 0x100);
    shade_area(x + 6, 0, 1, 0x1cb, 0);
    shade_area(x + 7, 0, width, 0x1cb, 0x400);
    x = x + width + 7;
    shade_area(x, 0, 1, 0x1cb, 0x600);
    shade_area(x + 1, 0, 5, 0x1cb, 0x500);
    shade_area(x + 6, 0, 1, 0x1cb, 0x600);
}
