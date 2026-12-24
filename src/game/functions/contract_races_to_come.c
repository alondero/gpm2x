/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b1d0.

#include "driver.h"

unsigned char * next_contract(int team, int role);
unsigned int contract_can_be_offered(unsigned int team, unsigned int seat);
int find_driver(unsigned int team, unsigned int seat);

unsigned int contract_races_to_come(unsigned int team, unsigned int role)
{
    int the_index;
    int the_result;
    unsigned char *the_rec;

    the_index = find_driver(team, role) - 1;
    if ((the_index >= 0) && (contract_can_be_offered(team, role) != 0)) {
        the_rec = next_contract(team, role);
        the_result = (int)drivers[the_index].contract_races_left <= (int)*(short *)(the_rec + 0x32)
            ? (int)*(short *)(the_rec + 0x32) : (int)drivers[the_index].contract_races_left;
        return the_result;
    }
    else {
        return 0;
    }
}
