/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052fd50.

#include "place.h"
#include "team.h"
#include "driver.h"

extern short player_team;
extern int rand();

struct pit_stop pit_stop_time(int driver, int change_tyres, int fuel_to_add)
{
    int pit_time;
    int problem;
    int experience;
    int roll_4;
    int the_roll;
    struct pit_stop stop;

    roll_4 = 0;
    the_roll = 0;
    problem = 0;
    if (change_tyres != 0) {
        roll_4 = rand() * 0x3e8 / 0x7fff + 0xfa0;
    }
    if (fuel_to_add != 0) {
        the_roll = rand() * 0x3e8 / 0x7fff + 0x7d0;
        the_roll += fuel_to_add * 0x190;
    }
    pit_time = the_roll > roll_4 ? the_roll : roll_4;
    if (teams[drivers[driver].team].control == 1 && teams[player_team].training_result[3] != 0 && pit_time > 0x258) {
        pit_time -= 0x1f4;
    }
    experience = drivers[driver].experience + 0x3f;
    if (rand() * experience / 0x7fff == 0) {
        problem = rand() * 3 / 0x7fff + 1;
        switch (problem) {
        case 1:
            if (change_tyres != 0) {
                pit_time += rand() * 0xbb8 / 0x7fff + 0xbb8;
            }
            else {
                problem = 0;
            }
            break;
        case 2:
            if (fuel_to_add != 0) {
                pit_time += rand() * 0x2328 / 0x7fff + 0xbb8;
            }
            else {
                problem = 0;
            }
            break;
        default:
            pit_time += rand() * 0x7d0 / 0x7fff + 0x7d0;
            break;
        }
    }
    if (pit_time < 0x7d0) {
        pit_time += rand() * 0x1f4 / 0x7fff + 0x7d0;
    }
    stop.time = pit_time;
    stop.problem = problem;
    return stop;
}
