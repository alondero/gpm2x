/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b350.

#include "driver.h"
#include "team.h"

int driver_is_known(int driver)
{
    if (drivers[driver].experience != 0) {
        return 1;
    }
    if (drivers[driver].races != 0) {
        return 1;
    }
    if ((drivers[driver].team < 0xd) &&
        (teams[(unsigned int)drivers[driver].team].control != 2)) {
        return 1;
    }
    return 0;
}
