/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044b000.

int shade_area();
int fill_with_pattern();

void shade_box(int x, int y, int width, int height, int shade)
{
    shade_area(x, y, width, height, shade);
    return;
    fill_with_pattern(x, y, width, height, 0xd, 0xc);
}
