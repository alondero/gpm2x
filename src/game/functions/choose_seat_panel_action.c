/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004193c0.

#include "control.h"

extern int page_choice_3;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(unsigned char flags);
int draw_offered_seat(unsigned char flags);
int draw_replaced_driver(unsigned char flags);

void choose_seat_panel_action(void)
{
    switch (panel_control) {
    default:
        if (ui_mode == 10) {
            page_choice_3 = panel_controls[panel_control].value;
        }
        else {
            page_choice_3 = page_controls[active_control].value;
        }
    case 0:
        close_panel(0);
        draw_offered_seat(0);
        draw_replaced_driver(0);
        break;
    }
}
