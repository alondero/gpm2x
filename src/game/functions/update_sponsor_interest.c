/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cdda0.

#include "staff.h"
#include "team.h"

extern int unused_0;
extern int find_commercial_manager();

void update_sponsor_interest(void)
{
    int sponsor_interest;
    int effort;
    int other_team;
    int the_manager;
    int i;

    for (other_team = 0; other_team < 0xd; other_team++) {
        the_manager = find_commercial_manager(other_team);
        effort = commercial_managers[the_manager].assistants[2] * 3 + commercial_managers[the_manager].assistants[1] * 2 + commercial_managers[the_manager].ability * 2 + commercial_managers[the_manager].assistants[3] * 5 + commercial_managers[the_manager].assistants[4] * 0xa + commercial_managers[the_manager].assistants[0];
        effort = (0x64 - teams[other_team].merchandising_time) * effort;
        effort = (unsigned int)effort / 0x64;
        for (i = 0; i < 0x1a; i++) {
            if (teams[other_team].sponsor_interest[i] > 0) {
                sponsor_interest = teams[other_team].sponsor_interest[i];
                sponsor_interest = (0x5d - teams[other_team].difficulty) * sponsor_interest;
                sponsor_interest = (unsigned int)sponsor_interest / 0x64;
                teams[other_team].sponsor_interest[i] = sponsor_interest;
            }
            teams[other_team].sponsor_interest[i] = (unsigned short)(teams[other_team].sponsor_time[i][0] * effort) / 0x64 + teams[other_team].sponsor_interest[i];
        }
        teams[other_team].last_merchandising_time = teams[other_team].merchandising_time;
    }
}
