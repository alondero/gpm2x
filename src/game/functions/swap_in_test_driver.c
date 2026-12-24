/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050c190.

#include "car.h"
#include "driver.h"

int find_driver();
void load_car_speeds();

void swap_in_test_driver(int car)
{
    if (drivers[car].seat == 2) {
        car = 0x4e;
    } else {
        car = find_driver(drivers[car].team, 2);
        if (car != 0) {
            cars[car].driver = (short)(car - 1);
        } else {
            cars[car].driver = 0x4e;
        }
    }
    if (car == 0x4e) {
        return;
    }
    cars[car].driver = (short)car;
    cars[car].qualifying_minutes = 0x270f;
    cars[car].qualifying_seconds = 0x270f;
    cars[car].qualifying_fraction = 0x270f;
    cars[car].grid_slot = 0;
    load_car_speeds();
}
