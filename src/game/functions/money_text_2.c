/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a63b0.

extern char currency_symbol;
extern char money_text_buffer_2[];
int format_money(char, int, int, int);

char *money_text_2(int amount)
{
    format_money(currency_symbol, money_text_buffer_2, "", amount);
    return money_text_buffer_2;
}
