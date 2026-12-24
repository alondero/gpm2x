/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004039a0.

extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern int letter_width(char, int);
extern int draw_line();
extern int draw_glyph(char, int);

int draw_text(unsigned char *text, int x, int y, int font)
{
    int this_flag;
    int the_left;
    int i;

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
