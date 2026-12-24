/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042ae40.

#include "team.h"

int contract_is_signed(int team, int role)
{
    return teams[team].contracts[role + 4].is_signed;
}
