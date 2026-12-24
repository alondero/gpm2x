/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046b130.

#include "network_state.h"
#include "text.h"
#include "control.h"
#include "team.h"
#include "chassis.h"
#include "message_type.h"

extern char suspension_chosen[];
extern short player_team;
extern int setup_is_for_testing;
extern short page_context;
extern int circuit_choice_from_setup;
extern int mouse_x;
extern int brake_marker_x;
extern char title_buffer[];
extern int page_flags;
extern int page_choice_1;
extern int mouse_y;
extern int page_choice_2;
extern char page_text[];
extern char unsaved_changes;
extern int page_event;
extern char text_buffer[];
extern int ballast_marker_y;
extern int packet_count;
extern int app_instance;
extern char ui_mode;
extern int main_window;
extern char tunnel_opened_from_setup;
extern int panel_flags;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern int advance_game();
extern int show_main_page();
extern int ready_to_race();
extern int find_driver();
extern int show_drop_down_panel();
extern int show_message();
extern int show_page_busy();
extern int draw_control();
extern int find_control();
extern int stop_page_key_timers();
extern int release_control();
extern int icon_bar_action();
extern int draw_mechanics_bar();
extern int set_default_gears();
extern int draw_gear_ratios();
extern int drag_gear_ratio();
extern int draw_tyre_pressure();
extern int draw_wing_angles();
extern int choose_next_seat();
extern int draw_chassis_weight();
extern int show_wind_tunnel_page();
extern int show_copy_plans_panel();
extern int show_staff_time_panel();
extern int show_car_report_page();
extern int return_to_car_report();
extern int fill_setup_fields();
extern int draw_ballast_marker();
extern int draw_brake_balance();
extern int ideal_centre_of_gravity();
extern int send_car_setup();
extern int clear_setup_name();
extern int setup_item_changed();
extern int send_wing_angles();
extern int send_tyre_pressure();
extern int send_gear_ratios();
extern int show_research_menu_page();
extern int save_or_load();
extern int mechanics_have_work();
extern int take_mechanics_work();
extern int open_testing_page();
extern int open_pit_stops_page();
extern int open_choose_circuit_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern double atan2();
extern int atoi();
extern int sprintf();

void car_setup_page_action(void)
{
    short *brake_balance_9;
    int this_control;
    int the_unread;
    short old_setting;
    int control_value;
    short right_k;
    int flag_2;
    int typed;
    int flag_a;
    short *tyre_pressure_p;

    flag_2 = 0;
    if (ui_mode == 0xa) {
        control_value = panel_controls[panel_control].value;
    }
    else {
        control_value = page_controls[active_control].value;
    }
    flag_a = 0;
    switch (active_control) {
    case -1:
        break;
    case 0:
        if (page_context != 5 && page_context != 7) {
            advance_game(0);
        }
        return;
    case 1:
        if (page_context == 0) {
            show_main_page();
        }
        else {
            if (page_context == 5) {
                if (network.mode != 0 && network.player != 0) {
                    packet_count = 0;
                }
                open_pit_stops_page(player_team, page_choice_2, 0);
            }
            else {
                if (page_context == 7) {
                    if (setup_is_for_testing != 0) {
                        open_testing_page();
                    }
                    else {
                        return_to_car_report();
                    }
                }
                else {
                    if (page_context == 6) {
                        show_research_menu_page();
                    }
                }
            }
        }
        return;
    case 2:
        save_or_load(0x100, "");
        return;
    case 3:
        if (page_context == 6) {
            show_copy_plans_panel();
        }
        else {
            if (save_or_load(0x200, "") == 0) {
                fill_setup_fields();
                show_page_busy(0);
                if (network.mode != 0) {
                    send_car_setup(TO_OTHERS, player_team, page_choice_2);
                }
            }
        }
        return;
    case 4:
        if (choose_next_seat(page_choice_2) != 0) {
            fill_setup_fields();
            show_page_busy(0);
        }
        return;
    case 5:
        show_copy_plans_panel();
        return;
    case 6:
        circuit_choice_from_setup = 1;
        if ((unsigned char)ready_to_race(player_team, 3) != 0) {
            open_choose_circuit_page();
        }
        return;
    case 7:
        tunnel_opened_from_setup = 1;
        show_wind_tunnel_page();
        return;
    case 8:
        if (find_driver(player_team, page_choice_2) != 0) {
            show_car_report_page(4);
        }
        else {
            show_message(main_window, load_text(0x3b6c), load_title(0x3b6b), 0);
        }
        return;
    default:
        icon_bar_action();
        break;
    }
    if (page_context == 6) {
        release_control();
        show_message(main_window, load_text(0x1a06), load_title(0x1a05), 0);
    }
    else {
        unsaved_changes = 1;
        clear_setup_name(player_team, page_choice_2);
        switch (control_value) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (chosen_value() == 1 && chassis[page_choice_1][page_choice_2].gears < 7) {
                if (take_mechanics_work(player_team, 0x19) != 0) {
                    chassis[page_choice_1][page_choice_2].gears++;
                    if (chassis[page_choice_1][page_choice_2].gears == 7) {
                        release_control();
                    }
                    set_default_gears();
                    flag_2 = 1;
                }
                else {
                    release_control();
                }
            }
            else {
                if (chosen_value() == 2 && chassis[page_choice_1][page_choice_2].gears > 4) {
                    if (take_mechanics_work(player_team, 0x19) != 0) {
                        chassis[page_choice_1][page_choice_2].gears--;
                        if (chassis[page_choice_1][page_choice_2].gears == 4) {
                            release_control();
                        }
                        set_default_gears();
                        flag_2 = 1;
                    }
                    else {
                        release_control();
                    }
                }
                else {
                    if (chosen_value() == 3) {
                        if (!(flag_is_set(1) != 0) || (flag_is_set(1) != 0 && mechanics_have_work(player_team, 1) != 0)) {
                            drag_gear_ratio(1);
                        }
                        else {
                            release_control();
                        }
                    }
                    else {
                        if (chosen_value() == 4) {
                            typed = atoi((int)(page_text + active_control * 0x32));
                            typed = (typed < 7 ? typed : 7) > 4 ? (typed < 7 ? typed : 7) : 4;
                            if (chassis[page_choice_1][page_choice_2].gears != typed && take_mechanics_work(player_team, 0x19) != 0) {
                                chassis[page_choice_1][page_choice_2].gears = typed;
                                set_default_gears();
                            }
                            flag_2 = 1;
                        }
                    }
                }
            }
            if (flag_2 == 1) {
                this_control = 0;
                the_unread = 0x69 / (chassis[page_choice_1][page_choice_2].gears - 1);
                draw_gear_ratios(1);
                this_control = find_control(4);
                sprintf((int)(page_text + this_control * 0x32), "%d", chassis[page_choice_1][page_choice_2].gears);
                draw_control(this_control, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 1);
                if (network.mode != 0) {
                    send_gear_ratios(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
            if (control_value == 0xb && chassis[page_choice_1][page_choice_2].front_wing < 0x5a) {
                if (take_mechanics_work(player_team, 1) != 0) {
                    chassis[page_choice_1][page_choice_2].front_wing++;
                    flag_a = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (control_value == 0xc && chassis[page_choice_1][page_choice_2].front_wing > 0) {
                    if (take_mechanics_work(player_team, 1) != 0) {
                        chassis[page_choice_1][page_choice_2].front_wing--;
                        flag_a = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (control_value == 0xd && take_mechanics_work(player_team, 1) != 0) {
                        typed = atoi((int)(page_text + active_control * 0x32));
                        typed = (typed < 0x5a ? typed : 0x5a) > 0 ? (typed < 0x5a ? typed : 0x5a) : 0;
                        chassis[page_choice_1][page_choice_2].front_wing = typed;
                        flag_a = 1;
                    }
                    else {
                        if (control_value == 0xe) {
                            if ((flag_is_set(1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                                chassis[page_choice_1][page_choice_2].front_wing = (int)((atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0) > 0.0 ? (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0xc3)) * -59.0) : 0.0);
                                flag_a = 1;
                            }
                            else {
                                release_control();
                            }
                        }
                    }
                }
            }
            if (flag_a != 0) {
                draw_wing_angles(4, 1);
                typed = find_control(0xd);
                sprintf((int)(page_text + typed * 0x32), "%d", chassis[page_choice_1][page_choice_2].front_wing);
                draw_control(typed, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 0);
                if (network.mode == 2 || (event_is(4) != 0 && control_value == 0xe)) {
                    send_wing_angles(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x15:
        case 0x16:
        case 0x17:
            if (control_value == 0x15 && chassis[page_choice_1][page_choice_2].rear_wing < 0x5a) {
                if (take_mechanics_work(player_team, 1) != 0) {
                    chassis[page_choice_1][page_choice_2].rear_wing++;
                    flag_a = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (control_value == 0x16 && chassis[page_choice_1][page_choice_2].rear_wing > 0) {
                    if (take_mechanics_work(player_team, 1) != 0) {
                        chassis[page_choice_1][page_choice_2].rear_wing--;
                        flag_a = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (control_value == 0x17 && take_mechanics_work(player_team, 1) != 0) {
                        typed = atoi((int)(page_text + active_control * 0x32));
                        typed = (typed < 0x5a ? typed : 0x5a) > 0 ? (typed < 0x5a ? typed : 0x5a) : 0;
                        chassis[page_choice_1][page_choice_2].rear_wing = typed;
                        flag_a = 1;
                    }
                }
            }
        case 0x18:
            if (control_value == 0x18) {
                if ((flag_is_set(1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                    chassis[page_choice_1][page_choice_2].rear_wing = (int)((atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0) > 0.0 ? (atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0xef), (double)(mouse_x - 0x178)) * -59.0) : 0.0);
                    flag_a = 1;
                }
                else {
                    release_control();
                }
            }
            if (flag_a != 0) {
                draw_wing_angles(4, 1);
                typed = find_control(0x17);
                sprintf((int)(page_text + typed * 0x32), "%d", chassis[page_choice_1][page_choice_2].rear_wing);
                draw_control(typed, 0);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 0);
                if (network.mode == 2 || (event_is(4) != 0 && control_value == 0x18)) {
                    send_wing_angles(page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x1e:
        case 0x1f:
        case 0x20:
            tyre_pressure_p = &chassis[page_choice_1][page_choice_2].tyre_pressure;
            old_setting = *tyre_pressure_p;
            if (control_value == 0x1e) {
                (*tyre_pressure_p)--;
                if (*tyre_pressure_p < -0xb4) {
                    *tyre_pressure_p = *tyre_pressure_p + 0x168;
                }
            }
            else {
                if (control_value == 0x1f) {
                    (*tyre_pressure_p)++;
                    if (*tyre_pressure_p > 0xb4) {
                        *tyre_pressure_p = *tyre_pressure_p - 0x169;
                    }
                }
                else {
                    if ((flag_is_set(1) != 0 && take_mechanics_work(player_team, 1) != 0) || teams[page_choice_1].mechanics.available != 0) {
                        *tyre_pressure_p = (int)(atan2((double)(mouse_y - 0x12d), (double)(mouse_x - 0x1ed)) * -57.0);
                    }
                }
            }
            if (*tyre_pressure_p > -0x69 && *tyre_pressure_p < -0x46) {
                if (old_setting < -0x69) {
                    *tyre_pressure_p = 0xff97;
                }
                else {
                    if (old_setting > -0x46) {
                        *tyre_pressure_p = 0xffba;
                    }
                    else {
                        *tyre_pressure_p = old_setting;
                    }
                }
            }
            draw_tyre_pressure(4, 1);
            draw_mechanics_bar(0x56, 0x3a, 1);
            setup_item_changed(page_choice_1, page_choice_2, 4);
            if (network.mode != 0 && (network.mode == 2 || (event_is(4) != 0 && control_value == 0x20))) {
                send_tyre_pressure(page_choice_1, page_choice_2);
            }
            return;
        case 0x23:
        case 0x24:
        case 0x25:
            brake_balance_9 = &chassis[page_choice_1][page_choice_2].brake_balance;
            old_setting = *brake_balance_9;
            if (control_value == 0x23) {
                brake_marker_x = mouse_x - 8;
            }
            else {
                if (control_value == 0x25 && old_setting > 0) {
                    brake_marker_x -= 3;
                }
                else {
                    if (control_value == 0x24 && old_setting < 0x80) {
                        brake_marker_x += 3;
                    }
                }
            }
            brake_marker_x = (brake_marker_x < 0x214 ? brake_marker_x : 0x214) > 0x1b ? (brake_marker_x < 0x214 ? brake_marker_x : 0x214) : 0x1b;
            old_setting = (brake_marker_x - 0x18 << 7) / 0x1fc;
            old_setting = (old_setting < 0x80 ? old_setting : 0x80) > 0 ? (old_setting < 0x80 ? old_setting : 0x80) : 0;
            *brake_balance_9 = old_setting;
            draw_brake_balance(1);
            setup_item_changed(page_choice_1, page_choice_2, 3);
            if (network.mode != 0) {
                send_car_setup(TO_OTHERS, page_choice_1, page_choice_2);
            }
            return;
        case 0x28:
        case 0x29:
        case 0x2a:
            flag_a = 0;
            if (control_value == 0x28 && chassis[page_choice_1][page_choice_2].ballast < 0x3e7) {
                if (take_mechanics_work(player_team, 5) != 0) {
                    chassis[page_choice_1][page_choice_2].ballast++;
                    flag_a = 1;
                }
                else {
                    draw_control(active_control, 0);
                    release_control();
                }
            }
            else {
                if (control_value == 0x29 && chassis[page_choice_1][page_choice_2].ballast > 0) {
                    if (take_mechanics_work(player_team, 5) != 0) {
                        chassis[page_choice_1][page_choice_2].ballast--;
                        flag_a = 1;
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                else {
                    if (control_value == 0x2a && chassis[page_choice_1][page_choice_2].ballast != atoi((int)(page_text + active_control * 0x32))) {
                        typed = atoi((int)(page_text + active_control * 0x32));
                        right_k = abs(typed - chassis[page_choice_1][page_choice_2].ballast);
                        if (take_mechanics_work(player_team, right_k * 5) != 0) {
                            flag_a = 1;
                            chassis[page_choice_1][page_choice_2].ballast = typed;
                        }
                        else {
                            sprintf((int)(page_text + active_control * 0x32), "%d", chassis[page_choice_1][page_choice_2].ballast);
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            if (flag_a != 0) {
                typed = find_control(0x2a);
                sprintf((int)(page_text + typed * 0x32), "%d", chassis[page_choice_1][page_choice_2].ballast);
                draw_control(typed, 0);
                draw_chassis_weight(page_choice_1, page_choice_2, 0x15b, 0x19b, 1);
                draw_mechanics_bar(0x56, 0x3a, 1);
                if (chassis[page_choice_1][page_choice_2].ballast == 0) {
                    chassis[page_choice_1][page_choice_2].centre_of_gravity = ideal_centre_of_gravity(page_choice_1, page_choice_2);
                    fill_setup_fields();
                    draw_ballast_marker(1);
                    setup_item_changed(page_choice_1, page_choice_2, 2);
                }
                if (network.mode != 0) {
                    send_car_setup(TO_OTHERS, page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x32:
        case 0x33:
        case 0x34:
            if (chassis[page_choice_1][page_choice_2].ballast == 0) {
                stop_page_key_timers();
                draw_control(active_control, 0);
                active_control = 0x270f;
                show_message(main_window, load_text(0x852), load_title(0x1ef2), 0);
            }
            else {
                if (control_value == 0x34) {
                    if ((flag_is_set(1) != 0 && take_mechanics_work(player_team, 5) != 0) || mechanics_have_work(player_team, 0) != 0) {
                        ballast_marker_y = mouse_y - 6;
                    }
                }
                else {
                    if (take_mechanics_work(player_team, 5) != 0) {
                        if (control_value == 0x32) {
                            ballast_marker_y--;
                        }
                        else {
                            if (control_value == 0x33) {
                                ballast_marker_y++;
                            }
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        release_control();
                    }
                }
                ballast_marker_y = (ballast_marker_y < 0x152 ? ballast_marker_y : 0x152) > 0xce ? (ballast_marker_y < 0x152 ? ballast_marker_y : 0x152) : 0xce;
                chassis[page_choice_1][page_choice_2].centre_of_gravity = 0x152 - ballast_marker_y;
                draw_ballast_marker(1);
                draw_mechanics_bar(0x56, 0x3a, 1);
                setup_item_changed(page_choice_1, page_choice_2, 2);
                if (network.mode != 0) {
                    send_car_setup(TO_OTHERS, page_choice_1, page_choice_2);
                }
            }
            return;
        case 0x3c:
            show_staff_time_panel(2);
            return;
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            if (mechanics_have_work(player_team, 0xa) != 0) {
                right_k = page_controls[active_control].right;
                page_controls[active_control].right = page_controls[active_control].left + 0x5a;
                show_drop_down_panel(active_control, chosen_value() - 0x36, (int)suspension_chosen);
                page_controls[active_control].right = right_k;
            }
            else {
                show_message(main_window, load_text(0x1afe), load_title(0x1aff), 0);
            }
            return;
        }
    }
}
