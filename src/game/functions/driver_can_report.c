/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00469520.

#include "driver.h"

int find_driver(unsigned int team, unsigned int seat);

unsigned int driver_can_report(unsigned int team, int seat)
{
    int index;

    if (seat == 2) {
        return 1;
    }
    index = find_driver(team, seat);
    if (index-- != 0 && drivers[index].experience >= 3) {
        return 1;
    }
    return 0;
}
