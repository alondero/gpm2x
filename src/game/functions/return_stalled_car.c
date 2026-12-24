/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051f690.

#include "car.h"

extern int car_is_stalled_on_grid;
extern int stalled_grid_car;
extern signed char car_has_stalled[];
extern unsigned short grid_slots[];
void put_car_in_pit();

void return_stalled_car(void)
{
    int car;
    int slot_field;

    car_is_stalled_on_grid = 0;
    for (car = 0; car < 0x27; car++) {
        if (car_has_stalled[car] == 1) {
            car_is_stalled_on_grid = 1;
            stalled_grid_car = car;
            cars[car].state = CAR_IN_PIT;
            cars[car].stop_counter = 0x10e;
            slot_field = 0x82;
            cars[car].track_position = grid_slots[slot_field];
            slot_field++;
            put_car_in_pit(car, 0xa);
            cars[car].laps_since_pit = 1;
            cars[car].lap = 1;
        }
    }
}
