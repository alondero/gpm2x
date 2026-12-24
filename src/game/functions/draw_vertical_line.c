/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405280.

extern unsigned int framebuffer;
extern unsigned char glyph_index;

void draw_vertical_line(int x_2, int y_2, int length)
{
    int i;
    int y;
    char *this_position;

    this_position = (char *)framebuffer;
    i = x_2;
    y = y_2;
    this_position = this_position + (y * 0x280 + i);
    do {
        *this_position = glyph_index;
        this_position = this_position + 0x280;
        --length;
    } while (0 < length);
}
