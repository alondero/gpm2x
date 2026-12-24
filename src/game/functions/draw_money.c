/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a61e0.

extern char currency_glyph;
int draw_text(unsigned char *text, int x, int y, int font);
int format_money(char currency, char *text, char *prefix, unsigned int amount);

void draw_money(int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font)
{
    unsigned char text [120];

    format_money(currency_glyph, text, prefix, amount);
    draw_text(text, x, y, font);
    return;
}
