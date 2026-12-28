/* Replaces src/game/functions/draw_text_field.c.
 *
 * Changed: when OPTION_VECTOR_UI is enabled, renders text input fields as crisp HD
 * sunken frosted glass boxes with scalable typography and cursor via hud.c. With only
 * OPTION_MODERN_FONTS, the box is the original one and hud.c draws the text and the cursor.
 * Either way hud.c places the cursor, because only the font knows how wide its letters are.
 */
#include "text_field.h"
#include "../hud_bridge.h"

extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int shade_area(int x, int y, int width, int height, int shade);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int strlen();

void draw_text_field(char *text, unsigned int flags)
{
    int left_8;
    unsigned int text_field_cursor_4;
    int the_width;
    int i;
    int offset_2;

    if (option(OPTION_VECTOR_UI)) {
        if ((flags & 0x100) != 0) {
            restore_area(text_field.left + 1, text_field.top, text_field.right - text_field.left,
                text_field.bottom - text_field.top);
        }
        hud_add_text_field(hud_current_window_handle(),
            text_field.left, text_field.top, text_field.right, text_field.bottom,
            (flags & 1) != 0, (flags & 0x80) == 0, (flags & 0x120) == 0,
            text, text_field.text_x, text_field.text_y,
            (flags & 4) != 0 ? (int)text_field.cursor : -1);
        text_colour = 0xb;
        if ((flags & 2) != 0) {
            refresh_area(text_field.left, text_field.top, text_field.right, text_field.bottom);
        }
        return;
    }

    i = text_field.top;
    if ((flags & 0x200) != 0) {
        offset_2 = 0x1c;
    }
    else {
        offset_2 = 0xe;
    }
    if ((flags & 0x100) != 0) {
        restore_area(text_field.left + 1, i, text_field.right - text_field.left,
            text_field.bottom - text_field.top);
    }
    else {
        if ((flags & 0x20) == 0) {
            shade_area(text_field.left + 1, text_field.top, text_field.right - text_field.left,
                text_field.bottom - text_field.top, 0x700);
        }
    }
    if ((flags & 0x80) == 0) {
        if ((flags & 1) != 0) {
            draw_line(text_field.left, text_field.top, text_field.right, text_field.top, 0xb);
            draw_line(text_field.right, text_field.top, text_field.right, text_field.bottom, 0xb);
            draw_line(text_field.right, text_field.bottom, text_field.left, text_field.bottom, 10);
            draw_line(text_field.left, text_field.bottom, text_field.left, text_field.top, 10);
        }
        else {
            draw_line(text_field.left, text_field.top, text_field.right, text_field.top, 10);
            draw_line(text_field.right, text_field.top, text_field.right, text_field.bottom, 10);
            draw_line(text_field.right, text_field.bottom, text_field.left, text_field.bottom, 0xb);
            draw_line(text_field.left, text_field.bottom, text_field.left, text_field.top, 0xb);
        }
    }
    if ((flags & 0x100) != 0) {
        restore_area(text_field.text_x, text_field.text_y + 0xc, text_field.right - text_field.left, 1);
    }
    else {
        if ((flags & 0x20) == 0) {
            shade_area(text_field.text_x, text_field.text_y, text_field.right - text_field.text_x, 1, 0x700);
        }
    }
    if (option(OPTION_MODERN_FONTS)) {
        hud_add_field_text(hud_current_window_handle(),
            text_field.left, text_field.top, text_field.right, text_field.bottom,
            text, text_field.text_x, text_field.text_y, (flags & 4) != 0 ? (int)text_field.cursor : -1);
        text_colour = 0xb;
        if ((flags & 2) != 0) {
            refresh_area(text_field.left, text_field.top, text_field.right, text_field.bottom);
        }
        return;
    }
    if ((flags & 4) != 0) {
        left_8 = text_field.text_x;
        text_field_cursor_4 = text_field.cursor;
        the_width = 0;
        while (0 < (int)text_field_cursor_4--) {
            left_8 = left_8 + label_letter_width(text[the_width++]);
        }
        if (strlen(text) <= text_field.cursor) {
            the_width = 5;
        }
        else {
            the_width = label_letter_width(text[text_field.cursor]);
        }
        draw_line(left_8, text_field.text_y + 0xc, the_width + left_8, text_field.text_y + 0xc, 0xb);
    }
    text_colour = 0xb;
    draw_text(text, text_field.text_x, text_field.text_y, 0);
    if ((flags & 2) != 0) {
        refresh_area(text_field.left, text_field.top, text_field.right, text_field.bottom);
    }
}
