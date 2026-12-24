/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042be60.

#include "driver.h"

int rand();

void roll_new_driver_ratings(void)
{
    int j;
    int the_experience;
    int n;

    for (n = 0; n < 0x1e; n = n + 1) {
        if (drivers[n + 48].races == 0) {
            the_experience = (int)drivers[n + 48].experience;
            for (j = 0; j < 0xc; j = j + 1) {
                (&drivers[n + 0x30].character)[j] = (char)((rand() << 2) / 0x7fff);
            }
            drivers[n + 48].experience = the_experience;
        }
    }
}
