/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bf350.

#include "supplier.h"
#include "team.h"

extern short race_index;
extern unsigned char season_number;
int add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
unsigned int raised_price(unsigned int price, int percent, unsigned int step);
int rand();

void raise_supplier_prices(void)
{
    int quality_3;
    int i;
    int roll_3;
    int this_uVarT;
    int roll_2;
    int quality_2;
    int security_adviser_j;
    int the_quality;
    int the_price;

    for (i = 0; i < 5; i++) {
        this_uVarT = fuel_suppliers[i].price;
        fuel_suppliers[i].price = raised_price(this_uVarT, 2, 0xfa);
        this_uVarT = tyre_suppliers[i].price;
        tyre_suppliers[i].price = raised_price(this_uVarT, 2, 0xfa);
    }
    security_adviser_j = (unsigned int)teams[0].security_adviser;
    quality_3 = security_firms[security_adviser_j].quality;
    the_quality = tyre_suppliers[(unsigned int)teams[0].tyre_supplier].quality;
    for (i = 0; i < 5; i++) {
        roll_3 = (rand() * 5) / 0x7fff;
        roll_2 = (rand() * 5) / 0x7fff;
        the_price = tyre_suppliers[roll_3].price;
        tyre_suppliers[roll_3].price = tyre_suppliers[roll_2].price;
        tyre_suppliers[roll_2].price = the_price;
        quality_2 = tyre_suppliers[roll_3].quality;
        tyre_suppliers[roll_3].quality = tyre_suppliers[roll_2].quality;
        tyre_suppliers[roll_2].quality = quality_2;
    }
    for (i = 0; i < 5; i++) {
        roll_3 = (rand() * 5) / 0x7fff;
        roll_2 = (rand() * 5) / 0x7fff;
        the_price = security_firms[roll_3].price;
        security_firms[roll_3].price = security_firms[roll_2].price;
        security_firms[roll_2].price = the_price;
        quality_2 = security_firms[roll_3].quality;
        security_firms[roll_3].quality = security_firms[roll_2].quality;
        security_firms[roll_2].quality = quality_2;
    }
    if ((season_number != 9) || (race_index != 0)) {
        if (security_adviser_j < 5) {
            if (quality_3 < security_firms[security_adviser_j].quality) {
                add_news(0x2a, 0, 0);
            }
            else if (security_firms[security_adviser_j].quality < quality_3) {
                add_news(0x2b, 0, 0);
            }
        }
        if (tyre_suppliers[(unsigned int)teams[0].tyre_supplier].quality != the_quality) {
            add_news(0x1e, 0, 0);
        }
    }
}
