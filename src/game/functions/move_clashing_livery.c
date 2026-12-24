/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00447770.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern unsigned int page_choice_2;

void move_clashing_livery(unsigned char livery)
{
    int team;

    for (team = 0; team < 0xd; team = team + 1) {
        if ((page_choice_2 != team) &&
            (teams[team].livery == teams[page_choice_2].livery)) {
            teams[team].livery = livery;
            team = 0xe;
        }
    }
}
