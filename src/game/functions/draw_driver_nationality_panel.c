/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043fe10.

int draw_page_background(char background);
int draw_panel_title(int as_heading);
int draw_nationality(unsigned int picture, int redraw);

void draw_driver_nationality_panel(void)
{
    int i;

    draw_page_background(99);
    draw_panel_title(1);
    for (i = 0; i < 0x18; i = i + 1) {
        draw_nationality(i, 0);
    }
}
