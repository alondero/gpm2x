/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a18f0.

#include "car.h"

extern short focus_car;
extern unsigned char session_type;
extern unsigned short race_flags;
int refresh_windows(void);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int compare_lap_zones(unsigned int faster, int car);
int memcpy();
int memset();

void keep_best_lap(int car)
{
    int warm_up_laps;
    unsigned int faster_6;

    faster_6 = time_is_faster(0, (int)cars[car].lap_minutes,
        (int)cars[car].lap_seconds,
        (int)cars[car].lap_fraction, 0,
        (int)cars[car].best_minutes,
        (int)cars[car].best_seconds,
        (int)cars[car].best_fraction);
    if (session_type == 5) {
        warm_up_laps = 2;
    }
    else {
        warm_up_laps = 0;
    }
    if (cars[car].laps_since_pit <= warm_up_laps) {
        faster_6 = 0;
    }
    if (faster_6 == 1) {
        memcpy((void *)((int)cars[car].best_speed),
            (void *)((int)cars[car].lap_speed), 0x118);
        memcpy((void *)((int)cars[car].best_zone),
            (void *)((int)cars[car].lap_zone), 0x118);
    }
    if (((race_flags & 8) != 0) && (2 < cars[car].laps_since_pit)) {
        compare_lap_zones(faster_6, car);
    }
    cars[car].sample_count = 0;
    memset((void *)((int)cars[car].lap_speed), 0, 0x118);
    memset((void *)((int)cars[car].lap_zone), 0, 4);
    if (((race_flags & 7) != 3) && (focus_car == car)) {
        refresh_windows();
    }
}
