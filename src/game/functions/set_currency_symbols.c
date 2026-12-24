/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043d790.

extern char currency_symbol;
extern char currency_glyph;
extern short currency_choice;

void set_currency_symbols(void)
{
    switch ((int)currency_choice) {
    case 0:
        currency_glyph = 0x24;
        currency_symbol = 0x24;
        break;
    case 1:
        currency_glyph = 0x7b;
        currency_symbol = 0xa3;
        break;
    case 2:
        currency_glyph = 0x7c;
        currency_symbol = 0xa5;
        break;
    }
}
