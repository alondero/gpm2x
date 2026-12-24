/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045d7e0.

#include "network_state.h"
#include "text.h"
#include "speed.h"
#include "control.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern char wind_tunnel_step[];
extern short tunnel_points[];
extern short tunnel_points_y[];
extern short tunnel_last_point;
extern short tunnel_point_count;
extern unsigned char tunnel_opened_from_setup;
extern char wind_tunnel_ticks;
extern int wind_tunnel_state;
extern unsigned short tunnel_point;
extern unsigned char wind_tunnel_was_used;
extern int page_event;
extern int page_choice_1;
extern int page_choice_2;
extern int mouse_x;
extern int mouse_y;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern int start_page_timer();
extern int restart_timers();
extern int stop_page_timer();
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int show_externals_page();
extern int draw_wing_angles();
extern int work_out_performance();
extern int show_car_setup_page();
extern int send_wing_angles();
extern int book_payment();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern double atan2();

void wind_tunnel_page_action(void)
{
    int the_control_value;
    int file_2;
    int top_speed_7;
    int wing_angle_8;
    char this_old_wing_angle;
    struct {
        short front_wing;
        short rear_wing;
    } the_wings;
    int wing_angle_7;

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (wind_tunnel_was_used != 0 && teams[player_team].facility_state[3] != 2) {
            book_payment(player_team, 0x15, 0xc350);
        }
        if (tunnel_opened_from_setup == 0) {
            show_externals_page();
        }
        else {
            show_car_setup_page();
        }
        break;
    case 2:
        if (wind_tunnel_state == 0) {
            wind_tunnel_was_used = 1;
            this_old_wing_angle = current_track.wing_angle;
            current_track.wing_angle = 1;
            wing_angle_7 = wing_angle_for_weather();
            wing_angle_8 = wing_reference_angle();
            the_wings.front_wing = chassis[player_team][page_choice_2].front_wing;
            the_wings.rear_wing = chassis[player_team][page_choice_2].rear_wing;
            chassis[player_team][page_choice_2].front_wing = 0;
            chassis[player_team][page_choice_2].rear_wing = 0;
            work_out_performance(0);
            chassis[player_team][page_choice_2].front_wing = the_wings.front_wing;
            chassis[player_team][page_choice_2].rear_wing = the_wings.rear_wing;
            current_track.wing_angle = this_old_wing_angle;
            top_speed_7 = (chassis[player_team][page_choice_2].top_speed / 0x64 + 0x32) * 0x64;
            if (the_wings.front_wing != wing_angle_7) {
                if (the_wings.front_wing > wing_angle_7) {
                    the_wings.front_wing = the_wings.front_wing - wing_angle_7 >> 1;
                }
                else {
                    the_wings.front_wing = wing_angle_7 - the_wings.front_wing >> 1;
                }
            }
            if (the_wings.rear_wing != wing_angle_8) {
                if (the_wings.rear_wing > wing_angle_8) {
                    the_wings.rear_wing = the_wings.rear_wing - wing_angle_8 >> 1;
                }
                else {
                    the_wings.rear_wing = wing_angle_8 - the_wings.rear_wing >> 1;
                }
                the_wings.front_wing = the_wings.rear_wing + the_wings.front_wing;
            }
            if (the_wings.front_wing < 0xa) {
                top_speed_7 -= the_wings.front_wing * 0x50;
            }
            else {
                top_speed_7 -= the_wings.front_wing * 0x3c;
            }
            straight_speeds[player_team][page_choice_2].speed[0] = top_speed_7 / 0x64;
            corner_speeds[player_team][page_choice_2].speed[0] = ((0xb4 - chassis[player_team][page_choice_2].front_wing) + chassis[player_team][page_choice_2].rear_wing >> 1) + chassis[player_team][page_choice_2].corner_penalty / 0x64 + 0x28;
            if (straight_speeds[player_team][page_choice_2].speed[0] - 0xa <= corner_speeds[player_team][page_choice_2].speed[0]) {
                corner_speeds[player_team][page_choice_2].speed[0] = straight_speeds[player_team][page_choice_2].speed[0] - 0xa;
            }
            wind_tunnel_state = 1;
            tunnel_point = 0;
            tunnel_last_point = 0x18;
            wind_tunnel_ticks = 0;
            start_page_timer((int)wind_tunnel_step, 0xa);
        }
        break;
    case 3:
        stop_page_timer();
        wind_tunnel_state = 0;
        show_page(0);
        break;
    case 6:
        tunnel_points[tunnel_point * 2] = mouse_x;
        tunnel_points_y[tunnel_point * 2] = mouse_y;
        tunnel_point++;
        tunnel_point_count = (short)tunnel_point;
        break;
    case 7:
        file_2 = _lcreat("tunnel1.wtd", 0);
        _lwrite(file_2, (int)&tunnel_point_count, 2);
        _lwrite(file_2, (int)tunnel_points, 0x960);
        _lclose(file_2);
        break;
    default:
        if (ui_mode == 0xa) {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        if (the_control_value >= 0x64) {
            icon_bar_action();
            return;
        }
    }
    if (wind_tunnel_state == 0) {
        switch (active_control) {
        case 4:
            chassis[page_choice_1][page_choice_2].front_wing = (int)((atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0) > 0.0 ? (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * -57.0) : 0.0);
            draw_wing_angles(1, 1);
            break;
        case 5:
            chassis[page_choice_1][page_choice_2].rear_wing = (int)((atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0) > 0.0 ? (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0 >= 90.0 ? 90.0 : atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * -57.0) : 0.0);
            draw_wing_angles(1, 1);
            break;
        }
        if ((active_control == 4 || active_control == 5) && (network.mode == 2 || (event_is(4)) != 0)) {
            send_wing_angles(page_choice_1, page_choice_2);
        }
    }
    else {
        if (active_control >= 4 && active_control <= 5) {
            show_message(main_window, load_text(0x1a92), load_title(0x1a93), 0x10);
            active_control = 0x270f;
            restart_timers();
        }
    }
}
