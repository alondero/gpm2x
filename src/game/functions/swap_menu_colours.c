/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040afc0.

extern int unused_0;
extern unsigned int framebuffer;

void swap_menu_colours(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom)
{
    int y;
    int j;
    unsigned char *pointer_6;
    int this_base;

    this_base = framebuffer;
    for (y = top; y < (bottom + sizeof(char) - 1); y = y + 1) {
        for (j = left; j < right; j = j + 1) {
            pointer_6 = (unsigned char *)(y * 5 * 0x80 + this_base + j);
            if (*pointer_6 == 0x3f) {
                *pointer_6 = (unsigned char *)0xe;
            }
            else if (*pointer_6 == 0xe) {
                *pointer_6 = (unsigned char *)0x3f;
            }
            else if (*pointer_6 == 10) {
                *pointer_6 = (unsigned char *)0xb;
            }
            else if (*pointer_6 == 0xb) {
                *pointer_6 = 10;
            }
        }
    }
}
