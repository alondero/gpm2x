/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a51a0.

#include "network_state.h"
#include "transport.h"
#include "car.h"

extern unsigned short coverage_follows_focus;
extern unsigned char coverage_flags[];
int count_assistants(unsigned int team, int role);
int find_driver(unsigned int team, unsigned int seat);

void plan_transport(void)
{
    int other_car;
    int the_team;

    for (the_team = 0; the_team < 0xd; the_team = the_team + 1) {
        transport_plans[the_team].wanted[0] = count_assistants(the_team, 4) + 1;
        transport_plans[the_team].wanted[1] = count_assistants(the_team, 5) + 1;
        transport_plans[the_team].wanted[2] = count_assistants(the_team, 6) + 1;
        if (find_driver(the_team, 2) != 0) {
            transport_plans[the_team].wanted[3] = 3;
        }
        else {
            transport_plans[the_team].wanted[3] = 2;
        }
        transport_plans[the_team].wanted[4] = 3;
        transport_plans[the_team].wanted[5] = 100;
        transport_plans[the_team].hospitality = 4;
    }
    if (network.mode != 0) {
        coverage_follows_focus = 0;
        for (other_car = 0; other_car < 0x27; other_car = other_car + 1) {
            cars[other_car].flags =
                cars[other_car].flags | 0x200;
        }
    }
    else {
        coverage_follows_focus = 1;
    }
    for (the_team = 0; the_team < 0x27; the_team = the_team + 1) {
        coverage_flags[the_team] = 0xff;
    }
}
