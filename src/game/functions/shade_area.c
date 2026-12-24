/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00409ad0.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int saved_screen;
extern char shading[];
extern int framebuffer;

void shade_area(int x, int y, int width, int height, int shade)
{
    int i;
    int unread_a;
    unsigned char *the_saved;
    char *screen_2;
    int j;

    unread_a = 0;
    the_saved = (unsigned char *)saved_screen;
    screen_2 = (char *)framebuffer;
    the_saved += y * 0x280 + x;
    screen_2 += y * 0x280 + x;
    for (j = 0; j < height; j++) {
        for (i = 0; i < width; i++) {
            *screen_2 = shading[*the_saved + shade];
            the_saved++;
            screen_2++;
        }
        the_saved += 640;
        the_saved -= width;
        screen_2 += 640;
        screen_2 -= width;
    }
}
