/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004244a0.

#include "staff.h"

int rand();

void limit_unemployed_staff(unsigned int role, int person)
{
    switch(role) {
    case 4:
        if (designers[person].team == '\r') {
            if (2 < designers[person].morale) {
                designers[person].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < designers[person].ability) {
                designers[person].ability = (char)((rand() * 3) / 0x7fff);
            }
            designers[person].contract_left = 0;
            designers[person].contract_length = (unsigned int)designers[person].contract_left;
        }
        break;
    case 5:
        if (engineers[person].team == '\r') {
            if (2 < engineers[person].morale) {
                engineers[person].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < engineers[person].ability) {
                engineers[person].ability = (char)((rand() * 3) / 0x7fff);
            }
            engineers[person].contract_left = 0;
            engineers[person].contract_length = (unsigned int)engineers[person].contract_left;
        }
        break;
    case 6:
        if (mechanics[person].team == '\r') {
            if (2 < mechanics[person].morale) {
                mechanics[person].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < mechanics[person].ability) {
                mechanics[person].ability = (char)((rand() * 3) / 0x7fff);
            }
            mechanics[person].contract_left = 0;
            mechanics[person].contract_length = (unsigned int)mechanics[person].contract_left;
        }
        break;
    case 7:
        if (commercial_managers[person].team == '\r') {
            if (2 < commercial_managers[person].morale) {
                commercial_managers[person].morale = (short)((rand() * 3) / 0x7fff);
            }
            if (2 < commercial_managers[person].ability) {
                commercial_managers[person].ability = (char)((rand() * 3) / 0x7fff);
            }
            commercial_managers[person].contract_left = 0;
            commercial_managers[person].contract_length = (unsigned int)commercial_managers[person].contract_left;
        }
        break;
    }
}
