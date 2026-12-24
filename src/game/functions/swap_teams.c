/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005032e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "engine.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
int find_commercial_manager(int team);

void swap_teams(unsigned int team, unsigned int other_team)
{
    unsigned int person;
    struct chassis chassis_p;
    struct team team_9;
    int second_head;

    person = find_designer(team);
    second_head = find_designer(other_team);
    designers[person].team = (unsigned char)other_team;
    designers[second_head].team = (unsigned char)team;
    person = find_engineer(team);
    second_head = find_engineer(other_team);
    engineers[person].team = (unsigned char)other_team;
    engineers[second_head].team = (unsigned char)team;
    person = find_mechanic(team);
    second_head = find_mechanic(other_team);
    mechanics[person].team = (unsigned char)other_team;
    mechanics[second_head].team = (unsigned char)team;
    person = find_commercial_manager(team);
    second_head = find_commercial_manager(other_team);
    commercial_managers[person].team = (unsigned char)other_team;
    commercial_managers[second_head].team = (unsigned char)team;
    for (person = 0; (int)person < 0x4e; person = person + 1) {
        if (drivers[person].team == team) {
            drivers[person].team = (unsigned char)other_team;
        }
        else if (drivers[person].team == other_team) {
            drivers[person].team = (unsigned char)team;
        }
    }
    for (person = 0; (int)person < 0x10; person = person + 1) {
        if ((int)engines[person].team == team) {
            engines[person].team = (unsigned char)other_team;
        }
        else if ((int)engines[person].team == other_team) {
            engines[person].team = (unsigned char)team;
        }
    }
    person = (unsigned int)teams[other_team].scenario;
    second_head = teams[team].scenario;
    team_9 = teams[team];
    teams[team] = teams[other_team];
    teams[other_team] = team_9;
    teams[other_team].scenario = (unsigned char)person;
    teams[team].scenario = second_head;
    for (person = 0; (int)person < 3; person = person + 1) {
        chassis_p = chassis[team][person];
        chassis[team][person] = chassis[other_team][person];
        chassis[other_team][person] = chassis_p;
    }
}
