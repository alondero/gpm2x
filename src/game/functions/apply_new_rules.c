/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3a60.

#include "rules.h"

extern short race_index;
extern char season_number;
int add_event(unsigned char kind, unsigned char team, unsigned char next);

void apply_new_rules(void)
{
    int the_loop;
    int the_mask;

    the_mask = 0;
    the_mask = ((unsigned int)rules.banned_driver_aids) ^ (unsigned int)rules.next_banned_driver_aids;
    rules.banned_driver_aids = rules.next_banned_driver_aids;
    for (the_loop = 0; the_loop < 0x13; the_loop = the_loop + 1) {
        if (rules.newest_legal_part[the_loop] != rules.next_legal_part[the_loop]) {
            the_mask = the_mask | 1 << (the_loop + 9);
        }
        rules.newest_legal_part[the_loop] = rules.next_legal_part[the_loop];
    }
    if (rules.next_engine_capacity != rules.engine_capacity) {
        the_mask = the_mask | 0x20000000;
        rules.last_engine_capacity = rules.engine_capacity;
        rules.engine_capacity = rules.next_engine_capacity;
    }
    if (rules.minimum_weight != rules.next_minimum_weight) {
        the_mask = the_mask | 0x10000000;
        rules.minimum_weight = rules.next_minimum_weight;
    }
    rules.changed_rules = the_mask;
    if ((rules.changed_rules != 0) &&
        (((unsigned int)(unsigned char)season_number != 9) || ((int)rules.races_in_season > race_index + 1))) {
        add_event(1, 0, 1, 1, the_mask, 0xffffffff);
    }
}
