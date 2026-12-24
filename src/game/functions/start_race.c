/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8b90.

#include "team.h"

extern unsigned int page_choice_1;
int find_driver(unsigned int team, unsigned int seat);
int stop_time_limit(void);
int go_to_race(void);
int car_is_legal(int team, int seat, unsigned int *problems);
int clear_events(void);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
int send_and_start_events(void);
int fit_legal_driver_aids(int team, int seat);

void start_race(void)
{
    int this_flag;
    int other_team;
    unsigned int unread_a;
    unsigned int this_problems;
    int the_seat;

    other_team = 0;
    the_seat = 0;
    unread_a = 0;
    this_flag = 1;
    this_problems = 0;
    clear_events();
    for (; other_team < 0xd; other_team = other_team + 1) {
        if (teams[other_team].absent == 0) {
            for (the_seat = 0; the_seat < 3; the_seat = the_seat + 1) {
                if (car_is_legal(other_team, the_seat, &this_problems) == 0) {
                    if (find_driver(other_team, the_seat) != 0) {
                        add_event(10, other_team, 2, 10, the_seat, this_problems, 0xffffffff);
                        if (teams[other_team].control == 1) {
                            this_flag = 0;
                        }
                        else {
                            fit_legal_driver_aids(other_team, the_seat);
                        }
                    }
                }
            }
        }
    }
    if (this_flag != 0) {
        stop_time_limit();
        page_choice_1 = 0;
        go_to_race();
    }
    else {
        send_and_start_events();
    }
}
