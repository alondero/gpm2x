/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00441b60.

#include "engine.h"
#include "staff.h"

extern int chosen_value;
extern int page_choice_2;
extern int page_choice_3;
extern int panel_control;
extern int close_panel();
extern int show_customise_engine_panel();
extern int draw_quality_rating_row();

void quality_ratings_panel_action(void)
{
    int row;

    switch (panel_control) {
    case 0:
        switch (page_choice_2) {
        case 1:
            designers[page_choice_3].ability = *(char *)&chosen_value;
            break;
        case 2:
            engineers[page_choice_3].ability = *(char *)&chosen_value;
            break;
        case 3:
            mechanics[page_choice_3].ability = *(char *)&chosen_value;
            break;
        case 4:
            commercial_managers[page_choice_3].ability = *(char *)&chosen_value;
            break;
        case 5:
            engines[page_choice_3].quality = *(char *)&chosen_value;
            break;
        }
    case 1:
        close_panel(4);
        show_customise_engine_panel(page_choice_2);
        return;
    default:
        row = chosen_value;
        chosen_value = panel_control - 2;
        if (chosen_value != row) {
            draw_quality_rating_row(panel_control - 2, 1);
            draw_quality_rating_row(row, 1);
        }
        return;
    }
}
