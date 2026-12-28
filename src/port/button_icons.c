#include "button_icons.h"
#include "hud_bridge.h"

extern int framebuffer;
extern int saved_screen;

int draw_button_icon(int pixels, int x, int y, int width, int height, int behind, int lit)
{
    int row, column, at;

    /* draw_picture draws nothing that reaches over the edge of the page. */
    if (x < 0 || y < 0 || x + width > 0x27f || y + height > 0x1cb) {
        return 0;
    }
    if (!hud_add_icon(hud_current_window_handle(), (const unsigned char *)pixels, x, y, width, height, lit)) {
        return 0;
    }
    if (behind) {
        for (row = 0; row < height; row++) {
            at = (y + row) * 0x280 + x;
            for (column = 0; column < width; column++, at++) {
                ((char *)framebuffer)[at] = ((char *)saved_screen)[at];
            }
        }
    }
    return 1;
}
