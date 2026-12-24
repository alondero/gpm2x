/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d20a0.

#include "team.h"

int show_own_career_end(void);

void end_careers(void)
{
    int team;
    int count_7;
    int the_careers [5];
    int unread_8;

    for (team = 0; team < 4; team = team + 1) {
        the_careers[team] = 0;
    }
    count_7 = 0;
    for (team = 0; team < 4; team = team + 1) {
        if (teams[team].control == 5) {
            the_careers[count_7] = team;
            count_7 = count_7 + 1;
        }
    }
    unread_8 = count_7;
    show_own_career_end(the_careers);
}
