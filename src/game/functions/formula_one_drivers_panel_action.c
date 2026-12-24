/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a9b0.

#include "control.h"

extern unsigned int page_choice_1;
extern unsigned int marked_driver;
extern unsigned int marked_driver_row;
extern unsigned int page_subject;
extern unsigned int panel_control;
int close_panel(unsigned char flags);
int show_pick_driver_to_hire_panel(void);
int open_driver_offer(void);
int draw_formula_one_driver(int control, int redraw);
int draw_formula_one_driver_details(int redraw);

void formula_one_drivers_panel_action(void)
{
    int control;

    switch (panel_control) {
    case 0:
        close_panel(4);
        show_pick_driver_to_hire_panel();
        break;
    case 1:
        close_panel(4);
        page_choice_1 = 0x4e;
        page_subject = 0xe;
        marked_driver = panel_controls[marked_driver_row].value;
        page_choice_1 = marked_driver;
        open_driver_offer();
        break;
    default:
        control = marked_driver_row;
        marked_driver_row = panel_control;
        draw_formula_one_driver(control, 1);
        draw_formula_one_driver(marked_driver_row, 1);
        draw_formula_one_driver_details(1);
        break;
    }
}
