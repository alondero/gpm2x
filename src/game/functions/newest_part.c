/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c9950.

#include "team.h"

int newest_part(int team, int component)
{
    unsigned char *the_ptr;
    int the_count;

    the_count = 0;
    the_ptr = teams[team].part_owned[component];
    for (; the_count < 0x10; the_count++) {
        if (*the_ptr++ == 0x10) {
            return the_count - 1;
        }
    }
}
