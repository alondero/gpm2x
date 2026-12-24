/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004aad90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"


struct finisher slowest_allowed_time(void)
{
    struct finisher slowest_5;
    unsigned int this_time;

    this_time = (unsigned int)((int)qualifying_times.rows[0].fraction + (qualifying_times.rows[0].minutes * 0x3c + (int)qualifying_times.rows[0].seconds) * 1000);
    this_time = this_time * 0x6b;
    this_time = this_time / 100;
    slowest_5.minutes = (short)((unsigned int)this_time / 60000);
    slowest_5.seconds = (short)((unsigned int)this_time / 1000 - slowest_5.minutes * 0x3c);
    slowest_5.fraction = (short)((unsigned int)this_time % 1000);
    return slowest_5;
}
