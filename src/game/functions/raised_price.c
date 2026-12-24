/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1d00.

unsigned int raised_price(unsigned int price, int percent, unsigned int step)
{
    price = (percent + 100) * price;
    price = price / 100;
    if ((1 < step) && ((price / step) * step != price)) {
        price = (price / step + 1) * step;
    }
    return price;
}
