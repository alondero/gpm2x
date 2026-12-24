/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004bf7b0.

#include "part.h"
#include "team.h"

extern unsigned char part_count[];

unsigned int replace_removed_part(int team, int component)
{
    unsigned char *the_part;
    int the_found;
    int this_slot;

    this_slot = 0;
    the_part = teams[team].part_owned[component];
    the_found = 0;
    if ((component != 10) && (component != 0x12)) {
        for (; this_slot < 0x10; this_slot = this_slot + 1) {
            if (((parts[component * 0x10 + this_slot].cost >= 0) &&
                ((unsigned char)part_count[component] - 1 == (unsigned int)*the_part)) &&
                ((unsigned char)part_count[component] - 1 != this_slot)) {
                *the_part = (unsigned char)this_slot;
                the_found = 1;
                goto end;
            }
            else {
                the_part = the_part + 1;
            }
        }
    }
end:
    return the_found;
}
