/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00429720.

#include "driver.h"

unsigned int driver_can_be_approached(int driver)
{
    if (0xe <= drivers[driver].team) {
        return 1;
    }
    if (8 < drivers[driver].contract_races_left) {
        return 0;
    }
    return 1;
}
