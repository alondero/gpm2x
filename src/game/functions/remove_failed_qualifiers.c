/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aae80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

struct finisher slowest_allowed_time(void);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);

void remove_failed_qualifiers(void)
{
    int qualifying_count;
    struct finisher slowest;
    int row;
    int car_2;
    int failed_a;
    int g;
    int the_rows[39];

    slowest = slowest_allowed_time();
    qualifying_count = qualifying_times.count;
    failed_a = 0;
    for (row = 0; 0 + qualifying_times.count > row; row++) {
        if (time_is_longer(0, (int)qualifying_times.rows[row].minutes,
            (int)qualifying_times.rows[row].seconds,
            (int)qualifying_times.rows[row].fraction, 0, (int)slowest.minutes, (int)slowest.seconds,
            (int)slowest.fraction) != 0) {
            failed_a++;
        }
    }
    if (3 < failed_a) {
        for (row = 0; row < failed_a; row++) {
            the_rows[row + 3] = qualifying_count - (failed_a - row);
        }
        the_rows[0] = qualifying_count - 3;
        the_rows[1] = qualifying_count - 2;
        the_rows[2] = qualifying_count - 1;
    }
    else {
        for (row = 0; row < failed_a; row++) {
            the_rows[row] = qualifying_count - (failed_a - row);
        }
    }
    for (g = 0; g < failed_a; g++) {
        row = the_rows[g];
        car_2 = (int)qualifying_times.rows[row].car;
        if (g < 3) {
            qualifying_times.count--;
            qualifying_times.rows[row].unread_10 = 0;
            cars[car_2].status =
                cars[car_2].status + 20;
        }
    }
}
