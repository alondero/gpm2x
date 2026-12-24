/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040bbf0.

#include "team.h"

extern short player_team;
int load_team_logo(void);

void next_player_team(void)
{
    int found;

    found = 0;
    do {
        ++player_team;
        if ((int)(short)player_team == 0xd) {
            player_team = 0;
        }
        if ((unsigned int)teams[(int)(short)player_team].control == 1) {
            found = 1;
        }
    } while (found == 0);
    load_team_logo();
}
