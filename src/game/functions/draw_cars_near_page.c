/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051c460.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "lap.h"
#include "team.h"
#include "result.h"
#include "car.h"
#include "text.h"

extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern short cars_finished;
extern char text_buffer[];
extern char team_names;
extern short focus_car;
extern int graphics_buffer;
extern char car_incident[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
unsigned char * driver_name(int driver);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text();
int car_in_place(int place);
char * last_name(char *name);
struct lap_time gap_between_cars(int car, int other_car);
unsigned int gap_text(int car, int other_car, char *text, unsigned char flags);
int car_number(int car);
int sprintf();

void draw_cars_near_page(void)
{
    unsigned int the_name;
    int this_picture;
    int own_place_4;
    int number_3;
    int time_ahead_8;
    int hours;
    char this_text[152];
    int b;
    int n;
    unsigned int number_6;
    int this_other_car;
    int race_time[39];
    int swap_9;
    int behind_8;
    int car_m;
    int driver_4;
    int laps_2[39];
    int the_shown_fraction;
    struct lap_time gap_4;
    int k;
    int the_quotient;
    int car_order[39];
    int seconds_3;
    int team_l;

    for (this_other_car = 0; this_other_car < 0x27; this_other_car = this_other_car + 1) {
        car_order[this_other_car] = this_other_car;
        if (8 <= cars[this_other_car].status) {
            race_time[this_other_car] = -3;
            laps_2[this_other_car] = -3;
        }
        else {
            race_time[this_other_car] = race_times[this_other_car].time[HOURS] * 360000 + race_times[this_other_car].time[MINUTES] * 6000 + race_times[this_other_car].time[SECONDS] * 100 + race_times[this_other_car].time[FRACTION] / 100;
            laps_2[this_other_car] = (int)race_times[this_other_car].laps;
        }
    }
    for (this_other_car = 0; this_other_car < 0x26; this_other_car = this_other_car + 1) {
        for (k = 0; k < 0x26; k = k + 1) {
            if (laps_2[k] < laps_2[k + 1]) {
                the_quotient = race_time[k + 1];
                race_time[k + 1] = race_time[k];
                race_time[k] = the_quotient;
                swap_9 = laps_2[k + 1];
                laps_2[k + 1] = laps_2[k];
                laps_2[k] = swap_9;
                swap_9 = car_order[k + 1];
                car_order[k + 1] = car_order[k];
                car_order[k] = swap_9;
                continue;
            }
            if ((laps_2[k + 1] == laps_2[k]) && (race_time[k + 1] < race_time[k])) {
                the_quotient = race_time[k + 1];
                race_time[k + 1] = race_time[k];
                race_time[k] = the_quotient;
                swap_9 = laps_2[k + 1];
                laps_2[k + 1] = laps_2[k];
                laps_2[k] = swap_9;
                swap_9 = car_order[k + 1];
                car_order[k + 1] = car_order[k];
                car_order[k] = swap_9;
                continue;
            }
        }
    }
    n = draw_aligned_text(load_text(0x233b), 0x20, 0x14, 10, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver), n, 0x14, 10, 0, 0);
    n = draw_aligned_text(load_text(0x233b), 0x1e, 0x12, 0xdc, 0, 0);
    draw_aligned_text(driver_name((int)cars[focus_car].driver), n, 0x12, 0xe0, 0, 0);
    draw_aligned_text(load_text(0x233c), 0x20, 0x48, 10, 0, 0);
    draw_aligned_text(load_text(0x233c), 0x1e, 0x46, 0xe0, 0, 0);
    draw_aligned_text(load_text(0x233d), 0x142, 0x48, 10, 0, 0);
    draw_aligned_text(load_text(0x233d), 0x140, 0x46, 0xe0, 0, 0);
    driver_4 = (int)cars[focus_car].driver;
    the_name = last_name(driver_name(driver_4));
    team_l = (int)cars[focus_car].team;
    number_3 = (int)cars[focus_car].position + (int)cars_finished;
    this_picture = number_3;
    for (car_m = 0; car_m < 0x1a; car_m = car_m + 1) {
        if (car_order[car_m] == (int)focus_car) break;
    }
    own_place_4 = car_m;
    b = 200;
    draw_picture(this_picture, 0x1e, b, 0x21, 0x21, scratch_buffer);
    n = draw_aligned_text(the_name, 0x43, b, 0xdc, 0, 0);
    text_colour = 0xb;
    n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14, 0x43, b + 0x20, 0);
    text_colour = 0xdc;
    gap_4 = gap_between_cars((int)focus_car, (int)focus_car);
    sprintf(this_text, "%.2d:%.2d.%.3d", (int)gap_4.minutes, (int)gap_4.seconds, (int)gap_4.fraction);
    n = draw_text(this_text, n + 10, b + 0x20, 0);
    text_colour = 0xb;
    n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
    text_colour = 0xdc;
    number_6 = car_number((int)focus_car);
    draw_number(number_6, n, b + 0x20, 0);
    draw_picture(teams[team_l].livery, 0x43, b + 0x30, 0x80, 0x1e, graphics_buffer);
    b = 200;
    draw_picture(own_place_4, 0x140, b, 0x21, 0x21, scratch_buffer);
    n = draw_aligned_text(the_name, 0x165, b, 0xdc, 0, 0);
    text_colour = 0xb;
    n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14, 0x165, b + 0x20, 0);
    text_colour = 0xdc;
    sprintf(this_text, "%d:%.2d:%.2d.%.3d", (int)race_times[focus_car].time[HOURS] , (int)race_times[focus_car].time[MINUTES], (int)race_times[focus_car].time[SECONDS], (int)race_times[focus_car].time[FRACTION]);
    n = draw_text(this_text, n + 10, b + 0x20, 0);
    text_colour = 0xb;
    n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
    text_colour = 0xdc;
    draw_number(number_6, n, b + 0x20, 0);
    draw_picture(teams[team_l].livery, 0x165, b + 0x30, 0x80, 0x1e, graphics_buffer);
    if (0 < this_picture) {
        car_m = car_in_place((this_picture - 1) - (int)cars_finished);
        driver_4 = (int)cars[car_m].driver;
        the_name = last_name(driver_name(driver_4));
        team_l = (int)cars[car_m].team;
        number_3 = (int)cars[car_m].position;
        b = 100;
        draw_picture((int)cars_finished + number_3, 0x1e, b, 0x21, 0x21, scratch_buffer);
        n = draw_aligned_text(the_name, 0x43, b, 0xdc, 0, 0);
        text_colour = 0xb;
        n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14, 0x43, b + 0x20, 0);
        text_colour = 0xdc;
        if (cars[focus_car].lap < cars[car_m].lap) {
            sprintf(this_text, load_text(0x12e0), (unsigned int)cars[car_m].lap - (unsigned int)cars[focus_car].lap);
        }
        else {
            gap_text((int)focus_car, car_m, this_text, 1);
        }
        n = draw_text(this_text, n + 10, b + 0x20, 0);
        text_colour = 0xb;
        n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
        text_colour = 0xdc;
        number_6 = car_number(car_m);
        draw_number(number_6, n, b + 0x20, 0);
        draw_picture(teams[team_l].livery, 0x43, b + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (0 < own_place_4) {
        car_m = car_order[own_place_4 - 1];
        driver_4 = (int)cars[car_m].driver;
        the_name = last_name(driver_name(driver_4));
        team_l = (int)cars[car_m].team;
        number_3 = own_place_4 - 1;
        b = 100;
        draw_picture(number_3, 0x140, b, 0x21, 0x21, scratch_buffer);
        n = draw_aligned_text(the_name, 0x165, b, 0xdc, 0, 0);
        text_colour = 0xb;
        n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14, 0x165, b + 0x20, 0);
        text_colour = 0xdc;
        time_ahead_8 = race_time[own_place_4];
        behind_8 = race_time[own_place_4 - 1];
        if (cars[focus_car].lap < cars[car_m].lap) {
            sprintf(this_text, load_text(0x12e0), (unsigned int)cars[car_m].lap - (unsigned int)cars[focus_car].lap);
        }
        else {
            if (time_ahead_8 > behind_8) {
                behind_8 = time_ahead_8 - behind_8;
            }
            else {
                behind_8 = behind_8 - time_ahead_8;
            }
            the_quotient = behind_8 / 360000;
            swap_9 = the_quotient;
            behind_8 = behind_8 - the_quotient * 360000;
            the_quotient = behind_8 / 6000;
            hours = the_quotient;
            behind_8 = behind_8 - the_quotient * 6000;
            the_quotient = behind_8 / 100;
            seconds_3 = the_quotient;
            behind_8 = behind_8 - the_quotient * 100;
            the_shown_fraction = behind_8;
            sprintf(this_text, "%d:%.2d:%.2d", hours, seconds_3, the_shown_fraction);
        }
        n = draw_text(this_text, n + 10, b + 0x20, 0);
        text_colour = 0xb;
        n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
        text_colour = 0xdc;
        number_6 = car_number(car_m);
        draw_number(number_6, n, b + 0x20, 0);
        draw_picture(teams[team_l].livery, 0x165, b + 0x30, 0x80, 0x1e, graphics_buffer);
    }
    if (this_picture < 0x19) {
        car_m = car_in_place((this_picture + 1) - (int)cars_finished);
        if (car_incident[car_m] == 0) {
            driver_4 = (int)cars[car_m].driver;
            the_name = last_name(driver_name(driver_4));
            team_l = (int)cars[car_m].team;
            number_3 = (int)cars[car_m].position;
            b = 300;
            draw_picture((int)cars_finished + number_3, 0x1e, b, 0x21, 0x21, scratch_buffer);
            n = draw_aligned_text(the_name, 0x43, b, 0xdc, 0, 0);
            text_colour = 0xb;
            n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14, 0x43, b + 0x20, 0);
            text_colour = 0xdc;
            if (cars[car_m].lap < cars[focus_car].lap) {
                sprintf(this_text, load_text(0x12e0), (unsigned int)cars[focus_car].lap - (unsigned int)cars[car_m].lap);
            }
            else {
                gap_text((int)focus_car, car_m, this_text, 1);
            }
            n = draw_text(this_text, n + 10, b + 0x20, 0);
            text_colour = 0xb;
            n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
            text_colour = 0xdc;
            number_6 = car_number(car_m);
            draw_number(number_6, n, b + 0x20, 0);
            draw_picture(teams[team_l].livery, 0x43, b + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
    if (own_place_4 < 0x19) {
        car_m = car_order[own_place_4 + 1];
        if (car_incident[car_m] == 0) {
            driver_4 = (int)cars[car_m].driver;
            the_name = last_name(driver_name(driver_4));
            team_l = (int)cars[car_m].team;
            number_3 = own_place_4 + 1;
            b = 300;
            draw_picture(number_3, 0x140, b, 0x21, 0x21, scratch_buffer);
            n = draw_aligned_text(the_name, 0x165, b, 0xdc, 0, 0);
            text_colour = 0xb;
            n = draw_text(&team_names + (unsigned int)teams[team_l].name * 0x14, 0x165, b + 0x20, 0);
            text_colour = 0xdc;
            time_ahead_8 = race_time[own_place_4];
            behind_8 = race_time[own_place_4 + 1];
            if (cars[car_m].lap < cars[focus_car].lap) {
                sprintf(this_text, load_text(0x12e0), (unsigned int)cars[focus_car].lap - (unsigned int)cars[car_m].lap);
            }
            else {
                if (time_ahead_8 > behind_8) {
                    behind_8 = time_ahead_8 - behind_8;
                }
                else {
                    behind_8 = behind_8 - time_ahead_8;
                }
                the_quotient = behind_8 / 360000;
                swap_9 = the_quotient;
                behind_8 = behind_8 - the_quotient * 360000;
                the_quotient = behind_8 / 6000;
                hours = the_quotient;
                behind_8 = behind_8 - the_quotient * 6000;
                the_quotient = behind_8 / 100;
                seconds_3 = the_quotient;
                behind_8 = behind_8 - the_quotient * 100;
                the_shown_fraction = behind_8;
                sprintf(this_text, "%d:%.2d:%.2d", hours, seconds_3, the_shown_fraction);
            }
            n = draw_text(this_text, n + 10, b + 0x20, 0);
            text_colour = 0xb;
            n = draw_text(load_text(0x233e), n + 0x11, b + 0x20, 0);
            text_colour = 0xdc;
            number_6 = car_number(car_m);
            draw_number(number_6, n, b + 0x20, 0);
            draw_picture(teams[team_l].livery, 0x165, b + 0x30, 0x80, 0x1e, graphics_buffer);
        }
    }
}
