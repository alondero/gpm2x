/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5760.

#include "team.h"

extern unsigned char team_names;
extern unsigned char * manager_names[];
int add_high_score(int other_team);
int clear_high_scores(void);
int strcpy();

void make_test_high_scores(void)
{
    clear_high_scores();
    teams[0].position = 8;
    teams[0].points = 3;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, "Benetton");
    strcpy(manager_names[teams[0].manager], "Phil McDonnell");
    add_high_score(0);
    teams[0].position = 0xc;
    teams[0].points = 0;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, "Speed Team");
    strcpy(manager_names[teams[0].manager], "Jase The Man");
    add_high_score(0);
    teams[0].position = 0xc;
    teams[0].points = 1;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, "Benetton");
    strcpy(manager_names[teams[0].manager], "Martin O'Neil");
    add_high_score(0);
    teams[0].position = 9;
    teams[0].points = 1;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, "Williams");
    strcpy(manager_names[teams[0].manager], "Thomas Kirky");
    add_high_score(0);
    teams[0].position = 10;
    teams[0].points = 1;
    teams[0].season_wins = 0;
    strcpy(&team_names + (unsigned int)teams[0].name * 0x14, "Footwork");
    strcpy(manager_names[teams[0].manager], "Phil McDonnell");
    add_high_score(0);
}
