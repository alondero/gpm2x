/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6120.

#include "team.h"

extern short player_team;
int finish_career(void);

void run_cheat(int cheat)
{
    switch(cheat) {
    case 0:
        finish_career();
        break;
    case 1:
        teams[(int)(short)player_team].cash = 0;
        break;
    }
}
