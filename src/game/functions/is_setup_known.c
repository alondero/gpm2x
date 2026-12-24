/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046ee70.

#include "team.h"

int is_setup_known(int team, int seat, int item)
{
    return teams[team].setup_is_known[item][seat];
}
