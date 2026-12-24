/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00520490.

#include "car.h"

void compare_lap_zones(unsigned int faster, int car)
{
    int the_best_result[5];
    int lap_average[5];
    int lap_total[5];
    int this_best_totals[5];
    int best_count[5];
    int lap_counts[5];
    int lap_zone;
    int sample_o;

    for (sample_o = 0; sample_o < 5; sample_o = sample_o + 1) {
        this_best_totals[sample_o] = 0;
        lap_total[sample_o] = 0;
        best_count[sample_o] = 0;
        lap_counts[sample_o] = 0;
        the_best_result[sample_o] = 0;
        lap_average[sample_o] = 0;
    }
    for (sample_o = 0; sample_o < 0x118; sample_o = sample_o + 1) {
        if ((0 < cars[car].best_speed[sample_o]) &&
            (0 < cars[car].lap_speed[sample_o])) {
            lap_zone = cars[car].best_zone[sample_o];
            this_best_totals[lap_zone] =
                this_best_totals[lap_zone] + (int)cars[car].best_speed[sample_o];
            best_count[lap_zone] = best_count[lap_zone] + 1;
            lap_zone = cars[car].lap_zone[sample_o];
            lap_total[lap_zone] =
                lap_total[lap_zone] + (int)cars[car].lap_speed[sample_o];
            lap_counts[lap_zone] = lap_counts[lap_zone] + 1;
        }
    }
    for (sample_o = 0; sample_o < 5; sample_o = sample_o + 1) {
        if (0 < best_count[sample_o]) {
            the_best_result[sample_o] = this_best_totals[sample_o] / best_count[sample_o];
        }
        if (0 < lap_counts[sample_o]) {
            lap_average[sample_o] = lap_total[sample_o] / lap_counts[sample_o];
        }
    }
    for (sample_o = 0x109; sample_o < 0x10e; sample_o = sample_o + 1) {
        cars[car].lap_zone[sample_o] = lap_average[sample_o - 0x109];
        cars[car].best_zone[sample_o] = the_best_result[sample_o - 0x109];
    }
}
