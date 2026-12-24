/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004290b0.

#include "rules.h"
#include "driver.h"

extern unsigned char page_text;
extern short race_index;
int atoi();

unsigned int contract_length_is_allowed(int driver)
{
    int entered;
    unsigned int contract_races_left;

    entered = atoi(&page_text + 0x64);
    if (driver >= 0) {
        contract_races_left = (unsigned int)drivers[driver].contract_races_left;
    }
    else {
        contract_races_left = 0;
    }
    if ((int)(rules.races_in_season + 1) < (int)((int)race_index + contract_races_left)) {
        return 1;
    }
    if ((int)((unsigned int)rules.races_in_season + (unsigned int)rules.races_in_season) < (int)(race_index + entered + contract_races_left)) {
        return 0;
    }
    return 1;
value_done:
    ;
}
