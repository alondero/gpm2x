#include "button_icons.h"
#include "hud_bridge.h"

extern int framebuffer;
extern int saved_screen;
int letter_width(char letter, int font);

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

int is_rating(const unsigned char *text)
{
    const unsigned char *end = text;

    while (*end >= 0x80 && *end <= 0x83) {
        end++;
    }
    return end != text && *end == 0;
}

int draw_rating(const unsigned char *text, int x, int y)
{
    if (!is_rating(text) || !option(OPTION_VECTOR_UI)) {
        return 0;
    }
    for (; *text != 0; text++) {
        /* draw_font_letter draws nothing that reaches over the edge of the page. */
        if (x >= 0 && y >= 0 && x + 0x10 <= 0x27f && y + 0x10 <= 0x1cb) {
            hud_add_star(hud_current_window_handle(), *text, x, y);
        }
        x += letter_width((char)*text, 0);
    }
    return 1;
}
