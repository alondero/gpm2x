/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047b040.

#include "team.h"

int sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
unsigned int sponsor_offer(int team, int sponsor, int zone);

unsigned int offer_to_sponsor(int sponsor, int team, unsigned int slot, int amount, int races)
{
    int offer;

    teams[team].sponsor_offers[sponsor]++;
    if (sponsor_is_available(team, sponsor, 0x10) == 0) {
        return 0;
    }
    offer = sponsor_offer(team, sponsor, slot);
    if (amount / races <= offer >> 4) {
        sign_sponsor(sponsor, team, slot, amount, races);
        return 1;
    }
    else {
        return 0;
    }
}
