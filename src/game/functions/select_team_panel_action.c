/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004467f0.

#include "team.h"

extern unsigned char team_to_select;
extern int panel_control;
extern char game_difficulty;
extern int close_panel();
extern int move_players_first();
extern int next_human_team();
extern int show_quick_start_page();
extern int draw_select_team_row();

void select_team_panel_action(void)
{
    int the_other_team;

    switch (panel_control) {
    case 0:
        teams[next_human_team(0)].control = 0;
        teams[team_to_select].control = 1;
        teams[team_to_select].difficulty = game_difficulty;
        move_players_first();
    case 1:
        close_panel(4);
        show_quick_start_page();
        return;
    default:
        the_other_team = team_to_select;
        team_to_select = panel_control - 2;
        if (team_to_select != the_other_team) {
            draw_select_team_row(the_other_team, 1);
            draw_select_team_row(team_to_select, 1);
        }
        return;
    }
}
