/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8dd0.

#include "rules.h"
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern unsigned char part_count[];
int chassis_parts_score(int team, int seat);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned char * newest_part(int team, int component);

int car_is_legal(int team, int seat, unsigned int *problems)
{
    unsigned int the_bits;
    int part_7;
    int the_valid;
    int the_counter;

    the_bits = chassis[team][seat].driver_aids & rules.banned_driver_aids;
    if (the_bits != 0) {
        the_valid = 0;
    }
    else {
        the_valid = 1;
    }
    for (the_counter = 0; the_counter < 0x13; the_counter = the_counter + 1) {
        part_name(team, seat, the_counter, 0, &part_7);
        if ((unsigned char)part_count[the_counter] - 1 == part_7) {
            part_7 = newest_part(team, the_counter);
        }
        if (rules.newest_legal_part[the_counter] < part_7) {
            the_valid = 0;
            the_bits = the_bits | 1 << (the_counter + 9);
        }
    }
    if (chassis_parts_score(team, seat) < rules.minimum_weight) {
        the_bits = the_bits | 0x10000000;
        the_valid = 0;
    }
    *problems = the_bits;
    return the_valid;
}
