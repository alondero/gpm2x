/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004428f0.

extern unsigned char chosen_circuit;
extern int framebuffer;
extern int draw_outline();
extern int show_area();

void draw_chosen_circuit(int redraw)
{
    int chosen_circuit_j;
    int n;
    int offset;
    int x_9;
    int the_screen;
    int unread;
    unsigned char *screen_pixel;
    int i;
    int y_j;

    chosen_circuit_j = chosen_circuit;
    x_9 = chosen_circuit_j % 5 * 0x51 + 0x21;
    y_j = (chosen_circuit_j / 5 & 3) * 0x64 + 0x32;
    unread = 0;
    the_screen = framebuffer;
    offset = y_j * 0x280 + x_9;
    draw_outline(x_9 - 4, y_j - 4, 0x48, 0x48, 0xb);
    draw_outline(x_9 - 2, y_j - 2, 0x44, 0x44, 0xb);
    draw_outline(x_9 - 1, y_j - 1, 0x42, 0x42, 0xa);
    draw_outline(x_9 - 3, y_j - 3, 0x46, 0x46, 0xa);
    screen_pixel = (unsigned char *)(offset + the_screen);
    for (n = 0; n < 0x40; n++) {
        for (i = 0; i < 0x40; i++) {
            if (*screen_pixel == 0x23) {
                *screen_pixel = 0xb;
            }
            screen_pixel++;
        }
        screen_pixel -= 64;
        screen_pixel += 640;
    }
    if (redraw != 0) {
        show_area(x_9 - 4, y_j - 4, 0x48, 0x48);
    }
}
