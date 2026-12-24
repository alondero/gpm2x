/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2960.

#include "chassis.h"
#include "track.h"

int gear_ratio_error(int team, int seat)
{
    int unread;
    int the_gear_ratio;

    unread = 0;
    the_gear_ratio = chassis[team][seat].gear_ratio[chassis[team][seat].gears - 2];
    if (current_track.wing_angle < 0x20) {
        if (the_gear_ratio < 0x65) {
            return 1;
        }
        if (the_gear_ratio > 0x69) {
            return 2;
        }
    }
    else {
        if (current_track.wing_angle > 0x3c) {
            if (the_gear_ratio < 0x5b) {
                return 1;
            }
            if (the_gear_ratio > 0x5f) {
                return 2;
            }
        }
        else {
            if (the_gear_ratio < 0x60) {
                return 1;
            }
            if (the_gear_ratio > 0x64) {
                return 2;
            }
        }
    }
    the_gear_ratio = chassis[team][seat].gear_ratio[0];
    if (the_gear_ratio > 0x14) {
        return 3;
    }
    return 0;
}
