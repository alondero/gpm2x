/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441380.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int find_mechanic();
extern int panel_control;
extern int page_choice_3;
extern int find_commercial_manager();
extern int page_choice_2;
extern int show_customise_engine_panel();
extern int close_panel();
extern int draw_swap_team_row();
extern int find_engineer();
extern int find_designer();
extern int chosen_value;

void swap_team_panel_action(void)
{
    int the_person;
    int the_team;

    switch (panel_control) {
    case 0:
        switch (page_choice_2) {
        case 1:
            the_person = find_designer(chosen_value);
            designers[the_person].team = designers[page_choice_3].team;
            designers[page_choice_3].team = *(char *)&chosen_value;
            break;
        case 2:
            the_person = find_engineer(chosen_value);
            engineers[the_person].team = engineers[page_choice_3].team;
            engineers[page_choice_3].team = *(char *)&chosen_value;
            break;
        case 3:
            the_person = find_mechanic(chosen_value);
            mechanics[the_person].team = mechanics[page_choice_3].team;
            mechanics[page_choice_3].team = *(char *)&chosen_value;
            break;
        case 4:
            the_person = find_commercial_manager(chosen_value);
            commercial_managers[the_person].team = commercial_managers[page_choice_3].team;
            commercial_managers[page_choice_3].team = *(char *)&chosen_value;
            break;
        }
    case 1:
        close_panel(4);
        show_customise_engine_panel(page_choice_2);
        return;
    default:
        the_team = chosen_value;
        chosen_value = panel_control - 2;
        if (the_team != chosen_value) {
            draw_swap_team_row(chosen_value, 1);
            draw_swap_team_row(the_team, 1);
        }
        return;
    }
}
