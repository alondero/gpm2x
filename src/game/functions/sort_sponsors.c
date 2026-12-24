/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e7f0.

#include "sponsor.h"

extern unsigned int letter_y[];
extern unsigned int sponsor_order[];

void sort_sponsors(void)
{
    int last;
    int i;
    unsigned int moved;
    int j;
    int k;

    last = 0x19;
    for (i = 0; i < 0x1a; i = i + 1) {
        sponsor_order[i] = i;
    }
    for (j = 4; j >= 0; j = j - 1) {
        for (i = 0x19; i >= 0; i = i - 1) {
            if (sponsors[sponsor_order[i]].wealth == j) {
                moved = sponsor_order[i];
                for (k = i + 1; last >= k; k = k + 1) {
                    letter_y[k] = sponsor_order[k];
                }
                sponsor_order[last] = moved;
                last = last - 1;
            }
        }
    }
}
