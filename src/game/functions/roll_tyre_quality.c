/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f0e90.

#include "supplier.h"

int rand();

void roll_tyre_quality(void)
{
    char roll;
    int i;
    char qualities [12];

    qualities[0] = 0;
    qualities[1] = 0;
    qualities[2] = 0;
    qualities[3] = 0;
    qualities[4] = 0;
    qualities[5] = 0;
    qualities[6] = 0;
    qualities[7] = 0;
    qualities[8] = 0;
    qualities[9] = 0;
    for (i = 0; i < 4; i = i + 1) {
    choose_unique:
        roll = (char)((rand() * 10) / 0x7fff);
        if (qualities[roll] == -1) goto choose_unique;
        tyre_suppliers[i].quality = (short)roll;
        qualities[roll] = -1;
    }
}
