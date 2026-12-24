/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050ffe0.
//
// The three marks in the sum of the race time add no code. An unsigned SECONDS term gives 6 differing instructions
// instead of 17, and no mixture of signs or order of the terms gives none.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"
#include "result.h"
#include "car.h"

int add_result(int times, int car, int race_hours, int race_minutes, int race_seconds, int race_fraction, int lap);

void end_race_at_two_hours(void)
{
    int flag;
    int other_car;
    int e;
    int car_6;
    int this_swap;
    int count_9;
    int this_car_list[39];
    int car_times[39];
    int car_3;
    int unread_8[3];
    int the_car_laps[39];

    count_9 = 0;
    for (car_6 = 0; car_6 < 0x27; car_6 = car_6 + 1) {
        this_car_list[car_6] = car_6;
        if ((cars[car_6].status == STATUS_RACE) || (cars[car_6].status == STATUS_OUT_OF_RACE)) {
            flag = 1;
        }
        else {
            flag = 0;
        }
        if (!flag) {
            car_times[car_6] = -3;
            the_car_laps[car_6] = -3;
        }
        else {
            count_9 = count_9 + 1;
            car_times[car_6] = (race_times[car_6].time[HOURS] + 0) * 360000 + race_times[car_6].time[MINUTES] * 6000 + (race_times[car_6].time[SECONDS] + 0) * 100 + race_times[(&car_6)[0]].time[FRACTION] / 100;
            car_times[car_6] = car_times[car_6] + cars[car_6].position * 20000;
            the_car_laps[car_6] = (int)race_times[car_6].laps;
        }
    }
    for (car_6 = 0; car_6 < 0x26; car_6 = car_6 + 1) {
        for (e = 0; e < 0x26; e = e + 1) {
            if (the_car_laps[e + 1] > the_car_laps[e]) {
                this_swap = car_times[e + 1];
                car_times[e + 1] = car_times[e];
                car_times[e] = this_swap;
                car_3 = the_car_laps[e + 1];
                the_car_laps[e + 1] = the_car_laps[e];
                the_car_laps[e] = car_3;
                car_3 = this_car_list[e + 1];
                this_car_list[e + 1] = this_car_list[e];
                this_car_list[e] = car_3;
                continue;
            }
            if ((the_car_laps[e + 1] == the_car_laps[e]) && (car_times[e + 1] < car_times[e])) {
                this_swap = car_times[e + 1];
                car_times[e + 1] = car_times[e];
                car_times[e] = this_swap;
                car_3 = the_car_laps[e + 1];
                the_car_laps[e + 1] = the_car_laps[e];
                the_car_laps[e] = car_3;
                car_3 = this_car_list[e + 1];
                this_car_list[e + 1] = this_car_list[e];
                this_car_list[e] = car_3;
                continue;
            }
        }
    }
    car_3 = this_car_list[0];
    cars[car_3].race_hours = 2;
    cars[car_3].race_minutes = 0;
    cars[car_3].race_seconds = 0;
    cars[car_3].race_fraction = 0;
    for (car_6 = 0; car_6 < count_9; car_6 = car_6 + 1) {
        other_car = this_car_list[car_6];
        if ((car_6 != 0) && (cars[other_car].lap == cars[car_3].lap)) {
            cars[other_car].race_hours = 2;
            cars[other_car].race_minutes = 0;
            cars[other_car].race_seconds = 0;
            cars[other_car].race_fraction = 0;
        }
        add_result(&race_finishers, other_car, (int)cars[other_car].race_hours, (int)cars[other_car].race_minutes, (int)cars[other_car].race_seconds, (int)cars[other_car].race_fraction, cars[other_car].lap);
    }
}
