/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00510680.

#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern unsigned char roll_length;
extern int time_per_point;
extern short first_finisher;
extern int distance_ahead();
extern int add_race_time();

void sort_cars_by_race_time(void)
{
    int the_order[39];
    int i;
    int count;
    int total_times_5[39];
    int car_2;
    int this_time_behind;
    int swap_a;
    int the_minutes;
    int fraction_5;
    int unread_h;
    int swap;
    int the_car;
    int unread_8;
    int the_car_laps[39];
    int extra_seconds_4;
    int car;

    car = 0;
    unread_8 = 0;
    count = 0;
    for (car = 0; car < 0x27; car++) {
        the_order[car] = car;
        if (!(cars[car].status == STATUS_RACE || cars[car].status == STATUS_OUT_OF_RACE ? 1 : 0)) {
            total_times_5[car] = -3;
            the_car_laps[car] = -3;
        }
        else {
            count++;
            total_times_5[car] = race_times[car].time[HOURS] * 360000 + race_times[car].time[MINUTES] * 6000 + race_times[car].time[SECONDS] * 100 + race_times[car].time[FRACTION] / 100;
            the_car_laps[car] = race_times[car].laps;
        }
    }
    for (car = 0; car < 0x26; car++) {
        for (i = 0; i < 0x26; i++) {
            if (the_car_laps[i + 1] > the_car_laps[i]) {
                swap = total_times_5[i + 1];
                total_times_5[i + 1] = total_times_5[i];
                total_times_5[i] = swap;
                swap_a = the_car_laps[i + 1];
                the_car_laps[i + 1] = the_car_laps[i];
                the_car_laps[i] = swap_a;
                swap_a = the_order[i + 1];
                the_order[i + 1] = the_order[i];
                the_order[i] = swap_a;
                continue;
            }
            if (the_car_laps[i + 1] == the_car_laps[i] && total_times_5[i + 1] < total_times_5[i]) {
                swap = total_times_5[i + 1];
                total_times_5[i + 1] = total_times_5[i];
                total_times_5[i] = swap;
                swap_a = the_car_laps[i + 1];
                the_car_laps[i + 1] = the_car_laps[i];
                the_car_laps[i] = swap_a;
                swap_a = the_order[i + 1];
                the_order[i + 1] = the_order[i];
                the_order[i] = swap_a;
                continue;
            }
        }
    }
    unread_h = race_times[first_finisher].time[HOURS] * 360000 + race_times[first_finisher].time[MINUTES] * 6000 + race_times[first_finisher].time[SECONDS] * 100 + race_times[first_finisher].time[FRACTION] / 100;
    roll_length = (char)count;
    for (the_car = 0; the_car < 0x27; the_car++) {
        cars[the_car].position = 0x1a;
    }
    for (the_car = 0; roll_length > the_car; the_car++) {
        car_2 = the_order[the_car];
        cars[car_2].position = the_car;
        race_times[car_2].driver = cars[car_2].driver;
        race_times[car_2].team = cars[car_2].team;
        if (race_times[first_finisher].laps - 1 <= race_times[car_2].laps && the_car != 0) {
            this_time_behind = distance_ahead(car_2, first_finisher) * time_per_point;
            *(unsigned int *)&this_time_behind >>= 1;
            the_minutes = (unsigned int)this_time_behind / 0x8ca0;
            this_time_behind -= the_minutes * 0x8ca0;
            extra_seconds_4 = (unsigned int)this_time_behind / 0x258;
            this_time_behind -= extra_seconds_4 * 0x258;
            fraction_5 = this_time_behind;
            race_times[car_2].time[FRACTION] = race_times[first_finisher].time[FRACTION];
            race_times[car_2].time[SECONDS] = race_times[first_finisher].time[SECONDS];
            race_times[car_2].time[MINUTES] = race_times[first_finisher].time[MINUTES];
            race_times[car_2].time[HOURS] = race_times[first_finisher].time[HOURS];
            race_times[car_2].time[FRACTION] = race_times[car_2].time[FRACTION] + fraction_5;
            if (race_times[car_2].time[FRACTION] >= 0x3e8) {
                race_times[car_2].time[FRACTION] = race_times[car_2].time[FRACTION] - 0x3e8;
                race_times[car_2].time[SECONDS]++;
            }
            race_times[car_2].time[SECONDS] = race_times[car_2].time[SECONDS] + extra_seconds_4;
            if (race_times[car_2].time[SECONDS] >= 0x3c) {
                race_times[car_2].time[SECONDS] = race_times[car_2].time[SECONDS] - 0x3c;
                race_times[car_2].time[MINUTES]++;
            }
            race_times[car_2].time[MINUTES] = race_times[car_2].time[MINUTES] + the_minutes;
            if (race_times[car_2].time[MINUTES] >= 0x3c) {
                race_times[car_2].time[MINUTES] = race_times[car_2].time[MINUTES] - 0x3c;
                race_times[car_2].time[HOURS]++;
            }
            cars[car_2].race_hours = race_times[car_2].time[HOURS];
            race_results[the_car].time[HOURS] = cars[car_2].race_hours;
            cars[car_2].race_minutes = race_times[car_2].time[MINUTES];
            race_results[the_car].time[MINUTES] = cars[car_2].race_minutes;
            cars[car_2].race_seconds = race_times[car_2].time[SECONDS];
            race_results[the_car].time[SECONDS] = cars[car_2].race_seconds;
            cars[car_2].race_fraction = race_times[car_2].time[FRACTION];
            race_results[the_car].time[FRACTION] = cars[car_2].race_fraction;
        }
        add_race_time((int)&race_finishers, car_2, cars[car_2].race_hours, cars[car_2].race_minutes, cars[car_2].race_seconds, cars[car_2].race_fraction, cars[car_2].lap);
    }
}
