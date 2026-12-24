/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c8680.

#include "rules.h"
#include "chassis.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern short car_count;
extern short race_index;
extern unsigned char part_count[];
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
void add_event(unsigned char kind, unsigned char team, unsigned char next, ...);
int newest_part(int team, int component);
void add_news(unsigned int kind, unsigned int subject, unsigned int other_subject);
int rand();

void punish_illegal_cars(unsigned char *teams_done)
{
    int override_level_5;
    int the_not_two;
    int amount_5;
    int this_small_level;
    int seat;
    int inner_9;
    int car;
    int component;
    int team;
    int flagged_2;
    unsigned int the_part;

    for (car = 0; car_count > car; car = car + 1) {
        if (cars[car].status < STATUS_NOT_RUNNING) {
            flagged_2 = 0;
            team = (int)cars[car].team;
            seat = (unsigned int)drivers[cars[car].driver].seat;
            if ((rules.banned_driver_aids & chassis[team][seat].driver_aids) != 0) {
                flagged_2 = 1;
            }
            for (inner_9 = 0; inner_9 < 0x10; inner_9 = inner_9 + 1) {
                if (inner_9 >= 10) {
                    component = inner_9 + 1;
                }
                else {
                    component = inner_9;
                }
                part_name(team, seat, component, 0, &the_part);
                if ((unsigned char)part_count[component] - 1 == the_part) {
                    the_part = newest_part(team, component);
                }
                if ((int)rules.newest_legal_part[component] < (int)the_part) {
                    flagged_2 = 1;
                }
            }
            if (flagged_2 != 0) {
                teams[team].times_cheated++;
                the_part = (unsigned int)teams[team].times_cheated;
                if (((((int)((0x13 - (unsigned int)teams[team].position) * rand()) / 0x7fff < (int)the_part) ||
                    ((rules.banned_driver_aids & (chassis[team][seat].driver_aids & 4 | 0x40)) != 0)) ||
                    (chassis[team][seat].weight < rules.minimum_weight)) &&
                    (teams_done[team] == 0)) {
                    amount_5 = 0;
                    this_small_level = 0;
                    the_not_two = 0;
                    override_level_5 = 0;
                    if ((the_part == 3) || (the_part == 4)) {
                        amount_5 = the_part * 10000;
                    }
                    else if (4 < (int)the_part) {
                        amount_5 = the_part * 100000;
                    }
                    if (the_part == 2) {
                        this_small_level = 1;
                        override_level_5 = 2;
                    }
                    else if ((int)the_part >= 5) {
                        this_small_level = 2;
                        override_level_5 = 2;
                    }
                    if ((rand() * 10) / 0x7fff > 5) {
                        override_level_5 = 1;
                    }
                    if (the_part != 2) {
                        the_not_two = 1;
                    }
                    add_event(2, team, 1, 2, seat, the_part, amount_5, this_small_level, the_not_two, car, 0xffffffff);
                    if (((race_index & 7) == 0) && (teams[team].control == 0)) {
                        add_news(0x10, team, ((rand() * 10) / 0x7fff) << 2);
                    }
                    teams_done[team] = 1;
                }
                else {
                    teams_done[team] = 0;
                }
            }
        }
    }
}
