/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aa140.

#include "result.h"

int show_failed_to_qualify_page(void);
int show_start_lights_page(void);
int choose_race_drivers(void);

void leave_qualifying_times(void)
{
    int this_flag;
    int i;

    this_flag = 0;
    for (i = 0; i < qualifying_times.count; i++) {
        if (qualifying_times.rows[i].qualified == 2) {
            this_flag = 1;
        }
    }
    if (this_flag) {
        show_failed_to_qualify_page();
    }
    else {
        show_start_lights_page();
        choose_race_drivers();
    }
}
