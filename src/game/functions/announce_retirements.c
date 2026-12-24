/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004abad0.

#include "car.h"
#include "driver.h"

int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
int rand();

void announce_retirements(void)
{
    int the_table[39];
    int this_table_count;
    int this_index;
    int this_active_count;
    int the_valid;
    int this_other_count;

    this_active_count = 0;
    this_table_count = 0;
    this_other_count = 0;
    for (this_index = 0; this_index < 0x27; this_index++) {
        if ((cars[this_index].status == STATUS_RACE) ||
            (cars[this_index].status == STATUS_OUT_OF_RACE)) {
            the_valid = 1;
        }
        else {
            the_valid = 0;
        }
        if (the_valid == 0) {
            goto scan_bottom;
        }
        this_active_count++;
        if (cars[this_index].state == CAR_OUT) {
            the_table[this_table_count] =
                (int)drivers[cars[this_index].driver].id;
            this_table_count++;
        }
        else {
            this_other_count++;
        }
    scan_bottom:
        ;
    }
    if (1 < this_table_count) {
        if (7 < this_table_count) {
            if ((rand() * 3) / 0x7fff == 0) {
                this_index = (rand() * 3) / 0x7fff;
                play_commentary(0x42, 0, 3, the_table[this_index], the_table[this_index + 1], the_table[this_index + 2], 0);
            }
            else {
                play_commentary(0x42, 0, 2, this_other_count, 0, 0, 0);
            }
        }
        else {
            play_commentary(0x42, 0, 1, this_table_count, 0, 0, 0);
        }
    }
}
