/* Replaces src/game/functions/draw_big_letters.c.
 *
 * Changed: when OPTION_MODERN_FONTS is enabled, draws crisp HD pit-board red banner
 * lettering instead of low-resolution bitmap letter tiles.
 */
#include "../hud_bridge.h"

extern int graphics_buffer;
extern int draw_picture();
extern int upper_case();
extern int strcpy();

static int big_letter_spacing(unsigned char ch)
{
    switch (ch) {
    case 0x57: return 0x14;
    case 0x4d: case 0x58: return 0x13;
    case 0x59: return 0x12;
    case 0x34: case 0x41: return 0x11;
    case 0x4a: case 0x4b: case 0x4e: return 0x10;
    case 0x52: case 0x56: case 0x5a: return 0xf;
    case 0x4f: case 0x51: case 0x54: case 0xf3: return 0xe;
    case 0x45: case 0xe9: case 0x46: case 0x4c: return 0xb;
    case 0x31: return 8;
    case 0x2d: case 0x49: return 6;
    case 0x20: return 0xa;
    default: return 0xd;
    }
}

void draw_big_letters(int text, int x, int y)
{
    char the_text[40];
    char the_picture;
    int text_2;
    int spacing;

    strcpy((int)the_text, text);
    upper_case((int)the_text);

    if (option(OPTION_MODERN_FONTS)) {
        int total_w = 0;
        int i;
        for (i = 0; the_text[i] != 0; i++) {
            total_w += big_letter_spacing((unsigned char)the_text[i]);
        }
        if (total_w > 0) {
            hud_add_pitboard_text(hud_current_window_handle(), the_text, x, y, total_w + 6, 0x10);
        }
        return;
    }

    text_2 = (int)the_text;
    while ((the_picture = *(char *)(text_2++)) != 0) {
        switch ((unsigned char)the_picture) {
        case 0x57:
            spacing = 0x14;
            break;
        case 0x4d:
        case 0x58:
            spacing = 0x13;
            break;
        case 0x59:
            spacing = 0x12;
            break;
        case 0x34:
        case 0x41:
            spacing = 0x11;
            break;
        case 0x4a:
        case 0x4b:
        case 0x4e:
            spacing = 0x10;
            break;
        case 0x52:
        case 0x56:
        case 0x5a:
            spacing = 0xf;
            break;
        case 0x4f:
        case 0x51:
        case 0x54:
            spacing = 0xe;
            break;
        case 0xf3:
            the_picture = 0x4f;
            spacing = 0xe;
            break;
        case 0x45:
        case 0xe9:
            the_picture = 0x45;
        case 0x46:
        case 0x4c:
            spacing = 0xb;
            break;
        case 0x31:
            spacing = 8;
            break;
        case 0x2d:
        case 0x49:
            spacing = 6;
            break;
        case -0x24:
            the_picture = 0x55;
            spacing = 0xd;
            break;
        case 0x20:
            spacing = 0xa;
            break;
        default:
            spacing = 0xd;
        }
        if (the_picture >= 0x41) {
            the_picture = the_picture - 0x41;
        }
        else {
            if (the_picture >= 0x30 && the_picture <= 0x39) {
                the_picture = the_picture - 0x16;
            }
            else {
                the_picture = 0x24;
            }
        }
        draw_picture(the_picture, x, y, 0x14, 0x10, graphics_buffer);
        x += spacing;
    }
}
