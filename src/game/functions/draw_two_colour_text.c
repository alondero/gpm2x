/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a4260.

extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_two_colour_text(int text, unsigned int text_2, unsigned char colour, unsigned char colour_2, unsigned int x, unsigned int y, unsigned int font)
{
    text_colour = colour;
    x = draw_text(text, x, y, font) + 3;
    text_colour = colour_2;
    draw_text(text_2, x, y, font);
    return;
}
