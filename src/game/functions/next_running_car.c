/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052b420.

#include "team.h"

extern int page_choice_1;
void show_lap_times_of();

void next_running_car(int step)
{
    int this_result;
    int the_value;
    int i;

    the_value = page_choice_1;
    for (i = 0; i < 0x1a; i++) {
        the_value += step;
        if (the_value < 0) {
            the_value = 0x26;
        } else if (the_value >= 0x27) {
            the_value = 0;
        }
        this_result = teams[the_value / 3].race_driver[the_value % 3];
        if (this_result >= 0) {
            show_lap_times_of(this_result);
            break;
        }
    }
}
