/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047d350.

#include "team.h"

extern short race_index;
extern int goods_values[];
extern unsigned char goods_flags[];

unsigned int licence_value(int team, int goods, int races)
{
    unsigned int result;
    int percent_for_place [17];

    percent_for_place[0] = 0x8c;
    percent_for_place[1] = 0x87;
    percent_for_place[2] = 0x82;
    percent_for_place[3] = 0x7d;
    percent_for_place[4] = 0x78;
    percent_for_place[5] = 0x73;
    percent_for_place[6] = 0x6e;
    percent_for_place[7] = 0x69;
    percent_for_place[8] = 100;
    percent_for_place[9] = 100;
    percent_for_place[10] = 100;
    percent_for_place[0xb] = 0x5f;
    percent_for_place[0xc] = 0x5f;
    percent_for_place[0xd] = 0x5a;
    percent_for_place[0xe] = 0x5a;
    percent_for_place[0xf] = 0x5a;
    percent_for_place[0x10] = 0x5a;
    result = goods_values[goods] * races * 1000;
    if (5 < race_index) {
        if ((goods_flags[goods] & 8) != 0) {
            result = percent_for_place[0x10 - (unsigned int)teams[team].position] * result;
        }
        else {
            result = percent_for_place[teams[team].position] * result;
        }
        result = result / 100;
    }
    return result;
}
