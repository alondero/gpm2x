/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e0580.

#include "team.h"

extern int page_choice_1;
extern int active_control;
int advance_game(char key);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int icon_bar_action(void);
int leave_office_pages(void);

void rules_page_action(void)
{
    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_office_pages();
        break;
    case 2:
        if (teams[0].scenario != 0) {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 3) {
                dim_control(2, 0);
            }
            undim_control(3, 0);
        }
        else {
            page_choice_1 = page_choice_1 + 1;
            if (page_choice_1 == 2) {
                dim_control(2, 0);
            }
            undim_control(3, 0);
        }
        show_page(0);
        break;
    case 3:
        page_choice_1 = page_choice_1 - 1;
        if (page_choice_1 == 0) {
            dim_control(3, 0);
        }
        undim_control(2, 0);
        show_page(0);
        break;
    default:
        icon_bar_action();
        break;
    }
}
