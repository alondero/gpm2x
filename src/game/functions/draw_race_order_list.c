/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005197b0.

#include "text.h"
#include "result.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern short laps_to_run;
extern unsigned char session_type;
extern char session_started;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int draw_centred_text();
extern int text_width();
extern int driver_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_race_order_list(void)
{
    int hours_2;
    int b;
    int this_shown_car;
    int sorted_cars_6[39];
    int count_7;
    int y_a;
    int car_times[39];
    int x_a;
    int car_4;
    int laps_a;
    int this_time_behind;
    int shown_fraction_5;
    int middle_shown;
    int first_shown;
    int the_first_time;
    char text_j[52];
    int laps_done_4[39];

    count_7 = 0;
    for (car_4 = 0; car_4 < 0x27; car_4++) {
        sorted_cars_6[car_4] = car_4;
        if (!((cars[car_4].status == STATUS_RACE || cars[car_4].status == STATUS_OUT_OF_RACE ? 1 : 0) != 0)) {
            car_times[car_4] = -3;
            laps_done_4[car_4] = -3;
        }
        else {
            count_7++;
            car_times[car_4] = race_times[car_4].time[HOURS] * 360000 + race_times[car_4].time[MINUTES] * 6000 + race_times[car_4].time[SECONDS] * 100 + race_times[car_4].time[FRACTION] / 100;
            laps_done_4[car_4] = race_times[car_4].laps;
        }
    }
    for (car_4 = 0; car_4 < 0x26; car_4++) {
        for (b = 0; b < 0x26; b++) {
            if ((laps_done_4[b + 1]) > laps_done_4[b]) {
                hours_2 = car_times[b + 1];
                car_times[b + 1] = car_times[b];
                car_times[b] = hours_2;
                laps_a = laps_done_4[b + 1];
                laps_done_4[b + 1] = laps_done_4[b];
                laps_done_4[b] = laps_a;
                laps_a = sorted_cars_6[b + 1];
                sorted_cars_6[b + 1] = sorted_cars_6[b];
                sorted_cars_6[b] = laps_a;
                continue;
            }
            if ((laps_done_4[b + 1]) == laps_done_4[b] && car_times[b + 1] < car_times[b]) {
                hours_2 = car_times[b + 1];
                car_times[b + 1] = car_times[b];
                car_times[b] = hours_2;
                laps_a = laps_done_4[b + 1];
                laps_done_4[b + 1] = laps_done_4[b];
                laps_done_4[b] = laps_a;
                laps_a = sorted_cars_6[b + 1];
                sorted_cars_6[b + 1] = sorted_cars_6[b];
                sorted_cars_6[b] = laps_a;
                continue;
            }
        }
    }
    text_colour = 0xa;
    draw_centred_text(load_text(0x2322), 0x140, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(load_text(0x2322), 0x140, 0x3d, 9);
    text_colour = 0xdc;
    draw_text(load_text(0x1b99), 7, 0x88, 0);
    draw_text(load_text(0x1b99), 0x145, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x8e, 0x88, 0);
    draw_text(load_text(0x1b9a), 0x1cc, 0x88, 0);
    draw_text(load_text(0x1b9b), 0xe4, 0x88, 0);
    draw_text(load_text(0x1b9b), 0x223, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x125, 0x88, 0);
    draw_text(load_text(0x1b9c), 0x263, 0x88, 0);
    if (session_started == 0) {
        count_7 = qualifying_times.count;
        for (car_4 = 0; car_4 < count_7; car_4++) {
            sorted_cars_6[car_4] = qualifying_times.rows[car_4].car;
        }
    }
    text_colour = 0xb;
    for (car_4 = 0; car_4 < count_7; car_4++) {
        if (car_4 >= 0xd) {
            x_a = 0x145;
        }
        else {
            x_a = 7;
        }
        y_a = (car_4 >= 0xd ? car_4 - 0xd << 4 : car_4 << 4) + 0x98;
        this_shown_car = sorted_cars_6[car_4];
        text_colour = 0xb;
        if (teams[race_times[this_shown_car].team].control == 1) {
            text_colour = 0xdc;
        }
        sprintf((int)text_j, "%.2d.", car_4 + 1);
        draw_text((int)text_j, x_a, y_a, 0);
        draw_text(driver_name(race_times[this_shown_car].driver), x_a + 0x16, y_a, 0);
        draw_text((int)(team_names + teams[race_times[this_shown_car].team].name * 0x14), x_a + 0x87, y_a, 0);
        if (car_4 == 0) {
            sprintf((int)text_j, "%d:%.2d:%.2d.%.3d", race_times[this_shown_car].time[HOURS], race_times[this_shown_car].time[MINUTES], race_times[this_shown_car].time[SECONDS], race_times[this_shown_car].time[FRACTION]);
            the_first_time = race_times[this_shown_car].time[HOURS] * 360000 + race_times[this_shown_car].time[MINUTES] * 6000 + race_times[this_shown_car].time[SECONDS] * 100 + race_times[this_shown_car].time[FRACTION] / 100;
        }
        else {
            if (laps_done_4[car_4] != laps_done_4[0]) {
                laps_a = laps_done_4[car_4] - laps_done_4[0];
                sprintf((int)text_j, load_text(0x12e0), laps_a);
            }
            else {
                this_time_behind = car_times[car_4];
                this_time_behind -= the_first_time;
                hours_2 = this_time_behind / 0x57e40;
                laps_a = hours_2;
                this_time_behind -= hours_2 * 0x57e40;
                hours_2 = this_time_behind / 0x1770;
                first_shown = hours_2;
                this_time_behind -= hours_2 * 0x1770;
                hours_2 = this_time_behind / 0x64;
                middle_shown = hours_2;
                this_time_behind -= hours_2 * 0x64;
                shown_fraction_5 = this_time_behind;
                sprintf((int)text_j, "+%d:%.2d:%.2d", first_shown, middle_shown, shown_fraction_5);
            }
        }
        draw_text((int)text_j, x_a + 0xdf, y_a, 0);
        laps_a = race_times[this_shown_car].laps;
        if (session_type == 5 && laps_to_run < laps_a) {
            laps_a = laps_to_run;
        }
        if (session_type == 5 && laps_a != 0) {
            laps_a--;
        }
        sprintf((int)text_j, "%d", laps_a);
        draw_text((int)text_j, x_a + 0x12e - text_width((int)text_j, 0), y_a, 0);
    }
}
