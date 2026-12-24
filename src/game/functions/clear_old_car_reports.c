/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046ef50.

extern short player_team;
void clear_team_car_reports(int team);
int car_reports_shown_for(int team);
void set_car_reports_shown_for(int team, char kind);

void clear_old_car_reports(unsigned int team, int kind)
{
    if (car_reports_shown_for((int)player_team) != kind) {
        clear_team_car_reports(team, 0);
        clear_team_car_reports(team, 1);
        clear_team_car_reports(team, 2);
        set_car_reports_shown_for((int)player_team, kind);
    }
}
