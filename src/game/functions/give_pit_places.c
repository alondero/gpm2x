/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005117d0.

#include "transport.h"

void rank_mechanics();

void give_pit_places()
{
    unsigned char the_values[16];
    unsigned char the_counter;

    the_counter = 0;
    rank_mechanics(6, the_values);
    for (; the_counter < 0xd; the_counter++) {
        team_transport[the_values[the_counter]].unread_5e = the_counter * 5;
    }
}
