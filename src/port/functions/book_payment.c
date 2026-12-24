/* Replaces src/game/functions/book_payment.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
unsigned int change_cash(int team, int amount);
int add_to_ledger(int team, int item, int amount);

int book_payment(unsigned int team, int item, int amount)
{
    add_to_ledger(team, item, amount);
    if (((item <= 9) || (item == 0x1c)) || (item == 0x1e)) {
        return change_cash(team, amount);
    }
    else {
        return change_cash(team, -amount);
    }
}
