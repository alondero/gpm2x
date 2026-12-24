/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1d60.

unsigned int discounted_price(unsigned int price, int discount, unsigned int step)
{
    price = (100 - discount) * price;
    price = price / 100;
    if ((1 < step) && ((price / step) * step != price)) {
        price = (price / step + 1) * step;
    }
    return price;
}
