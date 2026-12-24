/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00430c60.

#include "engine.h"

void set_engine_acceleration(void)
{
    int engine;

    for (engine = 0; engine < 0x10; engine = engine + 1) {
        engines[engine].acceleration = 1000;
    }
    engines[0].acceleration = 0x5dc;
    engines[6].acceleration = 0x578;
    engines[11].acceleration = 0x514;
    engines[2].acceleration = 0x514;
    engines[12].acceleration = 0x514;
    engines[13].acceleration = 0x514;
    engines[8].acceleration = 0x44c;
}
