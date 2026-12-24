/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408ea0.

extern int framebuffer;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void draw_letter_pixels(unsigned char *picture, char colour, int width, int height)
{
    int screen;
    int j;
    int glyph_x_p;
    int unread_a;
    int k;
    char colour_5;
    char *screen_2;

    screen_2 = (char *)framebuffer;
    unread_a = glyph_x;
    colour_5 = colour;
    picture += (int)((unsigned int)glyph_index * width) * height;
    screen_2 += glyph_y * 0x280 + glyph_x;
    screen = (int)screen_2;
    for (k = 0; k < height; k++) {
        glyph_x_p = glyph_x;
        for (j = 0; j < width && glyph_x_p < 0x280; j++) {
            if (*picture == 0xf) {
                *screen_2 = colour_5;
            }
            else {
                if (*picture != 0) {
                    *screen_2 = *picture;
                }
            }
            picture++;
            screen_2++;
        }
        screen_2 -= width;
        screen_2 += 640;
    }
}
