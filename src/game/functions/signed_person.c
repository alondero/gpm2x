/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042ae80.

#include "team.h"

int contract_is_signed(int team, int role);

unsigned int signed_person(int team, int role)
{
    if (contract_is_signed(team, role) != 0) {
        return (unsigned int)teams[team].contracts[role + 4].person;
    }
    else {
        return 0xffffffff;
    }
}
