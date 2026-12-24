/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00455c60.

#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;

void set_default_gears(void)
{
    int divisor;
    int index;

    index = 0;
    divisor = 100 / (chassis[page_choice_1][page_choice_2].gears - 1);
    for (; index < chassis[page_choice_1][page_choice_2].gears;
        index = index + 1) {
        chassis[page_choice_1][page_choice_2].gear_ratio[index] =
            (index + 1) * divisor;
    }
    if (chassis[page_choice_1][page_choice_2].gears == 7) {
        chassis[page_choice_1][page_choice_2].gear_ratio[3] = 0x43;
        chassis[page_choice_1][page_choice_2].gear_ratio[4] = 0x53;
        chassis[page_choice_1][page_choice_2].gear_ratio[5] = 0x61;
    }
}
