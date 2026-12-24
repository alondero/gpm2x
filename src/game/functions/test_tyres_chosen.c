/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fb070.

#include "car.h"

extern unsigned int testing_car;
int draw_test_tyres(int redraw);
int reset_tyre_pressure(int car);

void test_tyres_chosen(char compound)
{
    if (compound != -1) {
        cars[testing_car].tyres[0].condition = 100;
        cars[testing_car].tyres[0].laps = 0;
        if (compound == 0) {
            cars[testing_car].tyres[0].compound = 9;
        }
        else {
            cars[testing_car].tyres[0].compound = 6;
        }
        cars[testing_car].tyre_set = 0;
        reset_tyre_pressure(testing_car);
    }
    draw_test_tyres(1);
}
