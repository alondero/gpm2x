/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041aef0.

#include "control.h"

extern int page_choice_1;
extern int page_choice_2;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int advance_game(char key);
int leave_staff_pages(void);
int draw_injured_driver_rows(int clear_first, int redraw);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int icon_bar_action(void);

void injured_drivers_page_action(void)
{

    switch(active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        leave_staff_pages();
        break;
    case 2:
        if (chosen_value() > 0x64) {
            icon_bar_action();
        }
        else {
            if (page_choice_1 >= 10) {
                page_choice_1 = page_choice_1 - 10;
                if (page_choice_1 == 0) {
                    dim_control(2, 1);
                }
                draw_injured_driver_rows(1, 1);
            }
            undim_control(3, 1);
        }
        break;
    case 3:
        if (chosen_value() > 0x64) {
            icon_bar_action();
        }
        else {
            if (page_choice_1 < page_choice_2 - 10) {
                page_choice_1 = page_choice_1 + 10;
                if (page_choice_1 + 10 >= page_choice_2) {
                    dim_control(3, 1);
                }
                draw_injured_driver_rows(1, 1);
            }
            undim_control(2, 1);
        }
        break;
    default:
        icon_bar_action();
        break;
    }
}
