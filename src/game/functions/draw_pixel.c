/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004051f0.

extern int framebuffer;
extern char glyph_index;

void draw_pixel(int x, int y)
{
    char *screen;
    int x_2;
    int this_y;

    screen = (char *)framebuffer;
    x_2 = x;
    this_y = y;
    screen += this_y * 640 + x_2;
    *screen = (char *)glyph_index;
}
