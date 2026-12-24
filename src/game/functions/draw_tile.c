/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408fa0.

extern int framebuffer;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;

void draw_tile(unsigned char *pictures)
{
    int screen;
    char *this_screen;
    int i;
    int j;

    this_screen = (char *)framebuffer;
    if (glyph_x < 0) {
    }
    else {
        if (glyph_x + 0x10 > 0x27f) {
        }
        else {
            if (glyph_y < 0) {
            }
            else {
                if (glyph_y + 0x10 > 0x1cb) {
                }
                else {
                    pictures += glyph_index << 8;
                    this_screen += glyph_y * 0x280 + glyph_x;
                    screen = (int)this_screen;
                    for (j = 0; j < 0x10; j++) {
                        for (i = 0; i < 0x10; i++) {
                            if (*pictures != 0) {
                                *this_screen = *pictures;
                            }
                            pictures++;
                            this_screen++;
                        }
                        this_screen -= 16;
                        this_screen += 640;
                    }
                }
            }
        }
    }
}
