/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00513600.

#include "car.h"

extern int tyre_set_before_stop;
extern int pit_stops_context;
extern int pit_stops_seat;
extern int pit_stops_team;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
int next_running_seat();
int team_car();
void limit_fuel();

void choose_pit_car(int team, int seat, int context)
{
    page_choice_1 = team;
    page_choice_2 = next_running_seat(team, seat);
    page_choice_3 = team_car(seat, team);
    limit_fuel(page_choice_3);
    pit_stops_team = team;
    pit_stops_seat = seat;
    pit_stops_context = context;
    tyre_set_before_stop = cars[page_choice_3].tyre_set;
}
