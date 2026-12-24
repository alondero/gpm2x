/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8310.

#include "network_state.h"
#include "result.h"
#include "car.h"

extern unsigned short coverage_follows_focus;
extern unsigned char spare_results;
unsigned int clear_result_table(int results);

void clear_race_results(void)
{
    int car;
    int flags;

    car = 0;
    if (network.mode != 0) {
        flags = 0x200;
    }
    else {
        flags = 0;
    }
    for (car = 0; car < 0x1a; car = car + 1) {
        cars[car].flags = flags;
    }
    if (network.mode != 0) {
        coverage_follows_focus = 0;
    }
    clear_result_table(&race_finishers);
    clear_result_table(&qualifying_times);
    clear_result_table(&spare_results);
}
