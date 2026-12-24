/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046edc0.

#include "team.h"


extern int unused_0;
extern int unused_1;

void setup_item_changed(int team, int seat, int item)
{
    teams[team].setup_is_known[item][seat] = 0;
}
