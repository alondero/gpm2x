/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004523e0.

#include "engine.h"
#include "driver.h"
#include "team.h"

int contract_is_signed(int team, int role);
unsigned int signed_person(int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int count_engine_teams(unsigned int engine);

unsigned int engine_refusal(int team, unsigned int engine)
{
    int this_temp;
    int this_loop;
    int the_category;
    int the_flag;

    the_category = count_engine_teams(engine);
    if (the_category > 4) {
        return 1;
    }
    if ((engines[engine].contract_type == 2) &&
        (4 < teams[team].last_position)) {
        return 2;
    }
    if ((engines[engine].contract_type == 2) &&
        (engines[engine].price == 0) &&
        (teams[team].last_position < 8)) {
        the_flag = 0;
        if ((int)teams[team].home_circuit ==
            engines[engine].country) {
            the_flag = 1;
        }
        else {
            for (this_loop = 0; this_loop < 3; this_loop = this_loop + 1) {
                this_temp = find_driver(team, this_loop) - 1;
                if ((this_temp >= 0) &&
                    ((int)drivers[this_temp].country ==
                    engines[engine].country)) {
                    the_flag = 1;
                }
                if (contract_is_signed(team, this_loop) != 0) {
                    this_temp = signed_person(team, this_loop);
                    if ((int)drivers[this_temp].country ==
                        engines[engine].country) {
                        the_flag = 1;
                    }
                }
            }
        }
        if (the_flag == 0) {
            return 3;
        }
    }
    if ((engines[engine].contract_type == 2) &&
        (3 < teams[team].engine_seasons) &&
        (teams[team].engine_seasons != 0xff)) {
        return 4;
    }
    if ((engines[engine].contract_type == 1) &&
        (engines[engine].price == 0)) {
        if (((int)teams[team].home_circuit == engines[engine].country) ||
            ((int)drivers[find_driver(team, 0) - 1].country == engines[engine].country) ||
            ((int)drivers[find_driver(team, 1) - 1].country == engines[engine].country)) {
            goto postguard;
        }
        if (find_driver(team, 2) != 0) {
            if ((int)drivers[find_driver(team, 2) - 1].country == (int)teams[team].home_circuit) {
                goto postguard;
            }
        }
        return 5;
    }
postguard:;
    if ((the_category >= 2) &&
        (engines[engine].contract_type == 1)) {
        return 6;
    }
    if ((teams[team].engine != engine) &&
        (the_category >= 1) &&
        (engines[engine].contract_type == 0)) {
        return 7;
    }
    if ((unsigned int)(engines[engine].price * 3) >=
        teams[team].cash) {
        return 8;
    }
    if (teams[team].engine != engine) {
        if (teams[team].previous_engine == engine) {
            return 9;
        }
        if ((engines[engine].contract_type == 2) &&
            (teams[team].older_engine == engine)) {
            return 10;
        }
    }
    if (3 < teams[team].dismissals) {
        return 0xb;
    }
    if (engines[engine].contract_type == 2) {
        return -1;
    }
    if (engines[engine].contract_type == 1) {
        return -2;
    }
    else {
        return -3;
    }
}
