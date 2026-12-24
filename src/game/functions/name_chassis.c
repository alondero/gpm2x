/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00430bb0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern unsigned char team_names[];
int sprintf();

void name_chassis(int team, int seat)
{
    sprintf(chassis[team][seat].name, "%c%c%.2d%.3d",
        (int)(char)team_names[(unsigned int)teams[team].name * 0x14],
        (int)(char)(team_names + 1)[(unsigned int)teams[team].name * 0x14], 0,
        chassis[team][seat].season_built + 1);
}
