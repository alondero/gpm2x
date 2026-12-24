/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00514fd0.

#include "place.h"
#include "network_state.h"
#include "text.h"
#include "window.h"
#include "control.h"
#include "car.h"
#include "message_type.h"

extern int tyre_set_before_stop;
extern int pit_repair_time;
extern int pit_stop_choice;
extern int setup_is_for_testing;
extern short focus_car;
extern short page_context;
extern unsigned char session_type;
extern int pit_repair_changed;
extern char session_started;
extern char page_text[];
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern int active_control;
extern int show_drop_down_panel();
extern int show_message();
extern int show_message_box();
extern int draw_control();
extern int shade_control();
extern int enable_control();
extern int stop_page_key_timers();
extern int load_internals_page();
extern int load_externals_page();
extern int load_driver_aids_page();
extern int load_car_setup_page();
extern int team_car();
extern int send_packet();
extern int next_running_seat_after();
extern int open_pit_stops_page();
extern int draw_laps_to_stop();
extern int draw_driver_comments();
extern int draw_empty_pit_laps();
extern int draw_tyre_sets();
extern int leave_pit_stops_page();
extern int sort_pit_laps();
extern int pit_tyres_chosen();
extern int reset_tyre_pressure();
extern int show_pit_repair_panel();
extern int show_driver_orders_panel();
extern int add_system_menu();
extern int raise_stop_counter();
extern struct pit_stop pit_stop_time();
extern int record_pit_time();
extern int pit_time_to_ticks();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcpy();

void pit_stops_page_action(void)
{
    int the_laps_of_fuel;
    struct {
        int control;
        int car;
        int whole_stop_time;
        int lap;
        int stop_counter;
        int stop_time;
    } stop_packet;
    int car_5;
    unsigned char *pit_lap_7;
    char text_12[200];
    struct pit_stop the_stop;
    int unread_8;

    unread_8 = 0;
    switch (active_control) {
    case 0:
        return;
    case 1:
        cars[page_choice_3].fuel_to_add = atoi((int)(page_text + 0x96)) - cars[page_choice_3].fuel_laps;
        car_5 = team_car(0, player_team);
        if (cars[car_5].tyres[cars[car_5].tyre_set].compound == 0) {
            show_message(main_window, load_text(0x92e), load_title(0x1cb6), 0);
            return;
        }
        car_5 = team_car(1, player_team);
        if (cars[car_5].tyres[cars[car_5].tyre_set].compound == 0) {
            show_message(main_window, load_text(0x92e), load_title(0x1cb6), 0);
            return;
        }
        the_stop = pit_stop_time(cars[page_choice_3].driver, cars[page_choice_3].tyre_set - tyre_set_before_stop == 0 ? 0 : 1, cars[page_choice_3].fuel_to_add);
        cars[page_choice_3].stop_time = the_stop.time;
        if (pit_repair_changed != 0) {
            cars[page_choice_3].stop_time = cars[page_choice_3].stop_time + (pit_repair_time * 0x64 & 0xffff);
        }
        cars[page_choice_3].fuel_laps = cars[page_choice_3].fuel_laps + cars[page_choice_3].fuel_to_add;
        cars[page_choice_3].fuel_to_add = 0;
        sort_pit_laps(page_choice_1);
    case 0x16:
        if (active_control == 0x16) {
            memcpy((int)&cars[page_choice_3], scratch_buffer + 0x7bc0, 0x606);
        }
        sprintf((int)text_12, load_text(0x1cb7), cars[page_choice_3].stop_time / 0x3e8, cars[page_choice_3].stop_time % 0x3e8 / 0x64);
        if (active_control == 1 && session_started != 0 && session_type == 5) {
            if (the_stop.problem != 0) {
                strcat((int)text_12, "\n");
                strcat((int)text_12, load_text(the_stop.problem + 0x92f));
            }
            if (active_control == 1) {
                record_pit_time(page_choice_3, the_stop.time);
            }
            show_message_box(main_window, (int)text_12, load_text(0x1cb8), 0);
        }
        else {
            cars[page_choice_3].stop_time = 0;
        }
        cars[page_choice_3].stop_counter = pit_time_to_ticks(cars[page_choice_3].stop_time);
        cars[page_choice_3].stop_time = 0;
        raise_stop_counter(page_choice_3);
        if (network.mode != 0 && session_type == 5 && network.player != 0) {
            stop_packet.control = active_control;
            stop_packet.car = page_choice_3;
            stop_packet.whole_stop_time = the_stop.time;
            stop_packet.lap = cars[page_choice_3].lap;
            stop_packet.stop_counter = cars[page_choice_3].stop_counter;
            stop_packet.stop_time = cars[page_choice_3].stop_time;
            send_packet(MSG_PIT_STOP, 0, TO_HOST, 0, (int)&stop_packet.control, 0x18);
        }
        if (network.mode != 0) {
            add_system_menu();
        }
        leave_pit_stops_page();
        return;
    case 2:
        cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
        cars[page_choice_3].fuel_to_add = 0;
        sort_pit_laps(page_choice_1);
        open_pit_stops_page(page_choice_1, next_running_seat_after(page_choice_1, page_choice_2), page_choice_2 == 0 ? 1 : 0);
        return;
    case 3:
    case 4:
    case 5:
        if (cars[page_choice_3].status >= STATUS_NOT_RUNNING) {
            show_message(main_window, load_text(0x2407), load_title(0x2404), 0);
        }
        else {
            the_laps_of_fuel = atoi((int)(page_text + 0x96));
            if (active_control == 4) {
                the_laps_of_fuel++;
            }
            else {
                if (active_control == 5) {
                    if (session_type != 5 || session_started == 0 || cars[page_choice_3].fuel_laps < the_laps_of_fuel) {
                        if (session_type == 5 || the_laps_of_fuel != 0) {
                            the_laps_of_fuel--;
                        }
                    }
                    else {
                        draw_control(active_control, 0);
                        stop_page_key_timers();
                        active_control = 0x270f;
                        show_message(main_window, load_text(0x277d), load_title(0x1cb8), 0);
                    }
                }
                else {
                    if (session_type == 5 && session_started != 0 && cars[page_choice_3].fuel_laps > the_laps_of_fuel) {
                        show_message(main_window, load_text(0x277d), load_title(0x1cb8), 0);
                        the_laps_of_fuel = cars[page_choice_3].fuel_laps;
                        sprintf((int)(page_text + active_control * 0x32), "%d", the_laps_of_fuel);
                        strcpy((int)windows[0].text[active_control], (int)(page_text + active_control * 0x32));
                        draw_control(active_control, 0);
                    }
                }
            }
            the_laps_of_fuel = cars[page_choice_3].fuel_capacity < the_laps_of_fuel ? cars[page_choice_3].fuel_capacity : the_laps_of_fuel;
            sprintf((int)(page_text + 0x96), "%d", the_laps_of_fuel);
            draw_control(3, 0);
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xd:
        if (cars[page_choice_3].status >= STATUS_NOT_RUNNING) {
            show_message(main_window, load_text(0x2407), load_title(0x2404), 0);
        }
        else {
            if (active_control == 0xd) {
                cars[page_choice_3].tyres[7].compound = 6;
                cars[page_choice_3].tyres[7].laps = 0;
                cars[page_choice_3].tyres[7].condition = 0x64;
                reset_tyre_pressure(page_choice_3);
            }
            if ((cars[page_choice_3].tyres[active_control - 6].compound == 0 || cars[page_choice_3].tyres[active_control - 6].condition == 0x64) && active_control != 0xd) {
                pit_stop_choice = active_control - 6;
                pit_tyres_chosen(2, 0xe);
                goto LAB_00515cd1;
                pit_stop_choice = active_control - 6;
                car_5 = page_controls[active_control].right;
                page_controls[active_control].right = 0x104;
                show_drop_down_panel(active_control, 0xe, (int)pit_tyres_chosen);
                page_controls[active_control].right = car_5;
            LAB_00515cd1:
                ;
            }
            else {
                cars[page_choice_3].tyre_set = active_control - 6;
                reset_tyre_pressure(page_choice_3);
                draw_tyre_sets(1);
                draw_driver_comments(1);
            }
        }
        return;
    case 0x17:
        show_pit_repair_panel();
        return;
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
        if (cars[page_choice_3].status >= STATUS_NOT_RUNNING) {
            show_message(main_window, load_text(0x2407), load_title(0x2404), 0);
        }
        else {
            page_context = 5;
            player_team = page_choice_1;
            cars[page_choice_3].fuel_laps = atoi((int)(page_text + 0x96));
            cars[page_choice_3].fuel_to_add = 0;
            sort_pit_laps(page_choice_1);
            switch (active_control) {
            case 0x18:
                load_internals_page();
                break;
            case 0x19:
                load_externals_page();
                break;
            case 0x1b:
                setup_is_for_testing = 0;
                load_car_setup_page();
                break;
            case 0x1a:
                load_driver_aids_page();
                break;
            }
        }
        return;
    case 0x1c:
        if (cars[page_choice_3].status >= STATUS_NOT_RUNNING) {
            show_message(main_window, load_text(0x2407), load_title(0x2404), 0);
        }
        else {
            page_context = 5;
            focus_car = page_choice_3;
            show_driver_orders_panel();
        }
        return;
    default:
        if (cars[page_choice_3].status >= STATUS_NOT_RUNNING) {
            show_message(main_window, load_text(0x2407), load_title(0x2404), 0);
        }
        else {
            if (active_control != -1) {
                if ((active_control & 1) != 0) {
                    cars[page_choice_3].pit_lap[active_control - 0xf >> 1] = atoi((int)(page_text + active_control * 0x32));
                }
                else {
                    pit_lap_7 = &cars[page_choice_3].pit_lap[active_control - 0xe >> 1];
                    if (*pit_lap_7 == 0xff) {
                        if (active_control < 0x10 || cars[page_choice_3].pit_lap[active_control - 0x10 >> 1] != 0xff) {
                            *pit_lap_7 = (active_control - 0xe >> 1) * 0xa + 0xa;
                            if (cars[page_choice_3].pit_lap[active_control - 0x10 >> 1] > *pit_lap_7) {
                                *pit_lap_7 = cars[page_choice_3].pit_lap[active_control - 0x10 >> 1] + 1;
                            }
                            sprintf((int)(page_text + (active_control + 1) * 0x32), "%d", *pit_lap_7);
                            page_controls[active_control].pressed_picture = 0xc;
                            page_controls[active_control].picture = 0xd;
                            draw_control(active_control, 0);
                        }
                        else {
                            show_message(main_window, load_text(0x25ed), load_title(0x2404), 0);
                        }
                    }
                    else {
                        if (active_control > 0x12 || cars[page_choice_3].pit_lap[active_control - 0xc >> 1] == 0xff) {
                            *pit_lap_7 = 0xff;
                            page_controls[active_control].pressed_picture = 0xa;
                            page_controls[active_control].picture = 0xb;
                            draw_control(active_control, 0);
                        }
                    }
                }
            }
            sort_pit_laps(page_choice_1);
            for (car_5 = 0; car_5 < 4; car_5++) {
                sprintf((int)(page_text + ((car_5 * 2 + 0xf) * 5) * 0xa), "%d", cars[page_choice_3].pit_lap[car_5]);
                if (cars[page_choice_3].pit_lap[car_5] == 0xff) {
                    shade_control(car_5 * 2 + 0xf, 0);
                }
                else {
                    enable_control(car_5 * 2 + 0xf, 0);
                }
            }
            draw_empty_pit_laps(1);
            draw_laps_to_stop(1);
            return;
        }
    }
}
