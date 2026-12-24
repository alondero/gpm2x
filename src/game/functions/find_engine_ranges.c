/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00431780.

#include "engine.h"

extern int horsepower_range;
extern int lowest_engine_weight;
extern int engine_weight_range;
extern int lowest_horsepower;

void find_engine_ranges(void)
{
    int lightest;
    int highest_weight;
    int n;
    int weakest;
    int most_power;

    n = 0;
    weakest = 0x2710;
    most_power = 0;
    lightest = 0x2710;
    highest_weight = 0;
    for (; n < 0x10; n++) {
        most_power = engines[n].horsepower > most_power ? engines[n].horsepower : most_power;
        weakest = engines[n].horsepower < weakest ? engines[n].horsepower : weakest;
        highest_weight = engines[n].weight > highest_weight ? engines[n].weight : highest_weight;
        lightest = engines[n].weight < lightest ? engines[n].weight : lightest;
    }
    lowest_horsepower = weakest;
    horsepower_range = most_power - weakest;
    lowest_engine_weight = lightest;
    engine_weight_range = highest_weight - lightest;
}
