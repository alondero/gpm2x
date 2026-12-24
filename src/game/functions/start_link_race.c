/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8ce0.

#include "team.h"

extern unsigned int page_choice_1;
int find_driver(unsigned int team, unsigned int seat);
int stop_time_limit(void);
int go_to_race(void);
int car_is_legal(int team, int seat, unsigned int *problems);
int clear_events(void);
int add_event(unsigned char kind, unsigned char team, unsigned char next);
int start_events(void);

void start_link_race(int team)
{
    int result_2;
    int problems;
    int seat;

    result_2 = 1;
    problems = 0;
    clear_events();
    if ((unsigned int)teams[team].absent == 0) {
        for (seat = 0; seat < 3; seat = seat + 1) {
            if (car_is_legal(team, seat, (unsigned int *)&problems) == 0) {
                if (find_driver(team, seat) != 0) {
                    add_event(10, team, 2, 10, seat, problems, 0xffffffff);
                    result_2 = 0;
                }
            }
        }
    }
    if (result_2 != 0) {
        stop_time_limit();
        page_choice_1 = 0;
        go_to_race();
    }
    else {
        start_events();
    }
}
