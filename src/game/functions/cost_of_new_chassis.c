/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cffd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short player_team;
int chassis_cost(int team, int seat);

int cost_of_new_chassis(unsigned int team, int chassis_count)
{
    int seat;
    int result;

    result = 0;
    for (seat = 0; seat < chassis_count; seat = seat + 1) {
        result = result + chassis_cost((int)player_team, seat);
    }
    return result;
}
