/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c9870.

#include "rules.h"
#include "chassis.h"
#include "team.h"


void fit_legal_driver_aids(int team, int seat)
{
    int i;

    chassis[team][seat].driver_aids = 0;
    for (i = 0; i < 9; i = i + 1) {
        if (((1 << i) & rules.banned_driver_aids) == 0) {
            if (teams[team].line_progress[i] > 0) {
                chassis[team][seat].driver_aids =
                    chassis[team][seat].driver_aids |
                    (1 << i);
            }
        }
    }
}
