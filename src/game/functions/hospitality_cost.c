/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a76f0.

#include "sponsor.h"
#include "transport.h"

int hospitality_cost(int team)
{
    int result;

    int sponsors_7;

    sponsors_7 = (unsigned int)team_transport[team].sponsors;
    if (team_transport[team].home_sponsor == 1) {
        sponsors_7 = sponsors_7 + 2;
    }
    result = team_transport[team].hospitality * sponsors_7 * 1000;
    return result;
}
