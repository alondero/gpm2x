/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00463ea0.

#include "team.h"

int rand();

unsigned int spying_is_discovered(int team)
{
    unsigned int a[31];
    int the_group;

    a[1] = 10;
    a[2] = 0x14;
    a[3] = 0x1e;
    a[4] = 0x28;
    a[5] = 0x32;
    a[6] = 0x14;
    a[7] = 0x1e;
    a[8] = 0x28;
    a[9] = 0x32;
    a[10] = 0x3c;
    a[11] = 0x1e;
    a[0xc] = 0x28;
    a[0xd] = 0x32;
    a[0xe] = 0x3c;
    a[0xf] = 0x46;
    a[0x10] = 0x28;
    a[0x11] = 0x32;
    a[0x12] = 0x3c;
    a[0x13] = 0x46;
    a[0x14] = 0x50;
    a[0x15] = 0x32;
    a[0x16] = 0x3c;
    a[0x17] = 0x46;
    a[0x18] = 0x50;
    a[0x19] = 0x5a;
    a[0x1a] = 0x3c;
    a[0x1b] = 0x46;
    a[0x1c] = 0x50;
    a[0x1d] = 0x5a;
    a[0x1e] = 100;
    the_group = (unsigned int)teams[team].security_adviser;
    a[0] = (unsigned int)teams[team].offences;
    if (a[0] == 0) {
        return 0;
    }
    if (5 < (int)a[0]) {
        a[0] = 5;
    }
    if ((rand() * 100) / 0x7fff < (int)((unsigned int (*)[5])&a[1])[the_group][a[0] - 1]) {
        return 1;
    }
    else {
        return 0;
    }
function_done:
    ;
}
