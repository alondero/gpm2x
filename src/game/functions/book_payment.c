/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475390.

unsigned int change_cash(int team, int amount);
int add_to_ledger(int team, int item, int amount);

void book_payment(unsigned int team, int item, int amount)
{
    add_to_ledger(team, item, amount);
    if (((item <= 9) || (item == 0x1c)) || (item == 0x1e)) {
        change_cash(team, amount);
        return;
    }
    else {
        change_cash(team, -amount);
        return;
    }
}
