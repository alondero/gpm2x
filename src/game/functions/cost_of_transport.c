/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a7600.

#include "transport.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int hospitality_cost();

int cost_of_transport(int team)
{
    int the_result;
    int i;

    i = 0;
    the_result = 0;
    for (; i < 4; i++) {
        the_result += team_transport[team].taken[i] * team_transport[team].person_cost;
    }
    the_result += team_transport[team].taken[4] * team_transport[team].car_cost;
    the_result += team_transport[team].taken[5] * team_transport[team].parts_cost;
    the_result += hospitality_cost(team);
    return the_result;
}
