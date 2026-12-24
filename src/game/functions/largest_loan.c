/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00475610.

#include "team.h"

extern int unused_0;
extern short player_team;

int largest_loan(void)
{
    int the_result;

    the_result = (unsigned int)(teams[player_team].cash - teams[player_team].loan) >> 2;
    if (teams[player_team].cash < teams[player_team].loan) {
        the_result = 0;
    }
    else {
        the_result = the_result / 0x3e8 * 0x3e8;
        the_result -= (int)teams[player_team].loan;
        if (the_result < 1) {
            the_result = 0;
        }
    }
    return the_result;
}
