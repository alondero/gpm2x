/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00412760.

extern int saved_screen;
extern int framebuffer;
int memcpy();

void restore_screen()
{
    int saved_2;
    int screen;

    saved_2 = saved_screen;
    screen = framebuffer;
    memcpy(screen, saved_2, 0x47b80);
}
