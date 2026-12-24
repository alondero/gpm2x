/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046ec70.

#include "team.h"

int strcpy();

void clear_setup_name(int team, int seat)
{
    strcpy((int)teams[team].setup_name[seat], "???");
}
