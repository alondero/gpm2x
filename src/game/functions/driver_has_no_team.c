/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b2c0.

#include "driver.h"
#include "team.h"

unsigned int driver_has_no_team(unsigned int driver)
{
    if ((drivers[driver].team >= 0xd) ||
        (teams[(unsigned int)drivers[driver].team].control == 2)) {
        return 1;
    } else {
        return 0;
    }
}
