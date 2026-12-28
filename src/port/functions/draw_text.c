/* Replaces src/game/functions/draw_text.c.
 *
 * Changed: when OPTION_MODERN_FONTS is enabled, records text for native-resolution
 * antialiased TrueType rendering in hud.c while returning the exact original x advance
 * so all caller layouts remain identical. Strings containing special icon bytes
 * (0x80..0x83, the stars of a rating) fall back to the original bitmap glyph renderer, or become drawn
 * stars with OPTION_VECTOR_UI.
 */
#include "../button_icons.h"
#include "../hud_bridge.h"

extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern int letter_width(char, int);
extern int draw_line();
extern int draw_glyph(char, int);

static int has_special_glyphs(const unsigned char *s)
{
    while (*s != 0) {
        if (*s >= 0x80 && *s <= 0x83) {
            return 1;
        }
        s++;
    }
    return 0;
}

int draw_text(unsigned char *text, int x, int y, int font)
{
    int this_flag;
    int the_left;
    int i;

    if (font == 0 && text != 0 && draw_rating(text, x, y)) {
        for (; *text != 0; text++) {
            x += letter_width((char)*text, font);
        }
        return x;
    }
    if (option(OPTION_MODERN_FONTS) && text != 0 && !has_special_glyphs(text)) {
        char line[256];
        int len = 0;
        int line_x = x;
        int line_w = 0;
        int underline = -1;
        unsigned char *p = text;

        i = x;
        while (*p != 0) {
            if (*p == 0x7e) {
                if (len > 0) {
                    line[len] = 0;
                    hud_add_text(hud_current_window_handle(), line, line_x, y, line_w, font,
                                 (unsigned char)text_colour, underline);
                    len = 0;
                    line_w = 0;
                    underline = -1;
                }
                y += 0xf;
                x = i;
                line_x = i;
                p++;
                if (*p == 0) {
                    break;
                }
                continue;
            }
            if (*p == 0x5c && p[1] == 0x26) {
                underline = len;
                p += 2;
                if (*p == 0) {
                    break;
                }
            }
            if (len < (int)sizeof(line) - 1) {
                line[len++] = (char)*p;
            }
            {
                int adv = letter_width((char)*p, font);
                x += adv;
                line_w += adv;
            }
            p++;
        }
        if (len > 0) {
            line[len] = 0;
            hud_add_text(hud_current_window_handle(), line, line_x, y, line_w, font,
                         (unsigned char)text_colour, underline);
        }
        return x;
    }

    i = x;
    while (*text != 0) {
        the_left = x;
        this_flag = 0;
        if (*text == 0x7e) {
            y += 0xf;
            text++;
            x = i;
            if (*text == 0) {
                break;
            }
        }
        else {
            if (*text == 0x5c && text[1] == 0x26) {
                this_flag = 1;
                text += 2;
            }
        }
        glyph_x = x;
        glyph_y = y;
        glyph_index = *text - 0x20;
        switch (font) {
        case 9:
        case 0xa:
            draw_glyph(text_colour, font);
            break;
        case 1:
            draw_glyph(text_colour, 0);
            glyph_x++;
            draw_glyph(text_colour, 0);
            break;
        case 3:
            glyph_x++;
            glyph_y++;
            draw_glyph(0xa, 0);
            glyph_x++;
            glyph_y++;
            draw_glyph(text_colour, 0);
            break;
        case 0xb:
            glyph_x--;
            glyph_y--;
            draw_glyph(0xa, 0);
            glyph_x += 2;
            draw_glyph(0xa, 0);
            glyph_y += 2;
            draw_glyph(0xa, 0);
            glyph_x--;
            draw_glyph(0xa, 0);
            draw_glyph(0xa, 0);
            glyph_y--;
            draw_glyph(0xa, 0);
            glyph_y--;
            draw_glyph(0xa, 0);
            glyph_y += 2;
            glyph_y--;
            draw_glyph(text_colour, 0);
            break;
        case 6:
            draw_glyph(text_colour, 5);
            break;
        case 4:
            draw_glyph(text_colour, 5);
            glyph_x++;
            draw_glyph(text_colour, 5);
            break;
        case 5:
            glyph_x--;
            glyph_y--;
            draw_glyph(0xa, 5);
            glyph_x++;
            glyph_y++;
            draw_glyph(text_colour, 5);
            break;
        case 7:
            draw_glyph(text_colour, 2);
            break;
        case 2:
            draw_glyph(text_colour, 1);
            break;
        case 8:
            draw_glyph(text_colour, 7);
            break;
        default:
            draw_glyph(text_colour, 0);
            break;
        }
        x += letter_width(*text, font);
        if (this_flag != 0) {
            draw_line(the_left, y + 0xc, x, y + 0xc, text_colour);
        }
        text++;
    }
    return x;
}
