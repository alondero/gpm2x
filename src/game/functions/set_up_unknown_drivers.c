/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042b670.

#include "driver.h"

int memset();
int rand();

void set_up_unknown_drivers(void)
{
    char zero_6[96];
    int the_table[56];
    int this_index;
    int this_random;
    unsigned int this_loop;
    int this_values[13];

    the_table[0xc] = 0x19;
    the_table[0xd] = 0x18;
    the_table[0xe] = 0x15;
    the_table[0xf] = 0x2d;
    the_table[0x10] = 0x25;
    the_table[0x11] = 0x29;
    the_table[0x12] = 0x13;
    the_table[0x13] = 10;
    the_table[0x14] = 0xe;
    the_table[0x15] = 0xf;
    the_table[0x16] = 0x10;
    the_table[0x17] = 0x12;
    the_table[0x18] = 0x23;
    the_table[0x19] = 0x24;
    the_table[0] = 0x2b;
    the_table[1] = 0x4b;
    the_table[2] = 0x3b;
    the_table[3] = 0x43;
    the_table[4] = 0x3d;
    the_table[5] = 0x49;
    the_table[6] = 0x32;
    the_table[7] = 0x36;
    the_table[8] = 0x33;
    the_table[9] = 0x37;
    the_table[10] = 0x3c;
    the_table[0xb] = 0x44;
    this_values[0] = 0x1e;
    this_values[1] = 0x1a;
    this_values[2] = 0x19;
    this_values[3] = 0x21;
    this_values[4] = 0x1d;
    this_values[5] = 0x20;
    this_values[6] = 0x1c;
    this_values[7] = 0x1e;
    this_values[8] = 0x1e;
    this_values[9] = 0x19;
    this_values[10] = 0x1b;
    this_values[0xb] = 0x19;
    this_loop = 0;
    the_table[0x1a] = 0;
    the_table[0x1b] = 1;
    the_table[0x1c] = 2;
    the_table[0x1d] = 2;
    the_table[0x1e] = 3;
    the_table[0x1f] = 4;
    the_table[0x20] = 5;
    the_table[0x21] = 6;
    the_table[0x22] = 6;
    the_table[0x23] = 7;
    the_table[0x24] = 0xc;
    the_table[0x25] = 9;
    the_table[0x26] = 9;
    the_table[0x27] = 10;
    the_table[0x28] = 0xb;
    the_table[0x29] = 0xc;
    the_table[0x2a] = 0xd;
    the_table[0x2b] = 0xd;
    the_table[0x2c] = 0xe;
    the_table[0x2d] = 0xf;
    the_table[0x2e] = 0xf;
    the_table[0x2f] = 0x10;
    the_table[0x30] = 0x11;
    the_table[0x31] = 0x12;
    the_table[0x32] = 0x12;
    the_table[0x33] = 4;
    the_table[0x34] = 0x14;
    the_table[0x35] = 9;
    the_table[0x36] = 9;
    the_table[0x37] = 9;
    memset(zero_6, 0, 0x60);
    for (this_loop = 0x30, this_index = 0; (int)this_loop < 0x4e; this_loop = this_loop + 1, this_index = this_index + 1) {
        drivers[this_loop].id = (unsigned char)this_loop;
        drivers[this_loop].team = 0xe;
        drivers[this_loop].helmet = (unsigned char)this_loop;
        drivers[this_loop].age = (rand() * 6) / 0x7fff + 0x12;
        drivers[this_loop].salary = 10000;
        drivers[this_loop].race_bonus = 500;
        drivers[this_loop].championship_bonus = 5000;
        drivers[this_loop].team = 0xe;
        drivers[this_loop].seat = 2;
        drivers[this_loop].contract_races_left = 0;
        drivers[this_loop].contract_races = 0;
        drivers[this_loop].country = (char)the_table[this_index + 0x1a];
        drivers[this_loop].latest_position = 0xff;
        memset(drivers[this_loop].result, -1, 0x11);
    }
    for (this_loop = 0; (int)this_loop < 7; this_loop = this_loop + 1) {
        do {
            this_values[0xc] = (rand() * 0x1e) / 0x7fff + 0x1e;
        } while (drivers[this_values[0xc]].pays_to_drive != 0);
        this_random = (rand() * 6) / 0x7fff;
        this_random = (this_random < 7 ? this_random : 7) > 1 ? (this_random < 7 ? this_random : 7) : 1;
        drivers[this_values[0xc]].pays_to_drive = 1;
        drivers[this_values[0xc]].asking_price = this_random * 500000;
        drivers[this_values[0xc]].race_bonus = 0;
        drivers[this_values[0xc]].championship_bonus = 0;
        drivers[this_values[0xc]].salary =
            drivers[this_values[0xc]].asking_price;
    }
    for (this_loop = 0; this_loop < 0xe; this_loop = this_loop + 1) {
        drivers[the_table[this_loop + 0xc]].helmet = 99;
        drivers[the_table[this_loop + 0xc]].age = (rand() * 5) / 0x7fff + 0x12;
        for (this_index = 0; this_index < 0xc; this_index = this_index + 1) {
            (&drivers[the_table[this_loop + 0xc]].character)[this_index] = (unsigned char)((rand() * 2) / 0x7fff);
        }
        drivers[the_table[this_loop + 0xc]].experience = 0;
        drivers[the_table[this_loop + 0xc]].races = 0;
        drivers[the_table[this_loop + 0xc]].contract_races_left = 0;
        drivers[the_table[this_loop + 0xc]].contract_races = 0;
    }
    for (this_loop = 0; this_loop < 0xc; this_loop = this_loop + 1) {
        drivers[the_table[this_loop]].age = (char)this_values[this_loop];
        drivers[the_table[this_loop]].experience = (rand() * 3) / 0x7fff + 1;
    }
    drivers[1].contract_races_left = 0;
    drivers[42].contract_races_left = 0;
}
