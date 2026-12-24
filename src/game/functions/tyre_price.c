/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f0f30.

#include "supplier.h"

unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int tyre_price(int supplier, int races)
{
    int price;
    int the_scaled;

    the_scaled = (races - 8) / 8 * 5;
    price = tyre_suppliers[supplier].price;
    price = discounted_price(price, the_scaled, 0xfa);
    return price;
}
