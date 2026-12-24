/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bbff0.

#include "sponsor.h"
#include "team.h"

void sponsor_group_for_team(int team, int *first, int *count)
{
    int first_sponsor;

    switch(teams[team].last_position) {
    case 0:
    case 1:
    case 2:
        first_sponsor = 0;
        break;
    case 3:
    case 4:
    case 5:
        first_sponsor = 1;
        break;
    case 6:
    case 7:
    case 8:
        first_sponsor = 2;
        break;
    default:
        first_sponsor = 3;
        break;
    }
    *first = first_sponsor;
    *count = wealth_groups[4].last - wealth_groups[*first].first;
}
