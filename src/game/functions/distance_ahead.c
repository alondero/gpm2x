/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a0930.

#include "car.h"

extern short track_points;

int distance_ahead(int car, int other_car)
{
    int result;

    if (other_car == -1) {
        return 100;
    }
    if (cars[other_car].track_position <
        cars[car].track_position) {
        result = ((int)cars[other_car].track_position + (int)track_points) -
            (int)cars[car].track_position;
    }
    else {
        result = (int)cars[other_car].track_position -
            (int)cars[car].track_position;
    }
    return result;
}
