/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bbba0.

#include "team.h"

unsigned int copy_better_parts(int team, int other_team, int component);
int part_worth_swapping(int team, int other_team, int component_to_skip);
int rand();

void swap_computer_technology(void)
{
    int the_other_team;
    int the_team;
    int the_count;
    int this_component;

    if ((rand() * 3) / 0x7fff == 0) {
        the_count = 0;
        do {
            the_other_team = (rand() * 0xd) / 0x7fff;
            if ((teams[the_other_team].control != 0) || (teams[the_other_team].position < 3)
                ) {
                the_other_team = -1;
                the_count = the_count + 1;
                if (the_count == 0x32) {
                    return;
                }
            }
        } while (the_other_team == -1);
        the_count = 0;
        do {
            the_team = (rand() * 0xd) / 0x7fff;
            if ((teams[the_team].control != 0) ||
                ((int)(unsigned int)teams[the_team].position < the_other_team)) {
                the_team = -1;
                the_count = the_count + 1;
                if (the_count == 0x32) {
                    return;
                }
            }
        } while (the_team == -1);
        this_component = part_worth_swapping(the_other_team, the_team, 0xffffffff);
        if (((this_component != -1) && (this_component != 10)) && (this_component != 0x12)) {
            copy_better_parts(the_team, the_other_team, this_component);
        }
    }
}
