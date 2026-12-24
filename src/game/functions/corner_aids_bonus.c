/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00495780.

#include "chassis.h"
#include "team.h"

int corner_aids_bonus(int team, int seat)
{
    int the_driver_aids;
    int the_result;
    int i;

    the_driver_aids = chassis[team][seat].driver_aids;
    i = 0;
    the_result = 0;
    for (; i < 9; i++) {
        if ((the_driver_aids & 1 << (char)i) != 0) {
            switch (i) {
            case 0:
            case 8:
                the_result += teams[team].line_progress[i] / 0xa;
                break;
            }
        }
    }
    return the_result;
}
