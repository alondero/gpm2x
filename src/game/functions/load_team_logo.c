/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d760.

#include "team.h"

extern short player_team;
extern char team_logo[];
void load_file_block(char *, void *, int, char);

void load_team_logo()
{
    load_file_block("compicon.edy", team_logo, 0x400, teams[player_team].logo);
}
