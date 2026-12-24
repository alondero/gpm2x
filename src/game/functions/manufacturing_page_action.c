/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00462210.

#include "text.h"
#include "control.h"
#include "part.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern unsigned char part_count[];
extern int active_control;
extern int advance_game();
extern int draw_team_bar();
extern int show_message();
extern int speed_up_control_repeat();
extern int release_control();
extern int icon_bar_action();
extern int leave_car_pages();
extern int show_manufacturing_page();
extern int draw_engineers_split();
extern int draw_engineers_free_time();
extern int engineers_free_time();
extern int draw_manufacturing_row();
extern int book_payment();
extern int money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void manufacturing_page_action(void)
{
    int wanted_time;
    int time_to_share;
    int control_value_8;
    int amount_2;
    int clicked_button;
    unsigned char *part_allocation_9;
    int change;
    int kind_of_button;
    struct line_share *line_share_2;
    int component_4;
    int control_a;
    char text_9[300];

    clicked_button = active_control - 5;
    kind_of_button = clicked_button % 3;
    if (ui_mode == 0xa) {
        control_value_8 = panel_controls[panel_control].value;
    }
    else {
        control_value_8 = page_controls[active_control].value;
    }
    component_4 = control_value_8 + page_choice_1;
    part_allocation_9 = &teams[player_team].part_allocation[component_4];
    line_share_2 = &teams[player_team].line_share[1];
    change = 0;
    amount_2 = 0;
    control_a = active_control;
    switch (active_control) {
    case 0:
        advance_game(0);
        return;
    case 1:
        leave_car_pages();
        return;
    case 2:
        if (page_choice_1 == 0) {
            page_choice_1 = 0xb;
            page_choice_2 = 7;
        }
        else {
            page_choice_1 = 0;
            page_choice_2 = 9;
        }
        show_manufacturing_page();
        return;
    case 3:
        if (line_share_2->overall > 0) {
            (line_share_2->overall)--;
        }
        draw_engineers_split(1);
        return;
    case 4:
        if (line_share_2->overall < 0x64) {
            (line_share_2->overall)++;
        }
        draw_engineers_split(1);
        return;
    default:
        if (chosen_value() >= 0x64) {
            icon_bar_action();
        }
        else {
            if (teams[player_team].part_owned[component_4][part_count[component_4] - 1] == part_count[component_4] - 1) {
                release_control();
                active_control = 0x270f;
                show_message(main_window, load_text(0x1f2c), load_title(0x67), 0);
                return;
            }
            else {
                if (teams[player_team].part_stage[component_4] >= 0xa) {
                    release_control();
                    active_control = 0x270f;
                    show_message(main_window, load_text(0x23a6), load_title(0x67), 0);
                    return;
                }
            }
            if (teams[player_team].part_facility_hired[component_4] == 1) {
                change = 1;
            }
            else {
                if (component_4 <= 7) {
                    if (teams[player_team].facility_state[4] != 2) {
                        change = 2;
                    }
                    else {
                        change = 1;
                    }
                }
                else {
                    if (teams[player_team].facility_state[2] != 2) {
                        change = 2;
                    }
                    else {
                        change = 1;
                    }
                }
            }
            if (change == 2) {
                amount_2 = parts[(part_count[component_4] + (component_4 << 4)) - 1].cost * 2;
                if ((unsigned int)amount_2 < 0x3e8) {
                    amount_2 = 0x3e8;
                }
                sprintf((int)text_9, load_text(0x1d27), money_text(amount_2));
                control_a = active_control;
                release_control();
                active_control = 0x270f;
                if (show_message(main_window, (int)text_9, load_text(0x1d28), 4) == 6) {
                    book_payment(player_team, 0xf, amount_2);
                    teams[player_team].part_facility_hired[component_4] = 1;
                    draw_team_bar(1);
                    active_control = control_a;
                    speed_up_control_repeat();
                }
                else {
                    change = 0;
                    release_control();
                }
            }
            if (change != 0) {
                unsaved_changes = 1;
                if (kind_of_button == 2) {
                    wanted_time = (mouse_x - page_controls[active_control].left) - 0x19;
                    time_to_share = engineers_free_time(player_team) + *part_allocation_9;
                    wanted_time = (time_to_share < wanted_time ? time_to_share : wanted_time) > 0 ? (time_to_share < wanted_time ? time_to_share : wanted_time) : 0;
                    if (time_to_share - wanted_time > 0) {
                        *part_allocation_9 = (char)wanted_time;
                    }
                    else {
                        *part_allocation_9 = (char)time_to_share;
                    }
                }
                else {
                    if (kind_of_button == 0 && engineers_free_time(player_team) > 0) {
                        (*part_allocation_9)++;
                    }
                    else {
                        if (kind_of_button == 1 && *part_allocation_9 > 0) {
                            (*part_allocation_9)--;
                        }
                    }
                }
                draw_manufacturing_row(control_value_8, 1);
                draw_engineers_free_time(1);
                if (change == 2) {
                    release_control();
                }
            }
        }
        return;
    }
}
