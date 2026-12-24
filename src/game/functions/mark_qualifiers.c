/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a9060.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

extern unsigned int shown_grid_slots[];
struct finisher slowest_allowed_time(void);
unsigned int time_is_longer(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int car_is_running(int car);

void mark_qualifiers(void)
{
    int unread_8;
    int car_2;
    struct finisher slowest;
    int the_grid_slot;

    the_grid_slot = 0;
    unread_8 = 0;
    if (qualifying_times.count != 0) {
        slowest = slowest_allowed_time();
    }
    for (the_grid_slot = 0; the_grid_slot < 0x1a; the_grid_slot = the_grid_slot + 1) {
        for (car_2 = 0; car_2 < 0x27; car_2 = car_2 + 1) {
            shown_grid_slots[car_2] = 0;
        }
    }
    for (the_grid_slot = 0; the_grid_slot < 0x1a; the_grid_slot = the_grid_slot + 1) {
        for (car_2 = 0; car_2 < 0x27; car_2 = car_2 + 1) {
            if (((cars[car_2].grid_slot == the_grid_slot) &&
                (shown_grid_slots[car_2] == 0)) &&
                (cars[car_2].status < STATUS_NOT_RUNNING)) {
                shown_grid_slots[car_2] = 1;
                break;
            }
        }
        if (car_2 >= 39) {
            for (car_2 = 0; car_2 < 0x27; car_2 = car_2 + 1) {
                if (((shown_grid_slots[car_2] == 0) &&
                    car_is_running(car_2) != 0) &&
                    (cars[car_2].status < STATUS_NOT_RUNNING)) {
                    shown_grid_slots[car_2] = 1;
                    break;
                }
            }
        }
        if (car_2 < 0x27) {
            if (cars[car_2].qualifying_minutes != 9999) {
                if (time_is_longer(0, (int)qualifying_times.rows[the_grid_slot].minutes,
                    (int)qualifying_times.rows[the_grid_slot].seconds,
                    (int)qualifying_times.rows[the_grid_slot].fraction, 0, (int)slowest.minutes,
                    (int)slowest.seconds, (int)slowest.fraction) != 0) {
                    qualifying_times.rows[the_grid_slot].qualified = 2;
                }
                else {
                    qualifying_times.rows[the_grid_slot].qualified = 1;
                }
            }
            else {
                qualifying_times.rows[the_grid_slot].qualified = 0;
            }
        }
    }
}
