/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00417310.

#include "team.h"

int driver_will_not_talk(int team, int driver)
{
    unsigned char *entry;

    entry = &teams[team].driver_talks[driver];
    if (!((int)*entry < 5)) {
        return 0;
    }
    else {
        return 1;
    }
}
