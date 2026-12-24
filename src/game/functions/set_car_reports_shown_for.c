/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046ef20.

#include "team.h"

void set_car_reports_shown_for(int team, char kind)
{
    teams[team].car_reports_for = kind;
}
