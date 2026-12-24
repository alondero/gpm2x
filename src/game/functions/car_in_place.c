/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a0a20.

#include "car.h"

extern unsigned char session_type;

int car_in_place(int place)
{
    int unused2;
    int unused_1;
    int car;
    int this_valid;

    car = 0;
    unused_1 = 0;
    unused2 = 0;
    do {
        if (cars[car].position == place) {
            if ((cars[car].status == session_type) ||
                ((unsigned int)cars[car].status == session_type + STATUS_DROPPED_OUT)) {
                this_valid = 1;
            }
            else {
                this_valid = 0;
            }
            if (this_valid != 0) {
                return car;
                goto scan_test;
            }
        }
        car = car + 1;
    scan_test: ;
    } while (car < 0x27);
    if (car >= 0x27) {
        return 0;
    }
    else {
        return car;
    }
function_end:
    ;
}
