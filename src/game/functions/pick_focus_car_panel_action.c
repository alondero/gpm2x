/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00526d10.

#include "control.h"

extern int panel_control;
extern int active_control;
extern short focus_choice;
extern short view_follows_focus;
extern short view_car;
extern short focus_choices[];
extern signed char ui_mode;
void close_panel();
void enable_race_menus();
int find_control();
void set_controls_on();
void draw_control();
void draw_view_car();
void draw_focus_car_row();

void pick_focus_car_panel_action(void)
{
    int the_ii;
    int the_jj;

    if (panel_control == 0 || panel_control == 1) {
        close_panel(0);
        enable_race_menus();
        if (panel_control == 0) {
            view_car = focus_choices[focus_choice];
            view_follows_focus = 0;
            the_jj = find_control(-3);
            set_controls_on(the_jj, the_jj, 1, 1);
            draw_control(the_jj, 0);
            the_jj = find_control(-2);
            set_controls_on(the_jj, the_jj, 0, 1);
            draw_control(the_jj, 0);
            draw_view_car(1);
        }
    } else {
        the_ii = focus_choice;
        if (ui_mode == 10) {
            focus_choice = (short)panel_controls[panel_control].value;
        } else {
            focus_choice = (short)page_controls[active_control].value;
        }
        if (focus_choice != the_ii) {
            draw_focus_car_row(focus_choice, 1);
            draw_focus_car_row(the_ii, 1);
        }
    }
}
