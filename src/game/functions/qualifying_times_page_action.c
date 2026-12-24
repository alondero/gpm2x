/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aa050.

#include "car.h"

extern unsigned short race_screen;
extern char session_type;
extern int active_control;
int leave_qualifying_times(void);

void qualifying_times_page_action(void)
{
    int car;

    car = 0;
    if (active_control != 0) {
        session_type++;

        for (car = 0; car < 0x27; car = car + 1) {
            if ((cars[car].best_minutes == 9999) &&
                (cars[car].status < STATUS_NOT_RUNNING)) {
                cars[car].status =
                    cars[car].status + 20;
            }
        }
        race_screen = 6;
        leave_qualifying_times();
    }
}
