/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5700.

#include "team.h"

int add_high_score(int other_team);
int rand();

void add_random_high_score(void)
{
    teams[0].position = (unsigned char)((rand() * 10) / 0x7fff);
    teams[0].points = (unsigned short)((rand() * 10) / 0x7fff);
    teams[0].season_wins = (unsigned char)((rand() * 10) / 0x7fff);
    add_high_score(0);
}
