/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046af70.

extern unsigned int ballast_marker_y;
extern unsigned int page_button_pictures;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_ballast_marker(int redraw)
{
    if (redraw != 0) {
        restore_area(8, 0xca, 0xe, 0xaa);
    }
    draw_picture(1, 8, ballast_marker_y, 0x10, 0xc, page_button_pictures + 0x9060);
    if (redraw != 0) {
        show_area(8, 0xca, 0xe, 0xaa);
    }
}
