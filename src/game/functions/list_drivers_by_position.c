/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e9dd0.

#include "driver.h"
#include "team.h"

extern int sponsor_order[];

int list_drivers_by_position(void)
{
    int result;
    int position_6;
    int driver_2;

    for (position_6 = 0, result = 0; (int)position_6 < 0x1a; position_6 = position_6 + 1) {
        for (driver_2 = 0; (int)driver_2 < 0x4e; driver_2 = driver_2 + 1) {
            if ((drivers[driver_2].position == position_6) &&
                ((((drivers[driver_2].seat < 2 &&
                (drivers[driver_2].team != 14)) &&
                (teams[(unsigned int)drivers[driver_2].team].control != 2)) ||
                (drivers[driver_2].season_points > 0)))) {
                sponsor_order[result] = (unsigned int)(unsigned short)position_6 << 0x10 | driver_2 & 0xffff;
                result = result + 1;
            }
        }
    }
    return result;
}
