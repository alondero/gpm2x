/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040ee70.

extern unsigned char text_colour;
int draw_toolbar_icon_row(int row, int redraw);

void draw_toolbar_icon_list(void)
{
    int i;

    text_colour = 0xb;
    for (i = 0; i < 0x2a; i = i + 1) {
        draw_toolbar_icon_row(i, 0);
    }
    text_colour = 10;
}
