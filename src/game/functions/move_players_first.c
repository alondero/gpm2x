/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444910.

#include "team.h"

int next_human_team(int team);
int swap_teams(unsigned int team, unsigned int other_team);

void move_players_first(void)
{
    int the_loop;
    int this_count;

    this_count = 0;
    for (the_loop = 0; the_loop < 0xd; the_loop++) {
        if (teams[the_loop].control != 1) {
            this_count = next_human_team(the_loop);
            if (this_count == 0) {
                return;
            }
            swap_teams(the_loop, this_count);
            this_count++;
        }
    }
}
