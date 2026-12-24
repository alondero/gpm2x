/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c34b0.

#include "team.h"
#include "rules.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int aid_is_banned_first();
extern int team_in_position();
extern int rand();
extern unsigned char part_count[];

void plan_rule_changes(void)
{
    int p;
    int this_team;
    int unread;
    int roll_j;

    p = 0;
    unread = 0;
    for (; p < 0x13; p++) {
        rules.next_legal_part[p] = rules.newest_legal_part[p];
    }
    for (p = 0; p < 3; p++) {
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                do {
                                    roll_j = rand() * 0x13 / 0x7fff;
                                } while (roll_j == 0x12);
                            } while (roll_j == 0xa);
                        } while (roll_j == 0xb);
                    } while (roll_j == 0x10);
                } while (roll_j >= 0x13);
            } while (roll_j == 8);
        } while (roll_j == 9);
        rules.next_legal_part[roll_j] = rules.next_legal_part[roll_j] - (rand() * 3 / 0x7fff + 1);
        if (rules.next_legal_part[roll_j] < 2) {
            rules.next_legal_part[roll_j] = 2;
        }
    }
    do {
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                roll_j = rand() * 0x13 / 0x7fff;
                            } while (roll_j == 0x12);
                        } while (roll_j == 0xa);
                    } while (roll_j == 0xb);
                } while (roll_j == 0x10);
            } while (roll_j >= 0x13);
        } while (roll_j == 8);
    } while (roll_j == 9);
    rules.next_legal_part[roll_j] = rand() * 3 / 0x7fff + rules.next_legal_part[roll_j] + 1;
    if (rules.next_legal_part[roll_j] >= part_count[roll_j] - 1) {
        rules.next_legal_part[roll_j] = part_count[roll_j] - 1;
    }
    rules.next_minimum_weight = rules.minimum_weight;
    if (rand() * 6 / 0x7fff == 1 && rules.next_minimum_weight > 0x1f4) {
        rules.next_minimum_weight = rules.next_minimum_weight - 0x19;
    }
    else {
        if (rand() * 0xc / 0x7fff == 1 && rules.next_minimum_weight < 0x320) {
            rules.next_minimum_weight = rules.next_minimum_weight + 0x19;
        }
    }
    rules.next_engine_capacity = rules.engine_capacity;
    if (rand() * 0x14 / 0x7fff == 1) {
        rules.next_engine_capacity = rules.next_engine_capacity - 5;
    }
    else {
        if (rand() * 0x28 / 0x7fff == 1) {
            rules.next_engine_capacity = rules.next_engine_capacity + 5;
        }
    }
    rules.next_banned_driver_aids = rules.banned_driver_aids;
    this_team = team_in_position(0);
    roll_j = rand() * 2 / 0x7fff + 1;
    for (p = 0; p < 9; p++) {
        if (aid_is_banned_first(p) != 0 && (1 << p & rules.banned_driver_aids) == 0) {
            rules.next_banned_driver_aids = (rules.next_banned_driver_aids) ^ 1 << p;
            roll_j = 1;
            break;
        }
    }
    for (p = 0; p < 9 && roll_j > 0; p++) {
        if (teams[this_team].line_progress[p] >= 0x14 && (1 << p & rules.banned_driver_aids) == 0) {
            rules.next_banned_driver_aids = (rules.next_banned_driver_aids) ^ 1 << p;
            roll_j--;
            break;
        }
    }
    for (p = 0xf; p >= 0; p--) {
        this_team = team_in_position(p);
        if (teams[this_team].control != 2) {
            break;
        }
    }
    roll_j = rand() * 2 / 0x7fff + 1;
    for (p = 0; p < 9 && roll_j > 0; p++) {
        if (teams[this_team].line_progress[p] >= 0xa && (aid_is_banned_first(p) == 0 || (1 << p & rules.banned_driver_aids) != 0) && ((1 << p & rules.next_banned_driver_aids) != 0 || (1 << p & rules.banned_driver_aids) != 0)) {
            rules.next_banned_driver_aids = rules.next_banned_driver_aids & ~(1 << p);
            roll_j--;
            break;
        }
    }
    if (rand() * 6 / 0x7fff == 1) {
        rules.next_legal_part[16] = rules.next_legal_part[16] ^ 1;
    }
}
