/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441aa0.

extern unsigned char * ability_names[];
extern unsigned char * long_rating_bars[];
extern unsigned int chosen_value;
int draw_text(unsigned char *text, int x, int y, int font);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_quality_rating_row(int row, int redraw)
{
    if (redraw != 0) {
        shade_area(200, row * 0x12 + 100, 100, 0x10, 0x700);
    }
    if (row == chosen_value) {
        draw_text(long_rating_bars[row], 200, row * 0x12 + 100, 0);
    }
    else {
        draw_text(ability_names[row], 200, row * 0x12 + 100, 0);
    }
    if (redraw != 0) {
        show_area(200, row * 0x12 + 100, 100, 0x10);
    }
}
