/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051f8a0.

#include "car.h"
#include "chassis.h"

extern unsigned char session_type;

char setup_is_extreme(int car)
{
    int value;

    if (session_type == 4) {
        return 0;
    }
    if (chassis[cars[car].team][cars[car].seat].brake_balance > 0x50) {
        return 1;
    }
    if (chassis[cars[car].team][cars[car].seat].brake_balance < 0x1e) {
        return 1;
    }
    value = chassis[cars[car].team][cars[car].seat].tyre_pressure;
    if (value < -0x5a) {
        value = 0xb4;
    }
    if (value < 0) {
        value = 0;
    }
    if (value < 0xa) {
        return 1;
    }
    if (value > 0xaa) {
        return 1;
    }
}
