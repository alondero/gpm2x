/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cff40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern unsigned char season_number;

int chassis_cost(int team, int seat)
{
    int result;

    result = (unsigned int)season_number * 10000 + 250000;
    if ((seat < 3) && (chassis[team][seat].season_built == -1)) {
        result = result + engines[(unsigned int)teams[team].engine].price;
    }
    return result;
}
