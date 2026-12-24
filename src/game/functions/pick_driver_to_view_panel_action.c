/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416ce0.

#include "network_state.h"
#include "control.h"

extern unsigned char page_subject_before;
extern int page_subject;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(unsigned char flags);
int FUN_004148b0(void);
int draw_team_drivers_row(int team, int highlighted);
int set_team_drivers_buttons(void);
int show_page(unsigned int flags);

void pick_driver_to_view_panel_action(void)
{

    switch (panel_control) {
    case 0:
        close_panel(0);
        FUN_004148b0();
        set_team_drivers_buttons();
        show_page(0);
        break;
    case 1:
        close_panel(0);
        page_subject = (unsigned int)page_subject_before;
        if (network.mode != 0) {
            show_page(0);
        }
        break;
    default:
        if (page_subject != chosen_value()) {
            draw_team_drivers_row(page_subject, 0);
            if (ui_mode == '\n') {
                page_subject = panel_controls[panel_control].value;
            }
            else {
                page_subject = page_controls[active_control].value;
            }
            draw_team_drivers_row(page_subject, 1);
        }
        break;
    }
}
