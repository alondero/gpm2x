/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2b20.

#include "chassis.h"

extern int unused_0;
extern unsigned char setup_error_found;
int ideal_centre_of_gravity(int team, int seat);

unsigned int centre_of_gravity_error(int team, int seat)
{
    int centre_of_gravity;
    int ideal;

    if (0 < chassis[team][seat].ballast) {
        centre_of_gravity = chassis[team][seat].centre_of_gravity;
        ideal = ideal_centre_of_gravity(team, seat);
        if (centre_of_gravity < ideal) {
            setup_error_found = 1;
            return 1;
        }
        else {
            if (ideal < centre_of_gravity) {
                setup_error_found = 1;
                return 2;
            }
        }
    }
    return 0;
}
