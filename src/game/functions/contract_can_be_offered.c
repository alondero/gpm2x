/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b140.

#include "driver.h"

unsigned char * next_contract(int team, int role);
int find_driver(unsigned int team, unsigned int seat);

unsigned int contract_can_be_offered(unsigned int team, unsigned int seat)
{
    int driver_index;
    char *info;

    driver_index = find_driver(team, seat) - 1;
    info = (char *)next_contract(team, seat);
    if ((unsigned int)(unsigned char)info[48] != 0) {
        if (driver_index >= 0) {
            if ((int)drivers[driver_index].contract_races_left >= (int)*(short *)&info[50]) {
                return 0;
            }
        }
    }
    return 1;
}
