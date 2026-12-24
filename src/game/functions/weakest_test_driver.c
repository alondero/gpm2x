/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004279b0.

#include "driver.h"
#include "team.h"

int find_driver(unsigned int team, unsigned int seat);

int weakest_test_driver(void)
{
    int the_best_value;
    int the_result;
    int weakest_team;
    int other_team;

    the_best_value = 0x7fff;
    for (other_team = 0; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].control == 0) {
            if ((int)(unsigned int)drivers[find_driver(other_team, 0) - 1].season_points <
                (int)(unsigned int)(unsigned short)the_best_value) {
                if (find_driver(other_team, 2) != 0) {
                    the_best_value = (unsigned int)drivers[find_driver(other_team, 0) - 1].season_points;
                    weakest_team = other_team;
                }
            }
        }
    }
    the_result = find_driver(weakest_team, 2) - 1;
    return the_result;
}
