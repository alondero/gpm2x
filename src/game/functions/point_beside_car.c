/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1b80.

#include "place.h"
#include "car.h"

struct map_point point_beside_car(int car, int offset)
{
    int h;
    struct map_point point;
    int i;

    h = (int)cars[car].x;
    i = (int)cars[car].y;
    switch((int)cars[car].heading) {
    case 2:
    case 3:
        i = i - offset;
    case 0:
    case 1:
        h = h - offset;
        break;
    case 6:
    case 7:
        h = h + offset;
    case 4:
    case 5:
        i = i - offset;
        break;
    case 10:
    case 0xb:
        i = i + offset;
    case 8:
    case 9:
        h = h + offset;
        break;
    case 0xe:
    case 0xf:
        h = h - offset;
    case 0xc:
    case 0xd:
        i = i + offset;
        break;
    }
    if (h < 3) {
        h = 3;
    }
    if (i < 3) {
        i = 3;
    }
    if (h >= 0x27d) {
        h = 0x27c;
    }
    if (i >= 0x1b8) {
        i = 0x1b7;
    }
    point.x = h;
    point.y = i;
    return point;
}
