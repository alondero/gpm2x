/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d1fa0.

#include "team.h"

extern int unused_0;
extern int first_team_parts[][0x1a];

void keep_first_team_parts(void)
{
    int component;
    int the_part;

    for (component = 0; component < 0x13; component = component + 1) {
        for (the_part = 0; the_part < 0x10; the_part = the_part + 1) {
            first_team_parts[component][the_part] =
                (unsigned int)teams[0].part_owned[component][the_part];
        }
    }
}
