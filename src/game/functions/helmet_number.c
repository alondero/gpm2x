/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00414580.

#include "driver.h"
#include "team.h"

extern short player_team;

unsigned int helmet_number(int driver)
{
    unsigned int own_helmets[13];
    unsigned int helmet;

    helmet = (unsigned int)drivers[driver].helmet;
    if (helmet == 99) {
        own_helmets[0] = 6;
        own_helmets[1] = 10;
        own_helmets[2] = 0xe;
        own_helmets[3] = 0x11;
        own_helmets[4] = 0x12;
        own_helmets[5] = 0x20;
        own_helmets[6] = 0x21;
        own_helmets[7] = 0x22;
        own_helmets[8] = 0x23;
        own_helmets[9] = 0x24;
        own_helmets[10] = 0x25;
        own_helmets[11] = 0x2b;
        own_helmets[12] = 0x2c;
        if ((drivers[driver].team < 0xd) &&
            (teams[(unsigned int)drivers[driver].team].control != 2)) {
            helmet =
                (unsigned int)teams[(unsigned int)drivers[driver].team].livery;
        }
        else {
            helmet = (unsigned int)teams[player_team].livery;
        }
        helmet = own_helmets[helmet];
    }
    return helmet;
}
