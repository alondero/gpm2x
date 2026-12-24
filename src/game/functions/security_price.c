/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f2d30.

#include "supplier.h"

unsigned int discounted_price(unsigned int price, int discount, unsigned int step);

unsigned int security_price(int supplier, int races)
{
    unsigned int price;
    int the_scaled;

    the_scaled = (races - 8) / 4 * 2;
    price = security_firms[supplier].price;
    price = discounted_price(price, the_scaled, 0xfa);
    return price;
}
