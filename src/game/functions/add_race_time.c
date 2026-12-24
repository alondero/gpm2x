/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522da0.

#include "car.h"

int insert_result();

int add_race_time(int times, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap, int unused_flag)
{
    short buffer[13];

    buffer[0] = car;
    buffer[1] = cars[car].driver;
    buffer[2] = cars[car].team;
    buffer[3] = race_hours;
    buffer[4] = race_minutes;
    buffer[5] = race_seconds;
    buffer[6] = race_fraction;
    buffer[7] = lap;
    return insert_result(times, buffer);
}
