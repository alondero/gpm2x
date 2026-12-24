/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cce10.

#include "staff.h"

void appoint_assistant(unsigned char team, unsigned int role, int person)
{
    switch(role) {
    case 4:
        designers[person].last_team = designers[person].team;
        designers[person].salary = designers[32].salary;
        designers[person].race_bonus = designers[32].race_bonus;
        designers[person].championship_bonus = designers[32].championship_bonus;
        designers[person].contract_length = designers[32].contract_length;
        designers[person].contract_left = designers[person].contract_length;
        designers[person].team = team;
        designers[person].seasons_without_team = 0;
        break;
    case 5:
        engineers[person].last_team = engineers[person].team;
        engineers[person].salary = engineers[32].salary;
        engineers[person].race_bonus = engineers[32].race_bonus;
        engineers[person].championship_bonus = engineers[32].championship_bonus;
        engineers[person].contract_length = engineers[32].contract_length;
        engineers[person].contract_left = engineers[person].contract_length;
        engineers[person].team = team;
        engineers[person].seasons_without_team = 0;
        break;
    case 6:
        mechanics[person].last_team = mechanics[person].team;
        mechanics[person].salary = mechanics[32].salary;
        mechanics[person].race_bonus = mechanics[32].race_bonus;
        mechanics[person].championship_bonus = mechanics[32].championship_bonus;
        mechanics[person].contract_length = mechanics[32].contract_length;
        mechanics[person].contract_left = mechanics[person].contract_length;
        mechanics[person].team = team;
        mechanics[person].seasons_without_team = 0;
        break;
    case 7:
        commercial_managers[person].last_team = commercial_managers[person].team;
        commercial_managers[person].salary = commercial_managers[32].salary;
        commercial_managers[person].commission = commercial_managers[32].commission;
        commercial_managers[person].race_bonus = commercial_managers[32].race_bonus;
        commercial_managers[person].championship_bonus = commercial_managers[32].championship_bonus;
        commercial_managers[person].contract_length = commercial_managers[32].contract_length;
        commercial_managers[person].contract_left = commercial_managers[person].contract_length;
        commercial_managers[person].team = team;
        commercial_managers[person].seasons_without_team = 0;
        break;
    }
}
