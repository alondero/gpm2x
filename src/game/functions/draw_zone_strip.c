/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1880.

extern unsigned char zone_colours[];
int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void draw_zone_strip(void)
{
    int x;
    int index_2;
    int y;

    index_2 = 0;
    x = 0x17;
    y = 0xac;
    for (; index_2 < 0x10e; index_2 = index_2 + 1) {
        draw_line(x, y, x, 0xb6, (unsigned int)(unsigned char)zone_colours[index_2]);
        x = x + 1;
    }
}
