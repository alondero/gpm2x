/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005221f0.

#include "car.h"

extern short follow_colour;
extern unsigned char *track_picture;

char car_is_on_track(int car)
{
    char ok;
    ok = 1;
    follow_colour = track_picture[((cars[car].y + 3) * 640) +
        (cars[car].x - -3)];
    if (follow_colour < 0x60 || follow_colour > 0x75) {
        ok = 0;
    }
    follow_colour = track_picture[((cars[car].y - 3) * 640) +
        (cars[car].x - 3)];
    if (follow_colour < 0x60 || follow_colour > 0x75) {
        ok = 0;
    }
    return ok;
}
