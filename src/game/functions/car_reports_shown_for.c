/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046eef0.

#include "team.h"

int car_reports_shown_for(int team)
{
    return teams[team].car_reports_for;
}
