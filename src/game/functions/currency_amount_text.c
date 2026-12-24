/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00474e00.

extern short currency_choice;
int sprintf();
int strcpy();

void currency_amount_text(int amount, char *text)
{
    char money[52];
    char this_currency;

    this_currency = '$';
    if (currency_choice == 1) {
        this_currency = -0x5d;
    }
    else if (currency_choice == 2) {
        this_currency = 'Y';
    }
    sprintf(money, "%c %ld", (int)this_currency, amount);
    strcpy(text, money);
}
