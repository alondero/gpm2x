/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e590.

#include "sponsor.h"
#include "team.h"

extern int interest_wanted[];
extern int zone_class[];

unsigned int sponsor_offer(int team, int sponsor, int zone)
{
    int the_weights[5] = {0x2d, 0x19, 0xf, 10, 5};
    int this_dead;
    unsigned int the_percent;
    unsigned int the_value;
    int the_team;

    the_team = 0;
    this_dead = 0;
    the_value = (unsigned int)(the_weights[zone_class[zone]] *
        sponsors[sponsor].budget) / 100;
    if (sponsors[sponsor].money_left < the_value) {
        the_value = 0;
    }
    if (interest_wanted[sponsors[sponsor].wealth] == 0) {
        the_percent = 100;
    }
    else {
        the_percent = ((unsigned int)teams[team].sponsor_interest[sponsor] * 100) /
            interest_wanted[sponsors[sponsor].wealth];
        the_percent = the_percent < 100 ? the_percent : 100;
    }
    if ((teams[the_team].scenario == 3) && (the_percent < 10)) {
        the_percent = 10;
    }
    the_value = the_value * the_percent;
    the_value = the_value / 100;
    the_value = the_value + (sponsor / 10) * 1000;
    the_value = the_value / 1000;
    the_value = the_value * 1000;
    the_value = sponsors[sponsor].money_left < the_value ?
        sponsors[sponsor].money_left : the_value;
    return the_value;
}
