/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050cbb0.

#include "car.h"

int rand();

void wear_in_tyres(int car)
{
    struct tyre_set *tyre_set;

    tyre_set = &cars[car].tyres[cars[car].tyre_set];
    tyre_set->laps = 3;
    tyre_set->condition = rand() * 10 / 0x7fff + 0x23;
}
