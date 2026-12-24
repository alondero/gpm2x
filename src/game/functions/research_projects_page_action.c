/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00478620.

#include "control.h"

extern int page_choice_2;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int advance_game(char key);
int show_main_page(void);
int icon_bar_action(void);
int show_staff_time_panel(int line);
int show_research_project_page(void);

void research_projects_page_action(void)
{

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        show_main_page();
        break;
    case 2:
        show_staff_time_panel(0);
        break;
    case 3:
        show_staff_time_panel(2);
        break;
    case 4:
        show_staff_time_panel(1);
        break;
    default:
        if (chosen_value() >= 100) {
            icon_bar_action();
        }
        else {
            page_choice_2 = active_control - 5;
            show_research_project_page();
        }
        break;
    }
}
