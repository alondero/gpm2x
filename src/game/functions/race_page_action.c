/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00483730.

#include "network_state.h"
#include "text.h"
#include "track.h"
#include "course.h"
#include "control.h"
#include "car.h"
#include "message_type.h"
#include "race_action.h"

extern char next_session[];
extern int prefers_two_cars_page;
extern int current_music;
extern char music_is_paused;
extern int sound_is_playing;
extern int restart_sound;
extern short grid_slots[];
extern short race_team;
extern int race_clock_stopped;
extern short focus_car;
extern short page_context;
extern short leader_lap;
extern unsigned char race_button_set;
extern unsigned char race_speed;
extern short helicopter_view_on;
extern short car_count;
extern int race_clock_needs_start;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern short race_seat;
extern int page_flags;
extern char page_text[];
extern int page_choice_1;
extern int mouse_x;
extern char text_buffer[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_flags;
extern int panel_control;
extern int active_control;
extern short track_number;
extern int save_file();
extern int show_message();
extern int follow_music_options();
extern int set_race_buttons();
extern int draw_race_buttons();
extern int update_race_panel();
extern int set_pit_lap_fields();
extern int show_pick_car_on_track_page();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int put_test_cars_in_pits();
extern int draw_cars_on_track();
extern int refresh_windows();
extern int show_next_car();
extern int watch_next_team();
extern int hide_and_fade();
extern int show_grid_editor_page();
extern int trace_track();
extern int pause_music();
extern int resume_music();
extern int close_windows();
extern int close_windows_of_kind();
extern int redraw_window();
extern int window_is_open();
extern int find_window();
extern int open_helicopter_view();
extern int open_telemetry_windows();
extern int open_positions_window();
extern int open_top_cars_window();
extern int store_window();
extern int push_window();
extern int pop_window();
extern int send_packet();
extern int end_race_session();
extern int send_out_qualifiers();
extern int set_race_slider();
extern int add_driver_message();
extern int show_weather_report_panel();
extern int draw_race_message();
extern int report_slider_change();
extern int show_pit_stops();
extern int sort_pit_laps();
extern int leave_race_page();
extern int show_driver_orders_panel();
extern int car_is_running();
extern int show_track_edit_page();
extern int open_two_cars_page();
extern int send_watched_car_out();
extern int request_race_list_page();
extern int send_race_action();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int sprintf();

void race_page_action(void)
{
    int p;
    char name_n[100];
    int lap_target_a;
    int the_pace;
    int unread_9;
    int car_3;
    struct {
        int car;
        int action;
        int race_speed;
    } packet_2;
    int slot;
    int control_value;
    int value_5;
    int the_change;

    unread_9 = 0;
    if (active_control >= 0) {
        control_value = page_controls[active_control].value;
    }
    switch (control_value) {
    case 0x46:
        race_button_set++;
        if (race_button_set == 3) {
            race_button_set = 0;
        }
        set_race_buttons(1);
        break;
    case 0x30:
        page_choice_1 = 9;
        request_race_list_page();
        break;
    case 1:
        if ((race_flags & 8) != 0 && cars[0].laps_since_pit > 0 && (race_flags & 0x80) != 0) {
            slot = 0x82;
            for (car_3 = 0; car_count > car_3; car_3++) {
                cars[car_3].track_position = grid_slots[slot];
                slot++;
                cars[car_3].x = grid_slots[slot];
                slot++;
                cars[car_3].y = grid_slots[slot];
                slot++;
                cars[car_3].heading = grid_slots[slot];
                slot++;
                cars[car_3].lane_target = grid_slots[slot];
                slot++;
                cars[car_3].lane_offset = cars[car_3].lane_target;
            }
            cars[2].laps_since_pit = 0;
            cars[1].laps_since_pit = cars[2].laps_since_pit;
            cars[0].laps_since_pit = cars[1].laps_since_pit;
            cars[2].laps_since_pit = 0;
            cars[1].laps_since_pit = cars[2].laps_since_pit;
            cars[0].laps_since_pit = cars[1].laps_since_pit;
            race_flags = race_flags & 0xff7f;
            put_test_cars_in_pits();
            refresh_windows();
        }
        if ((race_flags & 0x200) == 0) {
            race_flags = race_flags | 0x200;
        }
        start_race_clock();
        break;
    case 4:
        break;
    case 5:
        if (network.mode != 0) {
            break;
        }
        watch_next_team();
    case 6:
        if (control_value == 6) {
            show_next_car();
            if (network.mode != 0) {
                send_race_action(0, focus_car, ACTION_FOCUS_CAR, network.player, 0);
            }
        }
        set_pit_lap_fields(focus_car);
        store_window(0, main_window);
        update_race_panel(0xffff, 1);
        refresh_windows();
        draw_race_message("");
        if ((race_flags & 0x100) == 0 && session_type == 5) {
            draw_cars_on_track(0, 1);
        }
        break;
    case 7:
        if (network.mode != 0) {
        }
        race_speed = (mouse_x - page_controls[active_control].left) + 2;
        race_speed = race_speed > 8 ? race_speed : 8;
        update_race_panel(0x20, 1);
        if (network.mode != 0 && !((flag_is_set(4)) != 0)) {
            packet_2.car = 0;
            packet_2.action = ACTION_RACE_SPEED;
            packet_2.race_speed = race_speed;
            send_packet(MSG_CAR_ACTION, 0, TO_OTHERS, 0, (int)&packet_2.car, 0xc);
        }
        break;
    case 0xa:
    case 0xb:
    case 0xc:
    case 0x10:
        switch (control_value) {
        case 0xa:
            if (window_is_open(5) != 0) {
                close_windows_of_kind(5);
            }
            else {
                open_positions_window();
            }
            break;
        case 0xb:
            if (window_is_open(3) != 0) {
                close_windows_of_kind(3);
            }
            else {
                open_telemetry_windows();
            }
            break;
        case 0xc:
            if (window_is_open(6) != 0) {
                close_windows_of_kind(6);
            }
            else {
                open_top_cars_window();
            }
            break;
        case 0x10:
            race_flags = race_flags ^ 0x10;
            draw_cars_on_track(0, 1);
            redraw_window(find_window(1));
            break;
        }
        push_window(0);
        draw_race_buttons(0, 1);
        update_race_panel(2, 1);
        pop_window();
        break;
    case 0xe:
        show_track_edit_page();
        break;
    case 0x7c:
        trace_track();
        break;
    case 0x1d:
        if ((race_flags & 0x100) != 0) {
            stop_race_clock();
            race_clock_needs_start = 1;
            race_clock_stopped = 0;
            pause_music();
            sound_is_playing = 1;
        }
        else {
            start_race_clock();
            if (music_is_paused == 1) {
                sound_is_playing = 0;
                restart_sound = 0;
                current_music = 0;
                resume_music();
            }
        }
        draw_race_buttons(0, 1);
        break;
    case 0x15:
        race_speed = race_speed - 3 > 5 ? race_speed - 3 : 5;
        update_race_panel(0x20, 1);
        break;
    case 0x16:
        stop_race_clock();
        if (show_message(main_window, load_text(0x1bef), load_title(0x1bf0), 1) == 1) {
            close_windows();
            if (session_type == 2) {
                send_out_qualifiers();
                return;
            }
            else {
                if (session_type == 5) {
                }
            }
            if (session_type >= 5 || (race_flags & 8) != 0) {
                end_race_session();
            }
            else {
                hide_and_fade((int)next_session, 0);
            }
        }
        else {
            if ((race_flags & 0x200) != 0 || session_type == 5) {
                resume_race_clock();
            }
        }
        break;
    case 0x17:
        race_speed = race_speed + 3 < 0x44 ? race_speed + 3 : 0x44;
        update_race_panel(0x20, 1);
        break;
    case 0x1a:
        prefers_two_cars_page = 1;
        open_two_cars_page();
        break;
    case 0x1b:
        if (window_is_open(1) != 0) {
            helicopter_view_on = 0;
            close_windows_of_kind(1);
        }
        else {
            open_helicopter_view();
            helicopter_view_on = 1;
            follow_music_options();
        }
        push_window(0);
        draw_race_buttons(0, 1);
        pop_window();
        if (network.mode != 0 && helicopter_view_on != 0) {
        }
        break;
    case 0x21:
        send_watched_car_out();
        break;
    case 0x1f:
        show_weather_report_panel();
        break;
    case 0x23:
        leave_race_page();
        break;
    case 0x26:
    case 0x27:
    case 0x28:
        if (focus_car >= 0 && car_is_running(focus_car) != 0) {
            the_change = 0;
            the_pace = (&cars[focus_car].pace)[control_value - 0x26];
            value_5 = (mouse_x - page_controls[active_control].left) - 2;
            set_race_slider(control_value - 0x26, value_5);
            if (the_pace != value_5) {
                if (the_pace > value_5) {
                    the_change = 1;
                }
                report_slider_change(control_value - 0x26, the_change);
                update_race_panel(1, 1);
                if (network.mode != 0 && network.player != 0) {
                    send_race_action(0, focus_car, control_value - (0x26 - ACTION_PACE), value_5, 0);
                }
            }
        }
        break;
    case 0x29:
    case 0x2a:
        if (leader_lap < 2) {
            stop_race_clock();
            show_message(main_window, load_text(0x2302), load_title(0x2303), 0);
            if (session_type == 5 && session_started == 0) {
                break;
            }
            resume_race_clock();
            break;
        }
    case 0x2b:
    case 0x2c:
        stop_race_clock();
        page_choice_1 = chosen_value() - 0x29;
        page_context = 1;
        request_race_list_page();
        break;
    case 0x36:
        if (network.mode != 0) {
            page_choice_1 = 7;
            request_race_list_page();
        }
        else {
            show_pick_car_on_track_page();
        }
        break;
    case 0x37:
    case 0x38:
    case 0x39:
    case 0x3a:
        unread_9 = active_control - (control_value - 0x37);
        cars[focus_car].pit_lap[control_value - 0x37] = atoi((int)(page_text + active_control * 0x32));
        if (session_started != 0) {
            resume_race_clock();
        }
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
        if (cars[focus_car].state == CAR_OUT || cars[focus_car].status >= STATUS_NOT_RUNNING) {
            return;
        }
        if (control_value >= 0x50) {
            car_3 = control_value - 0x50;
            unread_9 = active_control - car_3;
            if (cars[focus_car].pit_lap[car_3] == 0xff && (car_3 == 0 || cars[focus_car].pit_lap[car_3 - 1] != 0xff)) {
                if (car_3 == 0) {
                    lap_target_a = cars[focus_car].lap + 0xa;
                }
                else {
                    lap_target_a = cars[focus_car].pit_lap[car_3 - 1] + 0xa;
                }
                if (cars[focus_car].lap_target < lap_target_a) {
                    lap_target_a = cars[focus_car].lap_target;
                }
                cars[focus_car].pit_lap[car_3] = (char)lap_target_a;
            }
        }
        push_window(0);
        sort_pit_laps(cars[focus_car].team);
        set_pit_lap_fields(focus_car);
        update_race_panel(0x80, 1);
        store_window(0, main_window);
        pop_window();
        if (network.mode != 0 && network.player != 0) {
            send_race_action(0, focus_car, ACTION_PIT_LAPS, 0, 0);
        }
        break;
    case 0x7d:
        for (p = 0; course.pit_point_count > p; p++) {
            course.pit_points[p].heading >>= 1;
        }
        sprintf((int)name_n, "tracks\\file%d.trd", track_number);
        save_file((int)name_n, (int)&course, 0xf63e);
        break;
    case 0x7b:
        show_grid_editor_page();
        break;
    }
    switch (control_value) {
    case 0x19:
    case 0x1c:
        if (cars[focus_car].status >= STATUS_NOT_RUNNING) {
            show_message(main_window, load_text(0x2407), load_title(0x2404), 0);
            return;
        }
    case 0x2d:
    case 0x2e:
    case 0x2f:
        if (control_value == 0x2d && cars[focus_car].state == CAR_FINISHED) {
            break;
        }
        switch (control_value) {
        case 0x1c:
            page_context = 1;
            show_driver_orders_panel();
            break;
        case 0x19:
            if (cars[focus_car].state == CAR_FINISHED) {
                break;
            }
            if (cars[focus_car].state == CAR_OUT) {
                break;
            }
            if (cars[focus_car].state == CAR_NOT_IN_SESSION) {
                break;
            }
            if (cars[focus_car].state == CAR_IN_PITS_UNUSED || cars[focus_car].state == CAR_IN_GARAGE) {
                if (network.mode != 0) {
                    send_race_action(0, focus_car, ACTION_SHOW_PIT_STOPS, 0, 0);
                }
                else {
                    show_pit_stops(race_team, race_seat, 1);
                }
            }
            else {
                if (cars[focus_car].pit_request == 1) {
                    cars[focus_car].pit_request = 0;
                    add_driver_message(8);
                    if (network.mode != 0 && network.player != 0) {
                        send_race_action(0, focus_car, ACTION_PIT_REQUEST, cars[focus_car].pit_request, 0);
                    }
                }
                else {
                    if (cars[focus_car].lap == cars[focus_car].lap_target) {
                        if ((race_flags & 8) != 0) {
                            show_message(main_window, load_text(0x1bf1), load_title(0x1bf2), 0x30);
                        }
                        else {
                            show_message(main_window, load_text(0x1bf3), load_title(0x1bf4), 0x30);
                        }
                        break;
                    }
                    if (cars[focus_car].pit_request == 0) {
                        cars[focus_car].pit_request = 1;
                        add_driver_message(7);
                        if (network.mode != 0 && network.player != 0) {
                            send_race_action(0, focus_car, ACTION_PIT_REQUEST, cars[focus_car].pit_request, 0);
                        }
                    }
                }
            }
            break;
        case 0x2d:
        case 0x2e:
            stop_race_clock();
            page_choice_1 = chosen_value() - 0x29;
            page_context = 1;
            request_race_list_page();
            break;
        case 0x2f:
            stop_race_clock();
            page_choice_1 = 6;
            request_race_list_page();
            break;
        }
    }
    if (active_control == -2) {
        stop_race_clock();
    }
}
