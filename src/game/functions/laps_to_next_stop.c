/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00514530.

#include "network_state.h"
#include "car.h"


int laps_to_next_stop(int car)
{
    int the_best;
    int i;
    int laps_left;

    if (network.mode != 0 && network.player != 0) {
        the_best = *(short *)&((char *)&cars[0])[car * 0x606 + 0x1e] - cars[car].lap;
    } else {
        the_best = *(short *)&((char *)&cars[0])[car * 0x606 + 0x1c];
    }
    for (i = 0; i < 4; i++) {
        if (cars[car].pit_lap[i] != 0xff) {
            laps_left = cars[car].pit_lap[i] - cars[car].lap;
            if (the_best > laps_left && laps_left > 0) {
                the_best = laps_left;
            }
        }
    }
    the_best += 2;
    the_best = (*(signed char *)&cars[car].fuel_capacity < the_best ? *(signed char *)&cars[car].fuel_capacity : the_best) > 0 ? (*(signed char *)&cars[car].fuel_capacity < the_best ? *(signed char *)&cars[car].fuel_capacity : the_best) : 0;
    return the_best;
}
