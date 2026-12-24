/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8ad0.

#include "chassis.h"

void fit_test_worst_car(void)
{
    int i;

    for (i = 0; i < 0x14; i = i + 1) {
        chassis[0][0].condition[i] = 0;
    }
    chassis[0][0].part[0] = 0;
    chassis[0][0].part[1] = 0;
    chassis[0][0].part[2] = 0;
    chassis[0][0].part[3] = 0;
    chassis[0][0].part[4] = 0;
    chassis[0][0].part[5] = 0;
    chassis[0][0].part[6] = 0;
    chassis[0][0].part[7] = 0;
    chassis[0][0].part[8] = 0;
    chassis[0][0].part[11] = 0;
    chassis[0][0].part[9] = 0;
    chassis[0][0].part[12] = 0;
    chassis[0][0].part[13] = 0;
    chassis[0][0].part[14] = 0;
    chassis[0][0].part[15] = 0;
    chassis[0][0].part[16] = 0;
    chassis[0][0].part[17] = 0;
    chassis[0][0].driver_aids = 0;
}
