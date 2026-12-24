/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00489940.

#include "car.h"

extern int unused_0;
unsigned int fuel_tank_laps(int car);

void limit_fuel(int car)
{
    cars[car].fuel_capacity = fuel_tank_laps(car);
    if ((int)cars[car].fuel_capacity <
        (int)((unsigned int)cars[car].fuel_to_add +
        (int)cars[car].fuel_laps)) {
        cars[car].fuel_laps =
            cars[car].fuel_capacity;
        cars[car].fuel_to_add = 0;
    }
}
