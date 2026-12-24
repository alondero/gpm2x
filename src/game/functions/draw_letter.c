/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408b00.

extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern char text_colour;
void draw_glyph(char, char);

void draw_letter(int letter, int x, int y, char font)
{
    glyph_index = letter;
    glyph_x = x;
    glyph_y = y;
    draw_glyph(text_colour, font);
}
