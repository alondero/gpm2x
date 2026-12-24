/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049de50.

#include "network_state.h"
#include "text.h"
#include "transport.h"
#include "result.h"
#include "car.h"
#include "team.h"
#include "lap.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern char cars_off_track;
extern short race_team;
extern short focus_car;
extern short first_finisher;
extern short car_order[];
extern short car_count;
extern short race_view_on;
extern short race_seat;
extern unsigned short race_flags;
extern unsigned char session_type;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int fill_area();
extern int update_race_panel();
extern int clear_team_times();
extern int car_in_place();
extern int team_car();
extern int car_is_in_pits();
extern int window_is_open();
extern int find_window();
extern int redraw_whole_window();
extern int push_window();
extern int pop_window();
extern int send_packet();
extern int queue_tv_event();
extern int last_split_passed();
extern int split_time();
struct lap_time gap_between_cars(int car, int other_car);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strcpy();

void update_positions(void)
{
    int unread_8;
    int the_swap;
    struct {
        unsigned char count;
        char places[27];
    } this_packet;
    int k;
    int unread_a;
    int unread_i;
    int count_7;
    char cars_ahead_a[40];
    int sorted_cars_n[39];
    int j;
    int distances_5[39];
    int car_index;
    char *packet_end_2;
    char unread_text_m[156];
    char cars_behind[40];
    int swap;
    int car_7;
    int car_6;
    struct lap_time *split_j;
    int this_other_car;
    int y;
    char text_9[32];
    int car_3;
    int the_car;
    int driver_2;
    struct lap_time gap_a;
    int laps_p[39];
    char unread_text_5[156];
    int unread_9;
    int car_b;
    int car_2[39];
    int last_row_4;

    unread_i = (int)unread_text_5;
    unread_9 = (int)unread_text_m;
    j = 0;
    unread_8 = 0;
    count_7 = 0;
    unread_a = 0;
    if (session_type != 5) {
        this_other_car = 0;
        for (j = 0; j < 3; j++) {
            car_7 = race_team * 3 + j;
            if (cars[car_7].status < STATUS_NOT_RUNNING) {
                *(int *)((char *)car_2 + this_other_car * 4) = car_7;
                this_other_car++;
            }
        }
        car_6 = this_other_car;
    }
    else {
        for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
            cars[this_other_car].previous_position = cars[this_other_car].position;
            *(char *)(cars_ahead_a + this_other_car) = car_in_place(cars[this_other_car].position - 1);
            *(char *)(cars_behind + this_other_car) = car_in_place(cars[this_other_car].position + 1);
            sorted_cars_n[this_other_car] = this_other_car;
            if (!((cars[this_other_car].status == STATUS_RACE || cars[this_other_car].status == STATUS_OUT_OF_RACE ? 1 : 0) != 0)) {
                distances_5[this_other_car] = -3;
                laps_p[this_other_car] = -3;
            }
            else {
                if (cars[this_other_car].lap <= 0) {
                    distances_5[this_other_car] = 0x32 - cars[this_other_car].grid_slot;
                }
                else {
                    distances_5[this_other_car] = cars[this_other_car].track_position * 0xbb8 + cars[this_other_car].speed_step + 0x64;
                }
                if (cars[this_other_car].state == CAR_IN_PIT || cars[this_other_car].state == CAR_IN_PITS_UNUSED) {
                    laps_p[this_other_car] = cars[this_other_car].lap - 1;
                }
                else {
                    laps_p[this_other_car] = cars[this_other_car].lap;
                }
            }
        }
        for (this_other_car = 0; this_other_car < 0x26; this_other_car++) {
            for (k = 0; k < 0x26; k++) {
                if (laps_p[k + 1] > laps_p[k]) {
                    the_swap = distances_5[k + 1];
                    distances_5[k + 1] = distances_5[k];
                    distances_5[k] = the_swap;
                    swap = laps_p[k + 1];
                    laps_p[k + 1] = laps_p[k];
                    laps_p[k] = swap;
                    swap = sorted_cars_n[k + 1];
                    sorted_cars_n[k + 1] = sorted_cars_n[k];
                    sorted_cars_n[k] = swap;
                    continue;
                }
                if (laps_p[k + 1] == laps_p[k] && distances_5[k + 1] >= distances_5[k]) {
                    the_swap = distances_5[k + 1];
                    distances_5[k + 1] = distances_5[k];
                    distances_5[k] = the_swap;
                    swap = laps_p[k + 1];
                    laps_p[k + 1] = laps_p[k];
                    laps_p[k] = swap;
                    swap = sorted_cars_n[k + 1];
                    sorted_cars_n[k + 1] = sorted_cars_n[k];
                    sorted_cars_n[k] = swap;
                    continue;
                }
            }
        }
        for (this_other_car = 0; this_other_car < 0x1a; this_other_car++) {
            cars[sorted_cars_n[this_other_car]].position = this_other_car;
            car_order[this_other_car] = sorted_cars_n[this_other_car];
            *(int *)((char *)car_2 + this_other_car * 4) = sorted_cars_n[this_other_car];
        }
        if (network.mode != 0 && network.player == 0 && race_view_on != 0) {
            packet_end_2 = (char *)this_packet.places;
            this_packet.count = 0;
            for (this_other_car = 3; this_other_car < 0x1a; this_other_car++) {
                if (teams[cars[this_other_car].team].control == 1 && cars[this_other_car].previous_position != cars[this_other_car].position) {
                    *packet_end_2 = (char)this_other_car;
                    packet_end_2++;
                    *packet_end_2 = cars[this_other_car].position;
                    packet_end_2++;
                    this_packet.count++;
                }
            }
            if (this_packet.count != 0) {
                send_packet(MSG_POSITIONS, 0, TO_OTHERS, 0, (int)&this_packet.count, packet_end_2 - (int)&this_packet.count);
            }
        }
    }
    update_race_panel(0x40, 1);
    if (session_type == 5) {
        for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
            if (cars[this_other_car].status < STATUS_NOT_RUNNING) {
                if (cars[this_other_car].previous_position > cars[this_other_car].position && cars_off_track > 0 && first_finisher == -1) {
                    if (cars[this_other_car].state != CAR_OUT && (cars[this_other_car].lane_marker == 0x71 || cars[this_other_car].lane_marker == 0x72 || cars[this_other_car].lane_marker == 0x3e8)) {
                        car_index = car_in_place(cars[this_other_car].position + 1);
                        if (*(unsigned char *)(cars_behind + this_other_car) != car_index) {
                            queue_tv_event(car_index, this_other_car, 1);
                        }
                    }
                    break;
                }
                else {
                    if (cars[this_other_car].previous_position < cars[this_other_car].position && cars_off_track > 0 && first_finisher == -1) {
                        if (cars[this_other_car].state != CAR_OUT && cars[this_other_car].state != CAR_IN_PIT_LANE && cars[this_other_car].state != CAR_IN_PIT && cars[this_other_car].state != CAR_IN_PITS_UNUSED) {
                            car_index = car_in_place(cars[this_other_car].position - 1);
                            if ((cars[car_index].lane_marker == 0x71 || cars[car_index].lane_marker == 0x72 || cars[car_index].lane_marker == 0x3e8) && *(unsigned char *)(cars_ahead_a + this_other_car) != car_index) {
                                queue_tv_event(this_other_car, car_index, 0xa);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (window_is_open(5) == 0 || car_count == 0) {
    }
    else {
        push_window(find_window(5));
        if (session_type == 5) {
        }
        else {
            pop_window();
            return;
        }
        if ((race_flags & 0x200) != 0) {
        }
        else {
            clear_team_times();
            pop_window();
            return;
        }
        text_colour = 0xa;
        car_3 = team_car(race_seat, race_team);
        if (focus_car != car_3) {
            focus_car = car_3;
        }
        for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
            car_b = *(int *)((char *)car_2 + this_other_car * 4);
            car_b = this_other_car;
            sorted_cars_n[this_other_car] = car_b;
            if (!((cars[car_b].status == STATUS_RACE || cars[car_b].status == STATUS_OUT_OF_RACE ? 1 : 0) != 0)) {
                distances_5[this_other_car] = -3;
                laps_p[this_other_car] = -3;
            }
            else {
                distances_5[this_other_car] = race_times[car_b].time[FRACTION] / 0x64 + race_times[car_b].time[HOURS] * 0x57e40 + race_times[car_b].time[MINUTES] * 0x1770 + race_times[car_b].time[SECONDS] * 0x64;
                laps_p[this_other_car] = race_times[car_b].laps;
            }
        }
        for (this_other_car = 0; this_other_car < 0x26; this_other_car++) {
            for (k = 0; k < 0x26; k++) {
                if (laps_p[k + 1] > laps_p[k]) {
                    the_swap = distances_5[k + 1];
                    distances_5[k + 1] = distances_5[k];
                    distances_5[k] = the_swap;
                    swap = laps_p[k + 1];
                    laps_p[k + 1] = laps_p[k];
                    laps_p[k] = swap;
                    swap = sorted_cars_n[k + 1];
                    sorted_cars_n[k + 1] = sorted_cars_n[k];
                    sorted_cars_n[k] = swap;
                    continue;
                }
                if (laps_p[k + 1] == laps_p[k] && distances_5[k + 1] < distances_5[k]) {
                    the_swap = distances_5[k + 1];
                    distances_5[k + 1] = distances_5[k];
                    distances_5[k] = the_swap;
                    swap = laps_p[k + 1];
                    laps_p[k + 1] = laps_p[k];
                    laps_p[k] = swap;
                    swap = sorted_cars_n[k + 1];
                    sorted_cars_n[k + 1] = sorted_cars_n[k];
                    sorted_cars_n[k] = swap;
                    continue;
                }
            }
        }
        for (this_other_car = 0; this_other_car < 0x27; this_other_car++) {
            *(int *)((char *)car_2 + this_other_car * 4) = sorted_cars_n[this_other_car];
        }
        the_car = car_2[0];
        if (cars[focus_car].position < 6 || (unsigned char)team_transport[race_team].cars_sent_out == 0) {
            car_3 = 0;
        }
        else {
            if (cars[focus_car].position > 0x14) {
                car_3 = 0x14;
            }
            else {
                car_3 = cars[focus_car].position - 3;
            }
        }
        if (session_type != 5) {
            car_3 = 0;
        }
        count_7 = car_3;
        j = car_3;
        last_row_4 = j + (session_type == 5 ? 6 : car_6);
        y = 0x20;
        for (; last_row_4 > j; j++) {
            y += 0xf;
            car_7 = *(int *)((char *)car_2 + count_7 * 4);
            fill_area(0x1e, y, 0x104, 0xf, 0xb);
            cars[car_7].unread_010 = cars[car_7].position;
            driver_2 = cars[car_7].driver;
            draw_text(driver_name(driver_2), 0x2e, y, 0);
            sprintf((int)text_9, "%d", cars[car_7].lap);
            draw_text((int)text_9, 0x120 - text_width((int)text_9, 0), y, 0);
            draw_text((int)(team_names + teams[cars[car_7].team].name * 0x14), 0x9f, y, 0);
            if (cars[car_7].state == CAR_OUT) {
                draw_text(load_text(0x1c00), 0x21, y, 0);
                draw_text(load_text(0x2672), 0xd7, y, 0);
            }
            else {
                draw_number(j + 1, 0x21, y, 0);
                if ((cars[car_7].laps_since_pit < 0 && cars[car_7].lap > 1 && cars[the_car].last_split == 0) || cars[car_7].state == CAR_IN_GARAGE || (char)car_is_in_pits(car_7) != 0) {
                    strcpy((int)text_9, load_text(0x2671));
                }
                else {
                    if (session_type == 5 && cars[car_7].laps_since_pit <= 1 && cars[car_7].time_at_split_1[0] == -1) {
                        strcpy((int)text_9, load_text(0x2672));
                    }
                    else {
                        if (session_type != 5 || cars[car_7].state == CAR_FINISHED) {
                            if (session_type == 5) {
                                sprintf((int)text_9, "%.1d.%.2d:%.2d.%.3d", cars[car_7].race_hours, cars[car_7].race_minutes, cars[car_7].race_seconds, cars[*(int *)((char *)car_2 + count_7 * 4)].race_fraction);
                            }
                            else {
                                sprintf((int)text_9, "%.2d:%.2d.%.3d", cars[car_7].lap_minutes, cars[car_7].lap_seconds, cars[car_7].lap_fraction);
                            }
                        }
                        else {
                            gap_a = gap_between_cars(the_car, car_7);
                            if (gap_a.lap == 0) {
                                if (j == 0) {
                                    text_9[0] = 0;
                                }
                                else {
                                    if (gap_a.is_clean != 0 && the_car != car_7) {
                                        draw_text("+", 0xd2, y, 0);
                                    }
                                    else {
                                        if (gap_a.is_clean == 0) {
                                            draw_text("-", 0xd2, y, 0);
                                        }
                                    }
                                    sprintf((int)text_9, "%.2d:%.2d.%.3d", abs(gap_a.minutes), abs(gap_a.seconds), abs(gap_a.fraction));
                                }
                            }
                            else {
                                strcpy((int)text_9, load_text(0x2672));
                            }
                        }
                    }
                }
                if (j != 0) {
                    draw_text((int)text_9, 0xd8, y, 0);
                }
            }
            count_7++;
        }
        if (car_3 == 0 && session_type == 5 && car_count != 0) {
            if ((char)car_is_in_pits(the_car) != 0 || (cars[the_car].laps_since_pit <= 0 && cars[the_car].lap > 1 && cars[the_car].last_split == 0) || cars[the_car].state == CAR_IN_GARAGE) {
                strcpy((int)text_9, load_text(0x2671));
            }
            else {
                if ((race_flags & 8) != 0) {
                    sprintf((int)text_9, "%d:%.2d:%.2d.%.3d", cars[car_2[0]].lap_hours, cars[car_2[0]].lap_minutes, cars[car_2[0]].lap_seconds, cars[car_2[0]].lap_fraction);
                }
                else {
                    j = last_split_passed(the_car);
                    if (cars[the_car].laps_since_pit <= 1 && cars[the_car].time_at_split_1[0] == -1) {
                        strcpy((int)text_9, load_text(0x2672));
                    }
                    else {
                        split_j = split_time(the_car, j);
                        sprintf((int)text_9, "%d:%.2d:%.2d.%.3d", split_j->hours, split_j->minutes, split_j->seconds, split_j->fraction);
                    }
                }
            }
            draw_text((int)text_9, 0xd8, 0x2f, 0);
        }
        redraw_whole_window();
        pop_window();
    }
}
