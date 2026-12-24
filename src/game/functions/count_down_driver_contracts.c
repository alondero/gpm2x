/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cc4b0.

#include "driver.h"
#include "team.h"

int contract_is_signed(int team, int role);
unsigned int signed_person(int team, int role);
unsigned char * next_contract(int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int fill_empty_seats(int team, int other_team);

void count_down_driver_contracts(void)
{
    int team_9;
    unsigned int is_leaving[78];
    int driver_number_3;
    struct contract *contract_9;
    int role_2;
    unsigned int is_signed[78];
    int the_driver;
    int the_other_driver;

    the_driver = 0;
    role_2 = 0;
    for (the_driver = 0; the_driver < 0x4e; the_driver = the_driver + 1) {
        is_signed[the_driver] = 0;
        --drivers[the_driver].contract_races_left;
        if (drivers[the_driver].contract_races_left == 0) {
            is_leaving[the_driver] = 1;
            drivers[the_driver].team = 0xe;
        }
        else {
            is_leaving[the_driver] = 0;
        }
    }
    for (team_9 = 0; team_9 < 0xd; team_9 = team_9 + 1) {
        if (teams[team_9].control != 2) {
            for (role_2 = 0; role_2 < 3; role_2 = role_2 + 1) {
                if (contract_is_signed(team_9, role_2) != 0) {
                    --teams[team_9].contracts[role_2 + 4].races_until_start;
                }
            }
        }
    }
    for (team_9 = 0; team_9 < 0xd; team_9 = team_9 + 1) {
        if (teams[team_9].control != 2) {
            for (role_2 = 0; role_2 < 3; role_2 = role_2 + 1) {
                driver_number_3 = find_driver(team_9, role_2);
                if (driver_number_3 != 0) {
                    if (drivers[driver_number_3 - 1].contract_races_left != 0) {
                        driver_number_3 = 0;
                    }
                    else {
                    }
                }
                else {
                    driver_number_3 = 1;
                }

                if ((driver_number_3 != 0) && (contract_is_signed(team_9, role_2) != 0)) {
                    contract_9 = next_contract(team_9, role_2);
                    the_other_driver = signed_person(team_9, role_2);
                    if (drivers[the_other_driver].team == 14) {
                        drivers[the_other_driver].team = (unsigned char)team_9;
                        drivers[the_other_driver].seat = (unsigned char)role_2;
                        drivers[the_other_driver].salary = contract_9->salary;
                        drivers[the_other_driver].race_bonus = contract_9->race_bonus;
                        drivers[the_other_driver].championship_bonus = contract_9->championship_bonus;
                        drivers[the_other_driver].contract_races = contract_9->races;
                        drivers[the_other_driver].contract_races_left = drivers[the_other_driver].contract_races;
                        contract_9->is_signed = 0;
                        goto inner_continue;
                    }
                }
            inner_continue:
                ;
            }
        }
    }
    fill_empty_seats(0, 0xc);
}
