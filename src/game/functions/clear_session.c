/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
#include <string.h>

extern char unread_session_flag_1;
extern char unread_session_flag_2;
extern long session_over_ticks;
extern short cars_finished;
extern char car_incident_was_reported;
extern short track_points;
extern short ticks_between_cars;
extern short kept_ticks_between_cars;
extern unsigned char session_type;
extern short ticks_to_next_car;
extern short running_team;
extern short first_running_team;
extern short running_seat;

void copy_performance_to_cars(void);
int count_computer_teams(void);
short best_computer_team(int first, int maximum);

void clear_session(void)
{
    copy_performance_to_cars();
    unread_session_flag_1 = 1;
    unread_session_flag_2 = 0;
    session_over_ticks = 0;
    cars_finished = 0;
    memset(&car_incident_was_reported, 0, 0x27);
    ticks_between_cars = track_points / count_computer_teams();
    kept_ticks_between_cars = ticks_between_cars;
    if (session_type == 1) {
        ticks_between_cars = ticks_between_cars * 4;
    }
    ticks_to_next_car = 0x10;
    running_team = best_computer_team(0, 0xd);
    first_running_team = running_team;
    running_seat = 0;
}
