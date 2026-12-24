/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d810.

extern int saved_screen;
extern int framebuffer;

void restore_pixel(int x, int y)
{
    char *screen_8;
    char *saved_n;
    int pixel;

    saved_n = (char *)saved_screen;
    screen_8 = (char *)framebuffer;
    pixel = y * 640 + x;
    screen_8[pixel] = saved_n[pixel];
}
