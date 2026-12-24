/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b270.

#include "team.h"
int contract_is_signed(int team, int role);
struct contract *next_contract(int team, int role);

unsigned int next_contract_salary(unsigned int team, unsigned int role)
{
    struct contract *contract;

    if (contract_is_signed(team, role) != 0) {
        contract = next_contract(team, role);
        return contract->salary;
    }
    else {
        return 0;
    }
}
