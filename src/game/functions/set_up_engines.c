/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00431410.

#include "engine.h"

int set_engine_acceleration(void);
int find_engine_ranges(void);

void set_up_engines(void)
{
    unsigned char country [16];
    int the_engine;
    unsigned char manufacturer [16];
    unsigned int price [16];
    unsigned char engine_values [32];

    the_engine = 0;
    country[0] = 9;
    country[1] = 4;
    country[2] = 0xf;
    country[3] = 4;
    country[4] = 0xd;
    country[5] = 6;
    country[6] = 6;
    country[7] = 0xd;
    country[8] = 9;
    country[9] = 4;
    country[10] = 2;
    country[0xb] = 2;
    country[0xc] = 0xd;
    country[0xd] = 0xd;
    country[0xe] = 4;
    country[0xf] = 0xd;
    engine_values[0] = 2;
    engine_values[1] = 2;
    engine_values[2] = 2;
    engine_values[3] = 1;
    engine_values[4] = 0;
    engine_values[5] = 1;
    engine_values[6] = 2;
    engine_values[7] = 0;
    engine_values[8] = 2;
    engine_values[9] = 1;
    engine_values[10] = 1;
    engine_values[0xb] = 2;
    engine_values[0xc] = 1;
    engine_values[0xd] = 1;
    engine_values[0xe] = 0;
    engine_values[0xf] = 0;
    engine_values[0x10] = 9;
    engine_values[0x11] = 6;
    engine_values[0x12] = 7;
    engine_values[0x13] = 5;
    engine_values[0x14] = 6;
    engine_values[0x15] = 4;
    engine_values[0x16] = 8;
    engine_values[0x17] = 3;
    engine_values[0x18] = 7;
    engine_values[0x19] = 7;
    engine_values[0x1a] = 6;
    engine_values[0x1b] = 7;
    engine_values[0x1c] = 5;
    engine_values[0x1d] = 4;
    engine_values[0x1e] = 5;
    engine_values[0x1f] = 6;
    price[0] = 0;
    price[1] = 3000000;
    price[2] = 0;
    price[3] = 1500000;
    price[4] = 2000000;
    price[5] = 1000000;
    price[6] = 4000000;
    price[7] = 750000;
    price[8] = 0;
    price[9] = 0x225510;
    price[10] = 0x1ab3f0;
    price[0xb] = 10000;
    price[0xc] = 3500000;
    price[0xd] = 2500000;
    price[0xe] = 900000;
    price[0xf] = 500000;
    manufacturer[0] = 0;
    manufacturer[1] = 1;
    manufacturer[2] = 2;
    manufacturer[3] = 3;
    manufacturer[4] = 4;
    manufacturer[5] = 5;
    manufacturer[6] = 6;
    manufacturer[7] = 7;
    manufacturer[8] = 8;
    manufacturer[9] = 9;
    manufacturer[10] = 10;
    manufacturer[0xb] = 0xb;
    manufacturer[0xc] = 2;
    manufacturer[0xd] = 2;
    manufacturer[0xe] = 0xe;
    manufacturer[0xf] = 0xf;
    for (; the_engine < 0x10; the_engine = the_engine + 1) {
        engines[the_engine].country = (unsigned short)country[the_engine];
        engines[the_engine].contract_type = (unsigned short)engine_values[the_engine];
        engines[the_engine].price = 0;
        if (engines[the_engine].contract_type < 2) {
            engines[the_engine].price = price[the_engine];
        }
        engines[the_engine].quality = engine_values[the_engine + 0x10];
        engines[the_engine].manufacturer = manufacturer[the_engine];
    }
    engines[0].weight = 0x87;
    engines[1].weight = 0x7d;
    engines[2].weight = 0x82;
    engines[3].weight = 0x99;
    engines[4].weight = 0x7f;
    engines[5].weight = 0x9d;
    engines[6].weight = 0x8e;
    engines[7].weight = 0x7e;
    engines[8].weight = 0x85;
    engines[9].weight = 0x99;
    engines[10].weight = 0x8d;
    engines[11].weight = 0x7b;
    engines[12].weight = 0x82;
    engines[13].weight = 0x82;
    engines[14].weight = 0x6e;
    engines[15].weight = 0xaf;
    engines[0].horsepower = 0x2c6;
    engines[1].horsepower = 0x29e;
    engines[2].horsepower = 0x2a8;
    engines[3].horsepower = 0x2a3;
    engines[4].horsepower = 0x294;
    engines[5].horsepower = 0x2da;
    engines[6].horsepower = 700;
    engines[7].horsepower = 0x280;
    engines[8].horsepower = 0x2b2;
    engines[9].horsepower = 0x2d0;
    engines[10].horsepower = 0x2c6;
    engines[11].horsepower = 0x2b7;
    engines[12].horsepower = 0x2ad;
    engines[13].horsepower = 0x280;
    engines[14].horsepower = 0x28a;
    engines[15].horsepower = 700;
    find_engine_ranges();
    set_engine_acceleration();
}
