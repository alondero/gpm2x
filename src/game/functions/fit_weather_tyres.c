/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004870a0.

#include "car.h"

int compound_for_weather();

void fit_weather_tyres(int car)
{
    cars[car].tyres[0].compound = compound_for_weather();
    cars[car].tyres[0].condition = 100;
    cars[car].tyres[0].laps = 0;
    cars[car].tyre_set = 0;
}
