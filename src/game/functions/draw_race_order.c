/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049fc90.

#include "lap.h"
#include "result.h"
#include "text.h"
#include "team.h"
#include "car.h"

extern int app_instance;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char text_buffer[];
extern char text_colour;
extern char team_names[];
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int fill_area();
extern int clear_team_times();
extern int draw_positions_window();
extern int last_split_passed();
extern int split_time();
struct lap_time gap_between_cars(int car, int other_car);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_race_order(void)
{
    int j;
    int the_car_laps[39];
    int d;
    int split_k;
    int swap_k;
    struct lap_time *gap_2;
    int car_m;
    int car_2;
    int this_shown_minutes;
    int order[39];
    int car_5;
    int this_position;
    int swap_5;
    struct lap_time *split;
    int other_car_m;
    int driver_2;
    int fraction_8;
    struct lap_time gap_a;
    char text_j[100];
    int k;
    int sort_times[39];
    int the_shown_seconds;

    gap_2 = &gap_a;
    if ((race_flags & 8) != 0 || session_type != 5) {
        draw_positions_window();
        return;
    }
    else {
        if ((race_flags & 0x200) != 0 || session_type != 5) {
        }
        else {
            clear_team_times();
            return;
        }
    }
    d = 0x20;
    text_colour = 0xa;
    for (this_position = 0; this_position < 0x27; this_position++) {
        car_2 = -1;
        car_m = 0;
        do {
            if (cars[car_m].position == this_position && (cars[car_m].status == STATUS_RACE || cars[car_m].status == STATUS_OUT_OF_RACE ? 1 : 0) != 0) {
                car_2 = car_m;
                goto LAB_0049fe1a;
            }
            else {
                car_m++;
            }
        } while (car_m < 0x27);
    LAB_0049fe1a:
        ;
        if (car_2 != -1) {
            order[this_position] = car_2;
            sort_times[this_position] = race_times[car_2].time[HOURS] * 360000 + race_times[car_2].time[MINUTES] * 6000 + race_times[car_2].time[SECONDS] * 100 + race_times[car_2].time[FRACTION] / 100;
            the_car_laps[this_position] = race_times[car_2].laps;
        }
        else {
            order[this_position] = car_2;
            sort_times[this_position] = -3;
            the_car_laps[this_position] = -3;
        }
    }
    for (this_position = 0; this_position < 0x26; this_position++) {
        for (k = 0; k < 0x26; k++) {
            if ((the_car_laps[k + 1]) > the_car_laps[k]) {
                swap_k = sort_times[k + 1];
                sort_times[k + 1] = sort_times[k];
                sort_times[k] = swap_k;
                swap_5 = the_car_laps[k + 1];
                the_car_laps[k + 1] = the_car_laps[k];
                the_car_laps[k] = swap_5;
                swap_5 = order[k + 1];
                order[k + 1] = order[k];
                order[k] = swap_5;
                continue;
            }
            if (the_car_laps[k + 1] == the_car_laps[k] && sort_times[k + 1] < sort_times[k]) {
                swap_k = sort_times[k + 1];
                sort_times[k + 1] = sort_times[k];
                sort_times[k] = swap_k;
                swap_5 = the_car_laps[k + 1];
                the_car_laps[k + 1] = the_car_laps[k];
                the_car_laps[k] = swap_5;
                swap_5 = order[k + 1];
                order[k + 1] = order[k];
                order[k] = swap_5;
                continue;
            }
        }
    }
    for (j = 0; j < 6; j++) {
        d += 0xf;
        car_5 = order[j];
        driver_2 = cars[car_5].driver;
        if (j == 0) {
            other_car_m = car_5;
            split_k = last_split_passed(other_car_m);
            split = split_time(other_car_m, split_k);
        }
        draw_text(driver_name(driver_2), 0x2e, d, 0);
        sprintf((int)text_j, "%d", cars[car_5].lap);
        draw_text((int)text_j, 0x120 - text_width((int)text_j, 0), d, 0);
        draw_text((int)(team_names + teams[cars[car_5].team].name * 0x14), 0x9f, d, 0);
        if (cars[car_5].state == CAR_OUT) {
            draw_text(load_text(0x1c00), 0x21, d, 0);
            draw_text(load_text(0x1c01), 0xd7, d, 0);
        }
        else {
            draw_number(j + 1, 0x21, d, 0);
            if ((cars[car_5].laps_since_pit <= 1 && cars[car_5].lap > 1) || cars[car_5].state == CAR_IN_GARAGE) {
                strcpy((int)text_j, load_text(0x1c01));
            }
            else {
                if (session_type != 5 || cars[car_5].state == CAR_FINISHED) {
                    if (session_type == 5) {
                        sprintf((int)text_j, "%.1d.%.2d:%.2d.%.3d", cars[car_5].race_hours, cars[car_5].race_minutes, cars[car_5].race_seconds, cars[car_5].race_fraction);
                    }
                    else {
                        sprintf((int)text_j, "%.2d:%.2d.%.3d", cars[car_5].lap_minutes, cars[car_5].lap_seconds, cars[car_5].lap_fraction);
                    }
                }
                else {
                    if (j == 0) {
                        text_j[0] = 0;
                    }
                    else {
                        gap_a = gap_between_cars(other_car_m, car_5);
                        if (gap_a.lap != 0) {
                            strcpy((int)text_j, load_text(0x2672));
                        }
                        else {
                            this_shown_minutes = gap_2->minutes;
                            the_shown_seconds = gap_2->seconds;
                            fraction_8 = gap_2->fraction;
                            draw_text("+", 0xd2, d, 0);
                            sprintf((int)text_j, "%.2d:%.2d.%.3d", this_shown_minutes, the_shown_seconds, fraction_8);
                        }
                    }
                }
            }
            draw_text((int)text_j, 0xd8, d, 0);
        }
    }
    if ((cars[other_car_m].laps_since_pit <= 1 && cars[other_car_m].lap > 1) || cars[other_car_m].state == CAR_IN_GARAGE) {
        strcpy((int)text_j, load_text(0x1c01));
    }
    else {
        if ((race_flags & 8) != 0) {
            sprintf((int)text_j, "%d:%.2d:%.2d.%.3d", cars[other_car_m].lap_hours, cars[other_car_m].lap_minutes, cars[other_car_m].lap_seconds, cars[other_car_m].lap_fraction);
        }
        else {
            if (session_type == 5) {
                sprintf((int)text_j, "%d.%.2d:%.2d.%.3d", split->hours, split->minutes, split->seconds, split->fraction);
            }
            else {
                sprintf((int)text_j, "%.2d:%.2d.%.3d", split->minutes, split->seconds, split->fraction);
            }
        }
    }
    fill_area(0xd5, 0x2f, 0x3c, 0xf, 0xb);
    draw_text((int)text_j, 0x107 - text_width((int)text_j, 0), 0x2f, 0);
}
