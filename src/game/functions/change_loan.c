/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00473900.

#include "team.h"

extern short player_team;

void change_loan(char pay_back)
{
    int i;
    int loan_remaining;

    if (pay_back == 0) {
        teams[player_team].loan_remaining = teams[player_team].loan_remaining + teams[player_team].loan_borrow;
        teams[player_team].loan_interest = 0;
        loan_remaining = teams[player_team].loan_remaining;
        for (i = 0; i < 0x20; i = i + 1) {
            teams[player_team].loan_interest =
                teams[player_team].loan_interest +
                (int)((unsigned int)teams[player_team].loan_rate * loan_remaining) / 0x640;
            loan_remaining = loan_remaining - loan_remaining / 0x20;
        }
        teams[player_team].total_debt =
            teams[player_team].loan_interest +
            teams[player_team].loan;
        teams[player_team].loan_instalment =
            (int)((unsigned int)teams[player_team].loan_rate *
            teams[player_team].loan_remaining) / 0x640 +
            (teams[player_team].loan >> 5);
        if (teams[player_team].loan_races_left > 0) {
            teams[player_team].loan_rate = teams[player_team].loan_rate + 5;
        }
        teams[player_team].loan_races_left = 0x20;
    }
    else {
        teams[player_team].loan_remaining = teams[player_team].loan_remaining - teams[player_team].loan_repay;
        teams[player_team].loan_interest = 0;
        loan_remaining = teams[player_team].loan_remaining;
        if (teams[player_team].loan_remaining == 0) {
            teams[player_team].loan_rate = 10;
            teams[player_team].loan_races_left = 0;
            teams[player_team].loan = 0;
        }
        for (i = 0; i < 0x20; i = i + 1) {
            teams[player_team].loan_interest =
                teams[player_team].loan_interest +
                (int)((unsigned int)teams[player_team].loan_rate * loan_remaining) / 0x640;
            loan_remaining = loan_remaining - loan_remaining / 0x20;
        }
        teams[player_team].total_debt =
            teams[player_team].loan_interest +
            teams[player_team].loan;
        teams[player_team].loan_instalment =
            (int)((unsigned int)teams[player_team].loan_rate *
            teams[player_team].loan_remaining) / 0x640 +
            (teams[player_team].loan >> 5);
    }
}
