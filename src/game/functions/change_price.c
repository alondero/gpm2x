/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1dc0.

unsigned int raised_price(unsigned int price, int percent, unsigned int step);
unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int change_price(unsigned int price, int percent, unsigned int step)
{
    if (percent >= 0) {
        price = raised_price(price, percent, step);
    }
    else {
        price = discounted_price(price, -percent, step);
    }
    return price;
}
