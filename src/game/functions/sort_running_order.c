/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00521730.

#include "car.h"
#include "result.h"

extern short laps_to_run;
extern char car_incident[];
extern short car_count;
int rand();

void sort_running_order(void)
{
    int this_final_loop;
    int car;
    int indices_6[39];
    int valid_count_9;
    int the_inner;
    int times_7[39];
    int temp_swap_2;
    int pass_a;
    int the_temp_time;
    int scores_8[39];

    valid_count_9 = 0;
    pass_a = 0;
    for (car = 0; car < 0x27; car = car + 1) {
        indices_6[car] = car;
        if (8 <= cars[car].status) {
            times_7[car] = -3;
            scores_8[car] = -3;
            goto row_valid_done;
        }
        valid_count_9 = valid_count_9 + 1;
        times_7[car] = race_times[car].time[HOURS] * 360000 + race_times[car].time[MINUTES] * 6000 + race_times[car].time[SECONDS] * 100 + race_times[car].time[FRACTION] / 100;
        scores_8[car] = (int)race_times[car].laps;
        if ((cars[car].state == CAR_OUT) && (laps_to_run <= race_times[car].laps)) {
            scores_8[car] = scores_8[car] - 1;
        }
        if (cars[car].state == CAR_FINISHED) {
            scores_8[car] = scores_8[car] + 10;
        }
    row_valid_done:
        ;
    }
    do {
    sort_outer_start:
        for (car = 0; car < 0x26; car = car + 1) {
            for (the_inner = 0; the_inner < 0x26; the_inner = the_inner + 1) {
                if (scores_8[the_inner] < scores_8[the_inner + 1]) {
                    the_temp_time = times_7[the_inner + 1];
                    times_7[the_inner + 1] = times_7[the_inner];
                    times_7[the_inner] = the_temp_time;
                    temp_swap_2 = scores_8[the_inner + 1];
                    scores_8[the_inner + 1] = scores_8[the_inner];
                    scores_8[the_inner] = temp_swap_2;
                    temp_swap_2 = indices_6[the_inner + 1];
                    indices_6[the_inner + 1] = indices_6[the_inner];
                    indices_6[the_inner] = temp_swap_2;
                    continue;
                }
                if ((scores_8[the_inner] == scores_8[the_inner + 1]) && (times_7[the_inner + 1] < times_7[the_inner])) {
                    the_temp_time = times_7[the_inner + 1];
                    times_7[the_inner + 1] = times_7[the_inner];
                    times_7[the_inner] = the_temp_time;
                    temp_swap_2 = scores_8[the_inner + 1];
                    scores_8[the_inner + 1] = scores_8[the_inner];
                    scores_8[the_inner] = temp_swap_2;
                    temp_swap_2 = indices_6[the_inner + 1];
                    indices_6[the_inner + 1] = indices_6[the_inner];
                    indices_6[the_inner] = temp_swap_2;
                    continue;
                }
            }
        }
        if (scores_8[1] + 4 < scores_8[0]) {
            scores_8[0] = scores_8[1] - 2;
            race_times[indices_6[0]].laps = (short)scores_8[0];
            pass_a = pass_a + 1;
            if (pass_a < 3) {
                goto sort_outer_start;
            }
        }
    } while (0);
    for (the_inner = 0; the_inner < 0x27; the_inner = the_inner + 1) {
        cars[indices_6[the_inner]].position = (short)the_inner;
    }
    for (this_final_loop = 0; this_final_loop < car_count; this_final_loop = this_final_loop + 1) {
        if ((cars[this_final_loop].state == CAR_PLAYED_OUT) && ((int)race_times[this_final_loop].laps < laps_to_run - 4)) {
            car_incident[this_final_loop] = (char)((rand() << 4) / 0x7fff);
            if ((car_incident[this_final_loop] == 0) || (((car_incident[this_final_loop] == '\r' || (car_incident[this_final_loop] == 14)) || (car_incident[this_final_loop] == 'G')))) {
                car_incident[this_final_loop] = 10;
            }
            cars[this_final_loop].state = CAR_OUT;
        }
    }
}
