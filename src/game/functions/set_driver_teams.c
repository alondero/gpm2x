/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00431880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

#pragma intrinsic(memset)

void set_driver_teams(void)
{
    unsigned char countries[48];
    unsigned char zero_74[30];
    int this_counter = 0;
    unsigned char teams[48] = {
        1, 0xc, 7, 7, 2, 0, 1, 3, 6, 4, 0xb, 6, 5, 2, 0xc, 0xe, 0xe, 10, 0xe, 0xe, 5, 0xe, 0, 0, 0xe, 0xe, 9, 2, 9,
        8, 3, 4, 6, 7, 8, 0xe, 0xe, 0xe, 10, 0xe, 4, 0xe, 0xb, 0xb, 3, 0xc, 5, 1
    };
    unsigned char seat[48];
    unsigned char zero_c4_k[30];
    unsigned char zero_24[30];

    memset(zero_74, 0, 0x1e);
    seat[0] = 0;
    seat[1] = 0;
    seat[2] = 0;
    seat[3] = 2;
    seat[4] = 0;
    seat[5] = 2;
    seat[6] = 1;
    seat[7] = 0;
    seat[8] = 2;
    seat[9] = 2;
    seat[10] = 2;
    seat[0xb] = 0;
    seat[0xc] = 0;
    seat[0xd] = 1;
    seat[0xe] = 2;
    seat[0xf] = 2;
    seat[0x10] = 2;
    seat[0x11] = 1;
    seat[0x12] = 2;
    seat[0x13] = 2;
    seat[0x14] = 1;
    seat[0x15] = 0;
    seat[0x16] = 0;
    seat[0x17] = 1;
    seat[0x18] = 0;
    seat[0x19] = 2;
    seat[0x1a] = 0;
    seat[0x1b] = 2;
    seat[0x1c] = 1;
    seat[0x1d] = 1;
    seat[0x1e] = 1;
    seat[0x1f] = 0;
    seat[0x20] = 1;
    seat[0x21] = 1;
    seat[0x22] = 0;
    seat[0x23] = 2;
    seat[0x24] = 2;
    seat[0x25] = 0;
    seat[0x26] = 0;
    seat[0x27] = 1;
    seat[0x28] = 1;
    seat[0x29] = 1;
    seat[0x2a] = 0;
    seat[0x2b] = 1;
    seat[0x2c] = 2;
    seat[0x2d] = 1;
    seat[0x2e] = 2;
    seat[0x2f] = 2;
    memset(zero_c4_k, 0, 0x1e);
    countries[0] = 0xd;
    countries[1] = 6;
    countries[2] = 4;
    countries[3] = 9;
    countries[4] = 2;
    countries[5] = 6;
    countries[6] = 5;
    countries[7] = 0x13;
    countries[8] = 7;
    countries[9] = 0xd;
    countries[10] = 6;
    countries[0xb] = 0xd;
    countries[0xc] = 0;
    countries[0xd] = 0xd;
    countries[0xe] = 9;
    countries[0xf] = 9;
    countries[0x10] = 6;
    countries[0x11] = 6;
    countries[0x12] = 0;
    countries[0x13] = 6;
    countries[0x14] = 0xd;
    countries[0x15] = 0xd;
    countries[0x16] = 9;
    countries[0x17] = 0x11;
    countries[0x18] = 0x11;
    countries[0x19] = 0x13;
    countries[0x1a] = 0xb;
    countries[0x1b] = 6;
    countries[0x1c] = 6;
    countries[0x1d] = 0;
    countries[0x1e] = 0xd;
    countries[0x1f] = 9;
    countries[0x20] = 2;
    countries[0x21] = 0x13;
    countries[0x22] = 0x12;
    countries[0x23] = 4;
    countries[0x24] = 6;
    countries[0x25] = 9;
    countries[0x26] = 6;
    countries[0x27] = 4;
    countries[0x28] = 0;
    countries[0x29] = 6;
    countries[0x2a] = 9;
    countries[0x2b] = 9;
    countries[0x2c] = 0x16;
    countries[0x2d] = 6;
    countries[0x2e] = 6;
    countries[0x2f] = 9;
    memset(zero_24, 0, 0x1e);
    for (this_counter = 0; this_counter < 0x30; this_counter = this_counter + 1) {
        drivers[this_counter].seat = seat[this_counter];
        drivers[this_counter].team = teams[this_counter];
        drivers[this_counter].country = countries[this_counter];
    }
}
