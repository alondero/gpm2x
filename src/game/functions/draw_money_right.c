/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a6230.

extern unsigned char currency_glyph;
int draw_text();
int text_width(int text, unsigned int font);
int format_money(char currency, char *text, char *prefix, unsigned int amount);

void draw_money_right(unsigned int prefix, unsigned int amount, int right, unsigned int y,
    unsigned int font)
{
    unsigned char text [120];

    format_money(currency_glyph, text, prefix, amount);
    draw_text(text, right - text_width(text, font), y, font);
    return;
}
