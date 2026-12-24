/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043c260.

#include "team.h"
#include "control.h"

extern char ui_mode;
extern int active_control;
extern int panel_control;
extern char game_difficulty;
extern short career_length;
extern int page_choice_1;
int close_panel(unsigned char flags);
int show_career_options_page(void);
int draw_team_selection_row(int row, int redraw);
int set_up_new_game(void);
int restart_teams_panel(void);

void team_selection_panel_action(void)
{
    int the_old;

    switch(panel_control) {
    case 0:
        close_panel(4);
        teams[0].control = 0;
        teams[page_choice_1].control = 1;
        career_length = 10;
        teams[page_choice_1].difficulty = game_difficulty;
        set_up_new_game();
        restart_teams_panel();
        break;
    case 1:
        close_panel(4);
        show_career_options_page();
        break;
    default:
        the_old = page_choice_1;
        page_choice_1 = ((int)(char)ui_mode == 10 ? panel_controls[panel_control].value : page_controls[active_control].value) - 2;
        if (the_old != page_choice_1) {
            draw_team_selection_row(the_old, 1);
            draw_team_selection_row(page_choice_1, 1);
        }
        break;
    }
}
