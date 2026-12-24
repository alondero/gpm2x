/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052abb0.

#include "text.h"
#include "lap.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_page_background();
extern int load_backdrop();
extern int time_is_faster();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_lap_times_page(void)
{
    int sum_minutes;
    int fraction;
    int sum_seconds_5;
    int car_n;
    int the_count;
    int k;
    char text_3[8];
    int j;
    int x_j;
    struct lap_time *lap;
    int count_l;
    char text[8];
    struct lap_time lap_time_6;
    int counter_k;
    struct {
        short unread;
        short count_3;
    } record_j;
    struct {
        short count_4;
        short count_5;
    } record_i;
    struct {
        short fraction;
        char unread;
        char unread_2;
    } the_total;
    char text_j[52];
    int columns[4] = {0x32, 0xc8, 0x15e, 0x1f4};
    int rows_in_column[4] = {0x17, 0x17, 0x14, 0x14};

    car_n = page_choice_1;
    counter_k = -1;
    lap = lap_times[car_n];
    record_j.unread = 0;
    record_j.count_3 = 0;
    record_i.count_4 = 0;
    record_i.count_5 = 0;
    the_total.fraction = 0;
    the_total.unread = 0;
    the_total.unread_2 = 0;
    lap_time_6.lap = 0;
    lap_time_6.hours = 0x270f;
    lap_time_6.minutes = 0x270f;
    lap_time_6.seconds = 0x270f;
    lap_time_6.fraction = 0x270f;
    lap_time_6.unread_0a = 0;
    lap_time_6.is_clean = 0;
    load_backdrop("dumgame.pcx", 0x104);
    draw_page_background(0x60);
    text_colour = 0xb;
    sprintf((int)text_j, load_text(0x2766), driver_name(cars[car_n].driver));
    draw_text((int)text_j, columns[0] - 0x12, 0x12, 4);
    strcpy((int)text_3, load_text(0x2764));
    strcpy((int)text, load_text(0x3b6f));
    text_colour = 0xdc;
    for (k = 0; k < 4; k++) {
        draw_text(load_text(0x1b9c), columns[k] - 0x12, 0x28, 0);
        draw_text(load_text(0x1b9b), columns[k] + 0x19, 0x28, 0);
    }
    for (k = 0; cars[car_n].lap > k; k++) {
        if (lap->is_clean == 1 && time_is_faster(0, lap->minutes, lap->seconds, lap->fraction, 0, lap_time_6.minutes, lap_time_6.seconds, lap_time_6.fraction) != 0) {
            counter_k = k;
            lap_time_6 = *(struct lap_time *)(lap);
        }
        lap++;
    }
    lap = &lap_times[car_n][1];
    the_count = 0;
    count_l = the_count;
    x_j = columns[the_count];
    j = 0x39;
    for (k = 1; cars[car_n].lap > k; k++) {
        if (k != 0) {
            if (counter_k == k) {
                text_colour = 0xdc;
            }
            else {
                text_colour = 0xb;
            }
            sprintf((int)text_j, "%d.", k);
            draw_text((int)text_j, x_j - text_width((int)text_j, 0), j, 0);
            goto LAB_0052b0da;
            fraction = lap_times[car_n][0].fraction + lap->fraction;
            sum_seconds_5 = lap_times[car_n][0].seconds + lap->seconds;
            sum_minutes = lap_times[car_n][0].minutes + lap->minutes;
            if (fraction >= 0x3e8) {
                fraction -= 0x3e8;
                sum_seconds_5++;
            }
            if (sum_seconds_5 >= 0x3c) {
                sum_seconds_5 -= 0x3c;
                sum_minutes++;
            }
            if (sum_minutes >= 0x3c) {
                sum_minutes -= 0x3c;
            }
            sprintf((int)text_j, "%d:%.2d:%.3d", sum_minutes, sum_seconds_5, fraction);
            goto LAB_0052b103;
        LAB_0052b0da:
            ;
            sprintf((int)text_j, "%d:%.2d:%.3d", lap->minutes, lap->seconds, lap->fraction);
        LAB_0052b103:
            ;
            draw_text((int)text_j, x_j + 0x19, j, 0);
            if (lap->is_clean == 0) {
                if (k == 0) {
                    draw_text((int)text, x_j + 0x5a, j, 0);
                }
                else {
                    draw_text((int)text_3, x_j + 0x5a, j, 0);
                }
            }
            the_total.fraction = lap->fraction + the_total.fraction;
            while (the_total.fraction >= 0x3e8) {
                the_total.fraction = the_total.fraction - 0x3e8;
                record_i.count_5++;
            }
            record_i.count_5 = lap->seconds + record_i.count_5;
            while (record_i.count_5 >= 0x3c) {
                record_i.count_5 = record_i.count_5 - 0x3c;
                record_i.count_4++;
            }
            record_i.count_4 = lap->minutes + record_i.count_4;
            while (record_i.count_4 >= 0x3c) {
                record_i.count_4 = record_i.count_4 - 0x3c;
                record_j.count_3++;
            }
            lap++;
            if (k != 0) {
                count_l++;
                if (rows_in_column[the_count] <= count_l) {
                    count_l = 0;
                    the_count++;
                    x_j = columns[the_count];
                    j = 0x39;
                }
                else {
                    j += 0x10;
                }
            }
        }
    }
    if (cars[car_n].lap <= 1) {
        the_total.fraction = 0;
        record_i.count_5 = the_total.fraction;
        record_i.count_4 = record_i.count_5;
        record_j.count_3 = record_i.count_4;
    }
    text_colour = 0xb;
    sprintf((int)text_j, load_text(0x2765), record_j.count_3, record_i.count_4, record_i.count_5, the_total.fraction);
    draw_text((int)text_j, 0x1bc, 0x186, 0);
}
