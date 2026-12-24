/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d850.

extern unsigned int saved_screen;
extern unsigned int framebuffer;

extern int saved_screen;
extern int framebuffer;

void restore_area(int x, int row, int width, int height)
{
    char *saved_2;
    char *screen;
    int the_offset;
    int k;

    saved_2 = (char *)saved_screen;
    screen = (char *)framebuffer;
    k = 0;
    the_offset = row * 0x280 + x;
    for (; height >= 0; height--) {
        for (k = width; k >= 0; k--) {
            screen[the_offset] = saved_2[the_offset];
            the_offset++;
        }
        the_offset += 0x27f;
        the_offset -= -(-width);
    }
}
