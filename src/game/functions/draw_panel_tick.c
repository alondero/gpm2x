/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040dd00.

extern unsigned char tick_cross_pictures;
extern unsigned int panel_y;
extern unsigned int panel_x;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_panel_tick(unsigned int picture, int row, int redraw)
{
    fill_area(panel_x + 0xb4, row * 0x30 + 0x1e + panel_y, 0x28, 0x24, 0xe);
    draw_picture(picture, panel_x + 0xb4, row * 0x30 + 0x1e + panel_y, 0x28, 0x24,
        &tick_cross_pictures);
    if (redraw != 0) {
        show_area(panel_x + 0xb4, row * 0x30 + 0x1e + panel_y, 0x28, 0x24);
    }
}
