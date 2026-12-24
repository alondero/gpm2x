/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f1b80.

#include "engine.h"

int rand();

void share_out_fuel_suppliers(void)
{
    char this_counts[5] = {0, 0, 0, 0, 0};
    int the_counter;
    char this_value;

    for (the_counter = 0; the_counter < 0x10; the_counter = the_counter + 1) {
        this_value = (char)((rand() * 5) / 0x7fff);
        while (this_counts[this_value] >= 5) {
            if (this_value >= 4) {
                this_value = 0;
            }
            else {
                this_value = this_value + 1;
            }
        }
        engines[the_counter].fuel_supplier = this_value;
        this_counts[this_value]++;
    }
}
