/* Replaces src/game/functions/draw_panel_letters.c.
 *
 * Changed: when OPTION_MODERN_FONTS is enabled, renders letter-page text using the
 * scalable modern font layer.
 */
#include "../hud_bridge.h"

extern char text_colour;
int draw_letter(unsigned int letter, unsigned int x, unsigned int y, unsigned char font);
unsigned int panel_letter_width(unsigned char letter);

void draw_panel_letters(char *text, int x, int y)
{
    unsigned char letter;
    int the_x;

    if (option(OPTION_MODERN_FONTS) && text != 0) {
        char line[160];
        int len = 0, w = 0;
        the_x = x;
        while ((letter = (unsigned char)*text++) != 0) {
            if (letter == 0x7e) {
                if (len > 0) {
                    line[len] = 0;
                    hud_add_text(hud_current_window_handle(), line, the_x, y, w, 20, (unsigned char)text_colour, -1);
                    len = 0;
                    w = 0;
                }
                x = the_x;
                y = y + 0x10;
                continue;
            }
            if (len < (int)sizeof(line) - 1) {
                line[len++] = (char)letter;
            }
            w += panel_letter_width(letter);
        }
        if (len > 0) {
            line[len] = 0;
            hud_add_text(hud_current_window_handle(), line, the_x, y, w, 20, (unsigned char)text_colour, -1);
        }
        return;
    }

    the_x = x;
    while ((letter = *text++) != 0) {
        if (letter == 0x7e) {
            x = the_x;
            y = y + 0x10;
            continue;
        }
        draw_letter(letter - 0x20, x, y, 8);
        x = x + panel_letter_width(letter);
    }
}
