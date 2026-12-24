/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004569e0.

#include "network_state.h"
#include "part.h"
#include "control.h"
#include "team.h"
#include "race_action.h"

extern short page_context;
extern unsigned int kept_choice;
extern int page_choice_1;
extern unsigned int page_choice_2;
extern int page_choice_3;
extern unsigned char unsaved_changes;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(int flags);
int draw_team_bar(unsigned int redraw);
int load_external_part_pictures(void);
int load_internal_part_pictures(void);
int redraw_internal_part(int component, int redraw);
int redraw_external_part(int part_place, int redraw);
int draw_internal_part_row(int part, int redraw);
int fitted_part(int team, int seat, unsigned int component, int part, int mode);
int draw_chassis_weight(unsigned int team, int seat, int x, int y, int redraw);
int show_part_shelf_panel(void);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned int fit_part(int team, int seat, int component, int part, int show_picture);
int send_race_action(int must_be_kept, int car, int action, int param_4, int param_5);
int send_car_action(int must_be_kept, int car, int action, unsigned int param_4, unsigned int param_5);

void pick_internal_part_panel_action(void)
{
    int car_2;
    unsigned int the_part;

    switch (panel_control) {
    case 0:
        part_name(page_choice_1, page_choice_2, page_choice_3, 0, &the_part);
        if (fit_part(page_choice_1, page_choice_2, page_choice_3, the_part, 1) == 0) {
            fitted_part(page_choice_1, page_choice_2, page_choice_3, kept_choice, 1);
        }
        else {
            unsaved_changes = 1;
            if ((network.mode != 0) && ((network.player != 0) && (page_context == 5))) {
                car_2 = page_choice_1 * 3 + page_choice_2;
                send_race_action(0, car_2, ACTION_FIT_PART, page_choice_3, the_part);
            }
            else {
                if ((network.mode != 0) && (page_context == 0)) {
                    car_2 = page_choice_1 * 3 + page_choice_2;
                    send_car_action(0, car_2, ACTION_FIT_PART_IN_GARAGE, page_choice_3, the_part);
                }
            }
        }
        close_panel(0);
        if (0xb <= page_choice_3) {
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
        break;
    case 1:
        fitted_part(page_choice_1, page_choice_2, page_choice_3, kept_choice, 1);
        close_panel(0);
        break;
    case 2:
        close_panel(4);
        show_part_shelf_panel();
        break;
    default:
        if (parts[page_choice_3 * 0x10 + chosen_value()].cost >= 0) {
            the_part = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 2);
            if (chosen_value() != the_part) {
                fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 1);
                car_2 = 0;
                while ((car_2 < 0x10 &&
                    (teams[page_choice_1].part_owned[page_choice_3][car_2] !=
                    the_part))) {
                    car_2 = car_2 + 1;
                }
                draw_internal_part_row(car_2, 1);
                fitted_part(page_choice_1, page_choice_2, page_choice_3, chosen_value(), 1);
                draw_internal_part_row(panel_control - 3, 1);
            }
        }
        break;
    }
}
