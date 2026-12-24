/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00489a20.

#include "car.h"
#include "chassis.h"

extern unsigned char fuel_tank_percentages[];
extern int percentage_of_race();

int fuel_tank_laps(int car)
{
    int the_result;

    the_result = percentage_of_race(fuel_tank_percentages[chassis[cars[car].team][cars[car].seat].part[10]]);
    return the_result;
}
