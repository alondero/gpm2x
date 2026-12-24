/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402fb0.

extern int framebuffer;
extern char screen_bitmap[];
void fill_bitmap_row();

void draw_test_pattern(void)
{
    char *screen;
    int i;
    int j;

    screen = (char *)framebuffer;
    for (j = 0xa; j < 0xf6; j++) {
        for (i = 0; i < 0x27e; i++) {
            *screen = (char *)(char)j;
            screen++;
        }
        screen += 2;
    }
    for (j = 0xa; j < 0xe8; j++) {
        for (i = 0; i < 0x27e; i++) {
            *screen = (char *)(char)j;
            screen++;
        }
        screen += 2;
    }
    fill_bitmap_row(screen_bitmap, framebuffer, 0, 0xff);
    fill_bitmap_row(screen_bitmap, framebuffer, 2, 0xff);
    fill_bitmap_row(screen_bitmap, framebuffer, 6, 0xff);
    fill_bitmap_row(screen_bitmap, framebuffer, 0x47, 0xff);
    fill_bitmap_row(screen_bitmap, framebuffer, 0x1ca, 0xff);
}
