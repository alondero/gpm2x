/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a63f0.

extern char currency_glyph;
extern char money_text_buffer[];
int format_money(char, int, int, int);

char *prefixed_money_text(int prefix, int amount)
{
    format_money(currency_glyph, money_text_buffer, prefix, amount);
    return money_text_buffer;
}
