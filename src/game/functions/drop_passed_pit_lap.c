/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005207e0.

#include "car.h"
#include "team.h"

void drop_passed_pit_lap(int car)
{
    int i;
    unsigned int t;

    if (teams[cars[car].team].control == 0) {
        for (i = 0; i < 4; i = i + 1) {
            t = (unsigned int)cars[car].pit_lap[i];
            if (t == 0xff) break;
            if (cars[car].pit_lap[i] >
                cars[car].lap) break;
        }
        if ((t != 0xff) &&
            ((int)(t - cars[car].lap) <= 0xa)) {
            for (; i < 3; i = i + 1) {
                cars[car].pit_lap[i] =
                    cars[car].pit_lap[i + 1];
            }
            cars[car].pit_lap[3] = 0xff;
        }
    }
}
