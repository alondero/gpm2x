/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004cd1d0.

#include "staff.h"
#include "team.h"

extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
int strcpy();

void start_staff_contract(int team, int role, int person)
{
    struct contract *contract;

    contract = &teams[team].contracts[role - 4];
    switch(role) {
    case 4:
        designers[person].last_team = designers[person].team;
        designers[person].salary = contract->salary;
        designers[person].race_bonus = contract->race_bonus;
        designers[person].championship_bonus = contract->championship_bonus;
        designers[person].contract_left = contract->races;
        designers[person].contract_length = (unsigned int)designers[person].contract_left;
        designers[person].team = (unsigned char)team;
        designers[person].seasons_without_team = 0;
        strcpy(&designer_names + designers[person].id * 0x14, contract->name);
        break;
    case 5:
        engineers[person].last_team = engineers[person].team;
        engineers[person].salary = contract->salary;
        engineers[person].race_bonus = contract->race_bonus;
        engineers[person].championship_bonus = contract->championship_bonus;
        engineers[person].contract_left = contract->races;
        engineers[person].contract_length = (unsigned int)engineers[person].contract_left;
        engineers[person].team = (unsigned char)team;
        engineers[person].seasons_without_team = 0;
        strcpy(&engineer_names + engineers[person].id * 0x14, contract->name);
        break;
    case 6:
        mechanics[person].last_team = mechanics[person].team;
        mechanics[person].salary = contract->salary;
        mechanics[person].race_bonus = contract->race_bonus;
        mechanics[person].championship_bonus = contract->championship_bonus;
        mechanics[person].contract_left = contract->races;
        mechanics[person].contract_length = (unsigned int)mechanics[person].contract_left;
        mechanics[person].team = (unsigned char)team;
        mechanics[person].seasons_without_team = 0;
        strcpy(&mechanic_names + mechanics[person].id * 0x14, contract->name);
        break;
    case 7:
        commercial_managers[person].last_team = commercial_managers[person].team;
        commercial_managers[person].salary = contract->salary;
        commercial_managers[person].commission = contract->race_bonus;
        commercial_managers[person].race_bonus = contract->race_bonus;
        commercial_managers[person].championship_bonus = contract->championship_bonus;
        commercial_managers[person].contract_left = contract->races;
        commercial_managers[person].contract_length = (unsigned int)commercial_managers[person].contract_left;
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].seasons_without_team = 0;
        strcpy(&commercial_manager_names + commercial_managers[person].id * 0x14, contract->name);
        break;
    }
}
