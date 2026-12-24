/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00430f10.

#include "sponsor.h"

extern unsigned int sponsor_money_total;
extern unsigned int sponsor_money_share;

void reset_sponsors(void)
{
    unsigned char *the_values[5];
    int the_index;

    the_index = 0;
    the_values[0] = (unsigned char *)0xcdfe60;
    the_values[1] = (unsigned char *)0x895440;
    the_values[2] = (unsigned char *)0x5b8d80;
    the_values[3] = (unsigned char *)0x2625a0;
    the_values[4] = (unsigned char *)0xb71b0;
    sponsor_money_share = (sponsor_money_total / 100) * 0x55;
    for (the_index = 0; the_index < 0x1a; the_index = the_index + 1) {
        sponsors[the_index].team = 0xe;
        sponsors[the_index].money_signed = 0;
        *(unsigned char **)(&sponsors[the_index].budget) =
            the_values[sponsors[the_index].wealth];
        sponsors[the_index].money_left =
            sponsors[the_index].budget;
    }
}
