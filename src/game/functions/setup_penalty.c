/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005111e0.

#include "rules.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

char setup_is_extreme();

int setup_penalty(int car)
{
    int the_driver;
    struct chassis *car_chassis;
    int diff;
    int team_l;
    int seat;

    the_driver = cars[car].driver;
    team_l = cars[car].team;
    seat = cars[car].seat;
    car_chassis = &chassis[team_l][seat];
    if (teams[team_l].control != 1) {
        return 0;
    }
    if (setup_is_extreme(car) == 1) {
        return 0x1f4;
    }
    diff = car_chassis->weight - rules.minimum_weight;
    if (diff > 0xc8) {
        return diff / 10 + 0x96;
    }
    return 0;
}
