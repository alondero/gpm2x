/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045ad50.

#include "network_state.h"
#include "team.h"
#include "control.h"
#include "part.h"
#include "race_action.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int page_event;
extern int page_flags;
extern int marked_part;
extern int page_choice_1;
extern int panel_event;
extern int panel_control;
extern char unsaved_changes;
extern short page_context;
extern int panel_flags;
extern char ui_mode;
extern int page_choice_3;
extern int page_choice_2;
extern int active_control;
extern int close_panel();
extern int draw_team_bar();
extern int load_external_part_pictures();
extern int load_internal_part_pictures();
extern int redraw_internal_part();
extern int redraw_external_part();
extern int show_pick_internal_part_panel();
extern int fitted_part();
extern int draw_chassis_weight();
extern int draw_shelf_part();
extern int draw_part_shelf_message();
extern int fit_part();
extern int send_race_action();
extern int send_car_action();

void part_shelf_panel_action(void)
{
    int this_place;
    int part;
    int car_a;
    int i;

    if (ui_mode == 0xa) {
        part = panel_controls[panel_control].value;
    }
    else {
        part = page_controls[active_control].value;
    }
    switch (panel_control) {
    case 0:
        part = marked_part;
        close_panel(0);
        part = teams[page_choice_1].part_owned[page_choice_3][part];
        if (part != 0x10 && parts[(page_choice_3 << 4) + part].cost >= 0) {
            if (fit_part(page_choice_1, page_choice_2, page_choice_3, part, 1) == 0) {
            }
            else {
                unsaved_changes = 1;
                fitted_part(page_choice_1, page_choice_2, page_choice_3, part, 1);
                if (network.mode != 0 && network.player != 0 && page_context == 5) {
                    car_a = page_choice_1 * 3 + page_choice_2;
                    send_race_action(0, car_a, ACTION_FIT_PART, page_choice_3, part);
                }
                else {
                    if (network.mode != 0 && page_context == 0) {
                        car_a = page_choice_1 * 3 + page_choice_2;
                        send_car_action(0, car_a, ACTION_FIT_PART_IN_GARAGE, page_choice_3, part);
                    }
                }
            }
            if (page_choice_3 >= 0xb) {
                load_external_part_pictures();
                redraw_external_part(page_choice_3 - 0xb, 1);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
            }
            else {
                load_internal_part_pictures();
                redraw_internal_part(page_choice_3, 1);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
            }
            draw_team_bar(1);
        }
        return;
    case 1:
        close_panel(0);
        return;
    case 2:
        close_panel(4);
        show_pick_internal_part_panel(page_choice_3);
        return;
    default:
        if (parts[(page_choice_3 << 4) + part].cost < 0) {
            return;
        }
        if (event_is(3) != 0) {
            draw_part_shelf_message(0, 1);
        }
        else {
            if (event_is(1) != 0) {
                draw_part_shelf_message(panel_control - 1, 1);
            }
            else {
                if (flag_is_set(1) != 0) {
                    draw_part_shelf_message(panel_control - 1, 1);
                    for (i = 0; i < 0x10; i++) {
                        if (teams[page_choice_1].part_owned[page_choice_3][i] == part) {
                            break;
                        }
                    }
                    if (marked_part != i) {
                        this_place = marked_part;
                        marked_part = -1;
                        draw_shelf_part(this_place);
                        marked_part = i;
                        draw_shelf_part(i);
                    }
                }
            }
        }
        return;
    }
}
