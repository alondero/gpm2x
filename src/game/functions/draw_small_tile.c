/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004090a0.

extern int framebuffer;
extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;

void draw_small_tile(unsigned char *pixels)
{
    int screen;
    char *this_screen;
    int i;
    int j;

    this_screen = (char *)framebuffer;
    if (glyph_x < 0) {
    }
    else {
        if (glyph_x + 8 > 0x27f) {
        }
        else {
            if (glyph_y < 0) {
            }
            else {
                if (glyph_y + 8 > 0x1cb) {
                }
                else {
                    pixels += glyph_index << 6;
                    this_screen += glyph_y * 0x280 + glyph_x;
                    screen = (int)this_screen;
                    for (j = 0; j < 8; j++) {
                        for (i = 0; i < 8; i++) {
                            if (*pixels == 0xf) {
                                *this_screen = text_colour;
                            }
                            else {
                                if (*pixels != 0) {
                                    *this_screen = *pixels;
                                }
                            }
                            pixels++;
                            this_screen++;
                        }
                        this_screen -= 8;
                        this_screen += 640;
                    }
                }
            }
        }
    }
}
