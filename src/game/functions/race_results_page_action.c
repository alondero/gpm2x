/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e8d00.

#include "control.h"

extern short page_context;
extern char ui_mode;
extern int panel_control;
extern unsigned int team_bar_shown;
extern int active_control;
int advance_game(char key);
int icon_bar_action(void);
int start_session(int session);
int free_race_cars(void);
int next_event(void);
int leave_results_pages();
int show_retirements_page();

void race_results_page_action(void)
{

    switch (active_control) {
    case 0:
        if (team_bar_shown != 0) {
            advance_game(0);
        }
        break;
    case 1:
        free_race_cars();
        switch ((int)page_context) {
        case 0:
            leave_results_pages();
            break;
        case 10:
            next_event();
            break;
        default:
            start_session(1);
            break;
        }
        break;
    case 2:
        if (100 < chosen_value()) {
            icon_bar_action();
        }
        else {
            show_retirements_page();
        }
        break;
    default:
        icon_bar_action();
        break;
    }
}
