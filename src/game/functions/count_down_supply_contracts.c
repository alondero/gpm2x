/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cbd90.

#include "engine.h"
#include "team.h"

extern short race_index;
extern unsigned char season_number;
int add_event(unsigned char kind, unsigned char team, unsigned char next);
unsigned int send_mail(int team, unsigned int param_2, unsigned short param_3);
int computer_tyre_contract_length(unsigned char tyre_supplier);
int computer_fuel_contract_length(unsigned char tyre_supplier);
int computer_spares_contract_length(int parts_supplier);

// Below the declarations, because above them it would change the operand order.
#include "rules.h"

void count_down_supply_contracts(int team)
{
    --teams[team].fuel_races_left;
    if (teams[team].fuel_races_left == 0) {
        if (teams[team].control == 1) {
            send_mail(team, 0, 0xe, 4, teams[team].fuel_supplier, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)rules.races_in_season)) {
                add_event(0x12, team, 1, 0xffffffff);
            }
            teams[team].fuel_supplier = 5;
        }
        else if (teams[team].control == 0) {
            teams[team].fuel_supplier =
                engines[(unsigned int)teams[team].engine].fuel_supplier;
            teams[team].fuel_races = computer_fuel_contract_length(teams[team].fuel_supplier);
            teams[team].fuel_races_left = teams[team].fuel_races;
        }
    }
    --teams[team].tyre_races_left;
    if (teams[team].tyre_races_left == 0) {
        if (teams[team].control == 1) {
            send_mail(team, 0, 0xe, 1, teams[team].tyre_supplier, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)rules.races_in_season)) {
                add_event(0x16, team, 1, 0xffffffff);
            }
            teams[team].tyre_supplier = 5;
        }
        else if (teams[team].control == 0) {
            teams[team].tyre_supplier =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].tyre_races = computer_tyre_contract_length(teams[team].tyre_supplier);
            teams[team].tyre_races_left = teams[team].tyre_races;
        }
    }
    --teams[team].parts_races_left;
    if (teams[team].parts_races_left == 0) {
        if (teams[team].control == 1) {
            send_mail(team, 0, 0xe, 0, teams[team].parts_supplier, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)rules.races_in_season)) {
                add_event(0x23, team, 1, 0xffffffff);
            }
            teams[team].parts_supplier = 5;
        }
        else if (teams[team].control == 0) {
            teams[team].parts_supplier =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].parts_races = computer_spares_contract_length(teams[team].parts_supplier);
            teams[team].parts_races_left = teams[team].parts_races;
        }
    }
    --teams[team].security_races_left;
    if (teams[team].security_races_left == 0) {
        if (teams[team].control == 1) {
            send_mail(team, 0, 8, 0, teams[team].security_adviser, 0xffffffff);
            if ((season_number != 9) || (race_index + 1 < (int)(unsigned int)rules.races_in_season)) {
                add_event(0x24, team, 1, 0xffffffff);
            }
            teams[team].security_adviser = 5;
        }
        else if (teams[team].control == 0) {
            teams[team].security_adviser =
                (char)((int)(unsigned int)teams[team].quality >> 1);
            teams[team].security_races = 0x10;
            teams[team].security_races_left = teams[team].security_races;
        }
    }
}
