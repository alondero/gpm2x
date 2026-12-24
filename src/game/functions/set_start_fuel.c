/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522300.

#include "car.h"
#include "team.h"

extern unsigned char session_type;
int fuel_tank_laps();
int laps_to_next_stop();

void set_start_fuel(int restored)
{
    int the_fuel_laps;
    int car;

    for (car = 0; car < 0x27; car++) {
        if (teams[cars[car].team].control == 1) {
            the_fuel_laps = 0;
            switch (session_type) {
            case 5:
                if (restored != 0) {
                    the_fuel_laps = 0;
                } else {
                    if (cars[car].fuel_laps <= 5) {
                        the_fuel_laps = fuel_tank_laps(car);
                    }
                }
                the_fuel_laps = laps_to_next_stop(car);
                break;
            case 4:
                if (cars[car].fuel_laps <= 5) {
                    the_fuel_laps = laps_to_next_stop(car);
                }
                break;
            case 1:
            case 3:
                the_fuel_laps = 5;
                break;
            case 2:
                the_fuel_laps = 5;
                break;
            }
            if (the_fuel_laps != 0) {
                cars[car].fuel_laps = (unsigned char)the_fuel_laps;
            }
        }
    }
}
