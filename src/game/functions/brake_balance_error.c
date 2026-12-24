/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e2630.

#include "chassis.h"

extern unsigned char setup_error_found;
int ideal_brake_balance(int team, int seat);

unsigned int brake_balance_error(int team, int second)
{
    int brake_balance;
    int the_fitted_balance;

    brake_balance = ideal_brake_balance(team, second);
    the_fitted_balance = (int)*(short *)&((unsigned char (*)[0x90])((int)&chassis[team][0].brake_balance))[second][0];
    if (brake_balance - 2 > the_fitted_balance) {
        setup_error_found = 1;
        return 1;
    }
    else {
        if (brake_balance + 2 < the_fitted_balance) {
            setup_error_found = 1;
            return 2;
        }
    }
    return 0;
}
