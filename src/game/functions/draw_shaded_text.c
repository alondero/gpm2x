/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00443340.

int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int shade_area(int x, int y, int width, int height, int shade);

void draw_shaded_text(unsigned int text, unsigned int x, unsigned int y, int width,
    unsigned int shade)
{
    int result;
    int height;

    result = text_width(text, 0);
    height = 0x10;
    shade_area(x, y, width, height, shade);
    width = result <= width ? width : result;
    draw_text(text, x, y, 0);
    return;
}
