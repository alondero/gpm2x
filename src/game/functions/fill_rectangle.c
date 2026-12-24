/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407da0.

int draw_line(int left, int top, int right, int bottom, unsigned int colour);

void fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour)
{
    for (; top <= bottom; top = top + 1) {
        draw_line(left, top, right, top, colour);
    }
}
