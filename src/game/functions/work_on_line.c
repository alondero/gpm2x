/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c2d30.

#include "staff.h"
#include "team.h"

struct week_work { short design; short mechanics; short engineering; short unknown_06; };
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();

struct week_work work_on_line(int team, int line)
{
    int ability;
    int person_index;
    int ability_b;
    struct week_work week_work_p;
    int ability_2;

    person_index = find_designer(team);
    ability = designers[person_index].ability * 0xa;
    ability += designers[person_index].assistants[1];
    ability += designers[person_index].assistants[2] * 2;
    ability += designers[person_index].assistants[3] * 3;
    ability += designers[person_index].assistants[4] * 5;
    ability = (unsigned int)(teams[team].line_share[0].line[line] * teams[team].line_share[0].overall * ability) / 0x190;
    person_index = find_engineer(team);
    ability_2 = engineers[person_index].ability * 0xf;
    ability_2 += engineers[person_index].assistants[1];
    ability_2 += engineers[person_index].assistants[2] * 2;
    ability_2 += engineers[person_index].assistants[3] * 5;
    ability_2 += engineers[person_index].assistants[4] * 7;
    ability_2 = (unsigned int)(teams[team].line_share[1].line[line] * teams[team].line_share[1].overall * ability_2) / 0x190;
    person_index = find_mechanic(team);
    ability_b = mechanics[person_index].ability * 5;
    ability_b += mechanics[person_index].assistants[1];
    ability_b += mechanics[person_index].assistants[2] * 2;
    ability_b += mechanics[person_index].assistants[3] * 5;
    ability_b += mechanics[person_index].assistants[4] * 0xa;
    ability_b = (unsigned int)(teams[team].line_share[2].line[line] * teams[team].line_share[2].overall * ability_b) / 0x190;
    week_work_p.design = ability;
    week_work_p.engineering = ability_2;
    week_work_p.mechanics = ability_b;
    return week_work_p;
}
