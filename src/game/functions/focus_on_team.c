/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050be40.

extern short race_team;
extern short focus_car;
extern short race_seat;
extern int page_choice_1;
extern int page_choice_2;
int team_car();
int next_running_seat_after();

void focus_on_team(int team)
{
    page_choice_2 = next_running_seat_after(team, 2);
    race_seat = page_choice_2;
    page_choice_1 = team;
    race_team = page_choice_1;
    focus_car = team * 3;
    focus_car = team_car(page_choice_2, page_choice_1);
}
