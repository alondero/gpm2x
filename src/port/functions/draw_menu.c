/* Replaces src/game/functions/draw_menu.c.
 *
 * Changed: when OPTION_MODERN_HUD is enabled, records each menu line rectangle for the
 * reactive HD dropdown menu and skips drawing the low-res menubox tiles to the framebuffer.
 * With OPTION_MODERN_FONTS alone, the underline of a hotkey is where that font has the letter.
 */
#include "popup.h"
#include "../hud_bridge.h"

extern unsigned int menu_last_line;
extern unsigned char text_colour;
extern unsigned int highlighted_line;
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int draw_menu_box(int x, int y, int tiles, int lines);
int draw_menu_separator(int x, unsigned int y, int tiles);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int save_menu_area(int x, int y, int right, int bottom);
int highlight_menu_line(int line);

void draw_menu(int x, int y, int tiles, unsigned int lines, char *text)
{
    int width_9;
    char *this_cursor;
    int the_ybase;
    int the_box;
    int length_7;
    char the_text[100];
    int xbase_3;
    char the_letter;
    int this_xcursor;
    int modern = option(OPTION_MODERN_HUD);

    this_cursor = text;
    xbase_3 = x + 10;
    the_ybase = y + 8;
    length_7 = 0;
    save_menu_area(x, y, tiles * 0x10 + x + 0x14, y + 200);
    text_colour = 10;
    menu_last_line = 0;
    for (the_box = 0; the_box < 0xf; the_box = the_box + 1) {
        menu_lines[the_box].left = 0;
        menu_lines[the_box].top = 0;
        menu_lines[the_box].right = 0;
        menu_lines[the_box].bottom = 0;
    }
    if (!modern) {
        draw_menu_box(x, y, tiles, lines);
    }
    y = the_ybase;
    the_box = 0;
    while (1) {
        if (*this_cursor == '@') break;
        if (*this_cursor == '~') {
            y = y - 1;
            if (!modern) {
                draw_menu_separator(x, y, tiles);
            }
            y = y + 0xb;
            this_cursor = this_cursor + 2;
        }
        else {
            if (*this_cursor != 0) {
                menu_lines[the_box].left = xbase_3 - 10;
                menu_lines[the_box].top = y;
                menu_lines[the_box].right = (xbase_3 - 10) + tiles * 0x10;
                menu_lines[the_box].bottom = y + 0xf;
                if (modern) {
                    hud_dropdown_set_row_rect(hud_main_window_handle(), the_box,
                        menu_lines[the_box].left, menu_lines[the_box].top,
                        menu_lines[the_box].right, menu_lines[the_box].bottom);
                }
                the_box = the_box + 1;
                length_7 = 0;
                this_xcursor = xbase_3;
                the_letter = *this_cursor;
                this_cursor = this_cursor + 1;
                while (the_letter != 0) {
                    if (the_letter == '&') {
                        width_9 = label_letter_width((unsigned int)(unsigned char)*this_cursor);
                        if (option(OPTION_MODERN_FONTS)) {
                            the_text[length_7++] = '\\'; /* draw_text underlines the letter where its font has it */
                            the_text[length_7++] = '&';
                        }
                        else if (!modern) {
                            draw_line(this_xcursor, y + 0xc, width_9 + this_xcursor, y + 0xc, 10);
                        }
                    }
                    else {
                        the_text[length_7] = the_letter;
                        length_7 = length_7 + 1;
                        this_xcursor = this_xcursor + label_letter_width((int)the_letter) + 1;
                    }
                    the_letter = *this_cursor;
                    this_cursor = this_cursor + 1;
                }
                the_text[length_7] = 0;
                if (!modern) {
                    draw_text(the_text, xbase_3, y, 7);
                }
                y = y + 0x10;
            }
            else {
                this_cursor = this_cursor + 1;
            }
        }
    }
    menu_last_line = the_box - 1;
    highlight_menu_line(highlighted_line);
}
