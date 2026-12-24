/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ca80.

#include "car.h"

void wear_in_tyres();

void fit_new_tyres(int car, int compound, int wear_in)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (cars[car].tyres[i].compound == 0 || compound == 6) {
            if (compound == 6) {
                i = 7;
            }
            cars[car].tyres[i].compound = compound;
            cars[car].tyre_set = i;
            cars[car].tyres[i].laps = 0;
            cars[car].tyres[i].condition = 100;
            if (wear_in != 0) {
                wear_in_tyres(car);
            }
            break;
        }
    }
}
