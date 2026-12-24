/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044af20.

int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int shade_box(unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int shade);

void draw_box(int x, int y, int width, int height, int style)
{
    unsigned int light;
    unsigned int dark;
    switch (style) {
    case 0:
        dark = 0xb;
        light = 10;
        style = 0x700;
        break;
    case 1:
        dark = 0x14;
        light = 10;
        style = 0x700;
        break;
    case 3:
        dark = 0xb;
        light = 10;
        style = 0x700;
        break;
    }
    shade_box(x, y, width, height, style);
    draw_bevel(x, y, width + x, height + y, dark, light, 0);
}
