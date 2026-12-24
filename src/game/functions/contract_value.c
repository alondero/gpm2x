/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00418e90.

#include "driver.h"

int contract_value(int driver)
{
    int salary;

    if (drivers[driver].contract_races == drivers[driver].contract_races_left) {
        salary = drivers[driver].salary;
    }
    else {
        salary = (drivers[driver].salary /
            (unsigned int)drivers[driver].contract_races) *
            (unsigned int)drivers[driver].contract_races_left;
    }
    return salary;
}
