/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d7b0.

#include "team.h"

extern unsigned short player_team;
int load_team_logo(void);

void reset_team_choices(void)
{
    int team;

    player_team = 0;
    load_team_logo();
    for (team = 0; team < 0xe; team = team + 1) {
        teams[team].difficulty = 0;
    }
}
