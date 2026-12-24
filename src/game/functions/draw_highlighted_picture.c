/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00409550.

extern int framebuffer;

void draw_highlighted_picture(int picture, int x, int y, int width, int height, unsigned char *pictures)
{
    int screen;
    char *this_screen;
    int i;
    int j;

    this_screen = (char *)framebuffer;
    if (x < 0) {
    }
    else {
        if (width + x > 0x27f) {
        }
        else {
            if (y < 0) {
            }
            else {
                if (height + y > 0x1cb) {
                }
                else {
                    pictures += height * width * picture;
                    this_screen += y * 0x280 + x;
                    screen = (int)this_screen;
                    for (j = 0; height > j; j++) {
                        for (i = 0; width > i; i++) {
                            if (*pictures == 0xe) {
                                *this_screen = 0xb;
                            }
                            else {
                                if (*pictures != 0) {
                                    *this_screen = *pictures;
                                }
                            }
                            pictures++;
                            this_screen++;
                        }
                        this_screen -= width;
                        this_screen += 640;
                    }
                }
            }
        }
    }
}
