/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049a8f0.

#include "car.h"

void record_split_time(int car, int split)
{
    short *record;
    switch(split) {
    case 0:
        record = cars[car].time_at_line;
        break;
    case 1:
        record = cars[car].time_at_split_1;
        break;
    case 2:
        record = cars[car].time_at_split_2;
        break;
    }
    *record = (unsigned short)cars[car].lap;
    record[1] = cars[car].race_hours;
    record[2] = cars[car].race_minutes;
    record[3] = cars[car].race_seconds;
    record[4] = cars[car].race_fraction;
    cars[car].last_split = (unsigned char)split;
    cars[car].last_split = 0;
}
