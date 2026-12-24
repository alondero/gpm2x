/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411410.

int shade_area(int x, int y, int width, int height, int shade);

void draw_split(int x, int width)
{
    if (7 < x) {
        x = x - 7;
    }
    shade_area(x, 0, 1, 0x1cb, 0);
    shade_area(x + 1, 0, 5, 0x1cb, 0x100);
    shade_area(x + 6, 0, 1, 0x1cb, 0);
    shade_area(x + 7, 0, width, 0x1cb, 0x400);
    x = x + width + 7;
    shade_area(x, 0, 1, 0x1cb, 0x600);
    shade_area(x + 1, 0, 5, 0x1cb, 0x500);
    shade_area(x + 6, 0, 1, 0x1cb, 0x600);
}
