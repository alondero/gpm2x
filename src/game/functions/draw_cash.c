/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00407c70.

#include "team.h"

void draw_money();

void draw_cash(int team)
{
    int x;

    x = 0x1f4;
    draw_money("", teams[team].cash, x, 4, 7);
}
