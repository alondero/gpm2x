/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d0200.

#include "rules.h"
#include "chassis.h"
#include "team.h"

int name_chassis(int team, int seat);
unsigned char fitted_part(int team, int seat, unsigned int component, unsigned char part, int mode);
unsigned char * newest_part(int team, int component);

void build_chassis(int team, int seat, int season)
{
    int component;
    int part;

    chassis[team][seat].season_built = season;
    name_chassis(team, seat);
    for (component = 0; component < 0x13; component = component + 1) {
        part = newest_part(team, component);
        part = (unsigned int)teams[team].part_owned[component][part];
        if ((int)rules.newest_legal_part[component] < part) {
            part = (unsigned int)rules.newest_legal_part[component];
        }
        fitted_part(team, seat, component, part, 1);
        chassis[team][seat].condition[component] = 100;
    }
}
