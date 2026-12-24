/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a1eb0.

extern short race_team;
extern short focus_car;
extern char unread_race_flag_2;
extern short race_seat;
int update_race_panel(unsigned int mask, unsigned int now);
int team_car(int seat, int team);
int next_team_with_control(int team, unsigned int control);
int next_running_seat(unsigned int team, int seat);

void watch_next_team(void)
{
    race_team = next_team_with_control((int)race_team, 1);
    race_seat = next_running_seat((int)race_team, 0);
    focus_car = team_car((int)race_seat, (int)race_team);
    unread_race_flag_2 = 0;
    update_race_panel(0xffff, 1);
}
