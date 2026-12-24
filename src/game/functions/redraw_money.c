/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a6300.

extern unsigned char currency_glyph;
int redraw_text(unsigned int text, int x, int y, unsigned int width, unsigned int font);
int format_money(char currency, char *text, char *prefix, unsigned int amount);
int memchr();

void redraw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y,
    unsigned int width, unsigned int font)
{
    unsigned char first_5[20];
    void *result;
    unsigned char text[120];

    result = memchr(first_5, 0, 100);
    format_money(currency_glyph, text, prefix, amount);
    redraw_text(text, x, y, width, font);
    return;
}
