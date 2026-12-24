/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c1130.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern int unused_0;
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int mechanics_capacity(int mechanic);
unsigned int team_has_test_car(int team);

void work_out_departments(unsigned int team)
{
    int the_assistant;
    int work;
    int person_index;

    person_index = find_mechanic(team);
    the_assistant = 0;
    work = mechanics_capacity(person_index);
    teams[team].mechanics.output =
        (teams[team].line_share[2].overall * work) / 100;
    teams[team].mechanics.available =
        ((100 - teams[team].line_share[2].overall) * work) / 100;
    teams[team].mechanics.capacity =
        teams[team].mechanics.available;
    person_index = find_designer(team);
    if ((person_index < 0) || (person_index >= 0x20)) {
        person_index = 0;
    }
    for (work = 0, the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
        work = work + (int)designers[person_index].assistants[the_assistant] *
            (the_assistant + 1) * 0x14;
    }
    if (teams[team].facility_state[0] == 2) {
        work = work * 3;
        work = work >> 1;
    }
    teams[team].design.output =
        (teams[team].line_share[0].overall * work) / 100;
    teams[team].design.available =
        ((100 - teams[team].line_share[0].overall) * work) / 100;
    teams[team].design.capacity =
        teams[team].design.available;
    person_index = find_engineer(team);
    if ((person_index < 0) || (person_index >= 0x20)) {
        person_index = 0;
    }
    for (work = 0, the_assistant = 0; the_assistant < 5; the_assistant = the_assistant + 1) {
        work = work + (int)engineers[person_index].assistants[the_assistant] *
            (the_assistant + 1) * 0x14;
    }
    if (teams[team].facility_state[1] == 2) {
        work = work * 3;
        work = work >> 1;
    }
    if (team_has_test_car(team) != 0) {
        work = work * 0x6e;
        work = work / 100;
    }
    teams[team].engineering.output =
        (teams[team].line_share[1].overall * work) / 100;
    teams[team].engineering.available =
        ((100 - teams[team].line_share[1].overall) * work) / 100;
    teams[team].engineering.capacity =
        teams[team].engineering.available;
    teams[team].mechanics_refusals = 0;
    teams[team].designers_refusals = 0;
    teams[team].engineers_refusals = 0;
}
