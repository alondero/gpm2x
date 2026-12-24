/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00460130.

#include "part.h"

int fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);

int car_parts_cost(unsigned int team, unsigned int seat)
{
    int component;
    int result;

    result = 0;
    component = 0;
    for (component = 0; component < 0x13; component = component + 1) {
        result = result + parts[fitted_part(team, seat, component, 0, 2) + component * 0x10].cost;
    }
    return result;
}
