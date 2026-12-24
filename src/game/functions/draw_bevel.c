/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407de0.

int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, int flags)
{
    if ((flags & 1) != 0) {
        draw_line(left, top, right, top, dark);
        draw_line(right, top, right, bottom + 1, light);
        draw_line(right, bottom, left, bottom, light);
        draw_line(left, bottom, left, top, dark);
    }
    else {
        draw_line(left, top, right, top, light);
        draw_line(right, top, right, bottom + 1, dark);
        draw_line(right, bottom, left, bottom, dark);
        draw_line(left, bottom, left, top, light);
    }
}
