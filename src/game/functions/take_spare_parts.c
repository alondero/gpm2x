/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045c000.

#include "transport.h"

extern short page_context;
extern unsigned char session_type;

unsigned int take_spare_parts(unsigned int team, int work)
{
    if ((session_type != 0) && (page_context == 5)) {
        if (work <= team_transport[team].taken[5]) {
            team_transport[team].taken[5] =
                team_transport[team].taken[5] - work;
        }
        else {
            return 0;
        }
    }
    return 1;
}
