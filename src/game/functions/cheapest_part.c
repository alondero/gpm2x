/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046e410.

#include "rules.h"
#include "part.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern unsigned char DAT_0069ced4;

int cheapest_part(int team, int component)
{
    int this_part;
    int this_best;
    int f;
    int the_cost;
    int this_result;

    this_result = 0;
    this_best = 0x7fff;
    for (f = 0; f < rules.newest_legal_part[component]; f = f + 1) {
        this_part = (unsigned int)teams[team].part_owned[component][f];
        the_cost = parts[(component * 0x10) + this_part].cost;
        if (the_cost < this_best) {
            this_best = the_cost;
            this_result = f;
        }
    }
    return this_result;
}
