/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050f5f0.

#include "course.h"
#include "car.h"
#include "result.h"
#include "track.h"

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
extern int time_per_point;
extern short car_count;
extern int clear_result_table();
extern int add_result();
extern int rand();

void play_out_last_laps(int car)
{
    int time_l;
    int car_e;
    int car_times[39];
    int points_left;
    int lap_j;
    int c;
    int swapped_2;
    int swapped_time_7;
    int this_car_list[39];
    int time_9;
    int count_8;
    int time_left_4;
    int car_5;
    int the_car_laps[39];

    count_8 = 0;
    if (cars[car].track_position >> 1 <= course.point_count) {
        points_left = course.point_count - (cars[car].track_position >> 1);
    }
    else {
        points_left = 1;
    }
    lap_j = cars[car].lap_target - cars[car].lap;
    time_9 = current_track.fastest_lap_fraction + (current_track.fastest_lap_minutes * 0x3c + current_track.fastest_lap_seconds) * 0x3e8;
    time_left_4 = points_left * time_per_point;
    time_left_4 += lap_j * time_9;
    for (car_e = 0; car_count > car_e; car_e++) {
        if (cars[car_e].status < STATUS_NOT_RUNNING) {
            time_l = race_times[car_e].time[FRACTION] + ((race_times[car_e].time[HOURS] * 0x3c + race_times[car_e].time[MINUTES]) * 0x3c + race_times[car_e].time[SECONDS]) * 0x3e8;
            time_l += cars[car_e].lap_fraction + (cars[car_e].lap_minutes * 0x3c + cars[car_e].lap_seconds) * 0x3e8;
            time_l += (course.point_count - (cars[car_e].track_position >> 1)) * time_per_point;
            time_l += lap_j * time_9;
            time_l += rand() * 0xa / 0x7fff;
            cars[car_e].lap = cars[car_e].lap + lap_j;
            if (cars[car_e].state == CAR_FINISHED && (cars[car_e].previous_state == 0x86 || cars[car_e].previous_state == 0x85)) {
                cars[car_e].lap--;
            }
            cars[car_e].race_fraction = (unsigned int)time_l % 0x3e8;
            cars[car_e].race_seconds = (unsigned int)((unsigned int)time_l / 0x3e8) % 0x3c;
            cars[car_e].race_minutes = (unsigned int)((unsigned int)time_l / 0xea60) % 0x3c;
            cars[car_e].race_hours = (unsigned int)((unsigned int)time_l / 0x36ee80) % 0x3c;
        }
        else {
            if (cars[car_e].status == STATUS_RACE || cars[car_e].status == STATUS_OUT_OF_RACE ? 1 : 0) {
            }
        }
    }
    for (car_5 = 0; car_5 < 0x27; car_5++) {
        this_car_list[car_5] = car_5;
        if (!(cars[car_5].status == STATUS_RACE || cars[car_5].status == STATUS_OUT_OF_RACE ? 1 : 0)) {
            car_times[car_5] = -3;
            the_car_laps[car_5] = -3;
        }
        else {
            count_8++;
            car_times[car_5] = race_times[car_5].time[HOURS] * 360000 + race_times[car_5].time[MINUTES] * 6000 + race_times[car_5].time[SECONDS] * 100 + race_times[car_5].time[FRACTION] / 100;
            the_car_laps[car_5] = race_times[car_5].laps;
        }
    }
    for (car_5 = 0; car_5 < 0x26; car_5++) {
        for (c = 0; c < 0x26; c++) {
            if (the_car_laps[c + 1] > the_car_laps[c]) {
                swapped_time_7 = car_times[c + 1];
                car_times[c + 1] = car_times[c];
                car_times[c] = swapped_time_7;
                swapped_2 = the_car_laps[c + 1];
                the_car_laps[c + 1] = the_car_laps[c];
                the_car_laps[c] = swapped_2;
                swapped_2 = this_car_list[c + 1];
                this_car_list[c + 1] = this_car_list[c];
                this_car_list[c] = swapped_2;
                continue;
            }
            if (the_car_laps[c + 1] == the_car_laps[c] && car_times[c + 1] < car_times[c]) {
                swapped_time_7 = car_times[c + 1];
                car_times[c + 1] = car_times[c];
                car_times[c] = swapped_time_7;
                swapped_2 = the_car_laps[c + 1];
                the_car_laps[c + 1] = the_car_laps[c];
                the_car_laps[c] = swapped_2;
                swapped_2 = this_car_list[c + 1];
                this_car_list[c + 1] = this_car_list[c];
                this_car_list[c] = swapped_2;
                continue;
            }
        }
    }
    clear_result_table((int)&race_finishers);
    for (car_5 = 0; car_5 < count_8; car_5++) {
        car_e = this_car_list[car_5];
        add_result((int)&race_finishers, car_e, cars[car_e].race_hours, cars[car_e].race_minutes, cars[car_e].race_seconds, cars[car_e].race_fraction, cars[car_e].lap);
    }
}
