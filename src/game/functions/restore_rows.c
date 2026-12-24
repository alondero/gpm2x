/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407ee0.

extern unsigned int saved_screen;
extern unsigned int framebuffer;
int memcpy();

void restore_rows(int top, int bottom)
{
    int saved;
    int this_rows;
    int this_destination;

    saved = saved_screen;
    this_destination = framebuffer;
    this_rows = bottom - top;
    saved = top * 0x280 + saved_screen;
    this_destination = top * 0x280 + framebuffer;
    memcpy((void *)this_destination, (void *)saved, this_rows * 0x280);
}
