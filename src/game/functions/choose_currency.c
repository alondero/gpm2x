/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043d670.

extern short currency_choice;
void set_currency_symbols();
void show_customise_game_panel();

void choose_currency(char currency)
{
    if (currency != -1) {
        currency_choice = currency;
        set_currency_symbols();
    }
    show_customise_game_panel();
}
