/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c8f40.

#include "driver.h"
#include "team.h"

extern unsigned char season_number;

void give_champion_numbers(void)
{
    int b;
    int the_other_team;
    int team_3;
    unsigned int other_team;
    int driver_2;
    int unused_3;
    int counter_a;
    int counter_2;
    unsigned int this_team;

    the_other_team = -1;
    team_3 = -1;
    driver_2 = -1;
    for (other_team = 0; (int)other_team < 0x4e; other_team = other_team + 1) {
        if ((drivers[other_team].last_position == 0) && (drivers[other_team].team != 14))
        {
            driver_2 = other_team;
        }
    }
    this_team = 0xffffffff;
    if (driver_2 == -1) {
        for (other_team = 0; (int)other_team < 0xd; other_team = other_team + 1) {
            if (((short)teams[other_team].history[season_number - 1].position == 0) &&
                (teams[other_team].control != 2)) {
                this_team = other_team;
                break;
            }
        }
    }
    else {
        this_team = (unsigned int)drivers[driver_2].team;
    }
    if (this_team == 0xffffffff) {
    }
    else {
        for (other_team = 0; (int)other_team < 0xd; other_team = other_team + 1) {
            for (b = 0; b < 3; b = b + 1) {
                if (teams[other_team].car_number[b] == 1) {
                    the_other_team = other_team;
                    counter_2 = b;
                }
                else if (teams[other_team].car_number[b] == 2) {
                    team_3 = other_team;
                    counter_a = b;
                }
            }
        }
        this_team = (unsigned int)drivers[driver_2].team;
        if (the_other_team != -1) {
            teams[the_other_team].car_number[counter_2] = teams[this_team].car_number[counter_2];
        }
        if (team_3 != -1) {
            teams[team_3].car_number[counter_a] = teams[this_team].car_number[counter_a];
        }
        teams[this_team].car_number[0] = 1;
        teams[this_team].car_number[1] = 2;
    }
}
