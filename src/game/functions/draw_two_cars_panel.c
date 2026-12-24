/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052c5d0.

#include "text.h"
#include "lap.h"
#include "control.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern char draw_two_cars_page[];
extern short focus_car;
extern short cars_finished;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short shown_cars[];
extern short two_cars_view_on;
extern short two_cars_first_place;
extern short two_cars_row_cars[];
extern char slider_pictures[];
extern int page_draw;
extern char team_names[];
extern char text_buffer[];
extern char text_colour;
extern char ui_mode;
extern int app_instance;
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_picture();
extern int show_area();
extern int find_control();
extern int draw_bar();
extern int restore_area();
extern int car_in_place();
extern int car_is_running();
extern int last_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_two_cars_panel(int mask, int now)
{
    int the_hours_behind;
    int flag;
    int this_car;
    int list_place_3;
    int j;
    int gap_minutes_5;
    int this_other_car;
    char the_text[12];
    int y;
    int i;
    int number;
    int top_6;
    struct lap_time lap_time;
    int other_car;
    int the_fraction_behind;
    struct lap_time lap_time_5;
    int driver_4;
    char this_text[52];
    int x_c[5] = {0xf, 0x23, 0x69, 0xa2, 0xd8};
    int seconds_behind;

    flag = 1;
    if (two_cars_view_on == 0) {
    }
    else {
        if (ui_mode != 0xb || page_draw != (int)draw_two_cars_page) {
        }
        else {
            for (j = 0; j < 2; j++) {
                this_car = shown_cars[j];
                if (this_car != -1) {
                    focus_car = this_car;
                    if (focus_car >= 0 && car_is_running(focus_car) != 0) {
                        flag = 1;
                    }
                    else {
                        flag = 0;
                    }
                    if ((mask & 1) != 0) {
                        number = find_control(0x3c);
                        y = 0x148;
                        i = (j == 0 ? 0xfc : 0x1c2) - 1;
                        restore_area(i - 2, y, 0xb4, 0x19);
                        top_6 = page_controls[number].bottom - page_controls[number].top;
                        if (flag != 0) {
                            draw_picture(0, cars[this_car].pace + i, y, 5, 0x15, (int)slider_pictures);
                            draw_picture(0, cars[this_car].fuel_mix + i + 0x3c, y, 5, 0x15, (int)slider_pictures);
                            draw_picture(0, cars[this_car].tyre_use + i + 0x78, y, 5, 0x15, (int)slider_pictures);
                        }
                        if (now != 0) {
                            show_area(i - 2, y, 0xb4, 0x19);
                        }
                    }
                    y = 0x130;
                    if (j == 0) {
                        i = 0xfc;
                    }
                    else {
                        i = 0x1c2;
                    }
                    text_colour = 0xb;
                    if ((mask & 4) != 0) {
                        driver_4 = cars[focus_car].lap_target > 1 ? cars[focus_car].lap_target : 1;
                        number = cars[focus_car].lap < driver_4 ? cars[focus_car].lap : driver_4;
                        sprintf((int)this_text, "%d/%d", number, cars[focus_car].lap_target);
                        restore_area(i, y, 0x35, 0x11);
                        if (flag != 0) {
                            draw_bar(i + 0x15, y, 0x20, 0x11, number, cars[focus_car].lap_target, 0x1c);
                            draw_text((int)this_text, i + 0x32 - text_width((int)this_text, 0), y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(i, y, 0x35, 0x12);
                        }
                    }
                    i += 0x3c;
                    if ((mask & 0x10) != 0) {
                        if (cars[focus_car].fuel_laps > cars[focus_car].fuel_capacity) {
                            cars[focus_car].fuel_laps = cars[focus_car].fuel_capacity;
                        }
                        number = (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) > 0 ? (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) : 0;
                        sprintf((int)this_text, "%d", number);
                        restore_area(i, y, 0x35, 0x11);
                        if (flag != 0) {
                            draw_bar(i + 0x16, y, 0x1d, 0x11, number, cars[focus_car].fuel_capacity, 0x1c);
                            draw_text((int)this_text, i + 0x32 - text_width((int)this_text, 0), y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(i, y, 0x35, 0x12);
                        }
                    }
                    i += 0x3c;
                    if ((mask & 8) != 0) {
                        number = cars[focus_car].tyres[cars[focus_car].tyre_set].condition;
                        number = number < 0x64 ? number : 0x64;
                        sprintf((int)this_text, "%d%%", number);
                        restore_area(i, y, 0x35, 0x11);
                        if (flag != 0) {
                            draw_bar(i + 0x13, y, 0x21, 0x11, number, 0x64, 0x1c);
                            draw_text((int)this_text, i + 0x32 - text_width((int)this_text, 0), y + 3, 0);
                        }
                        if (now != 0) {
                            show_area(i, y, 0x35, 0x12);
                        }
                    }
                    if ((mask & 0x40) != 0) {
                        y = 0x11d;
                        if (j == 0) {
                            i = 0x196;
                        }
                        else {
                            i = 0x257;
                        }
                        text_colour = 0xb;
                        restore_area(i - 2, y, 0x14, 0x10);
                        if (cars[focus_car].state == CAR_NOT_IN_SESSION || cars[focus_car].state == CAR_OUT) {
                            draw_text("R", i, y, 0);
                        }
                        else {
                            if (session_type < 4 || (race_flags & 8) != 0) {
                                draw_text("--", i, y, 0);
                            }
                            else {
                                if (cars[focus_car].state == CAR_FINISHED) {
                                    draw_text("F", i, y, 0);
                                }
                                else {
                                    if (cars[focus_car].state == CAR_IN_PIT_LANE || cars[focus_car].state == CAR_IN_PIT || cars[focus_car].state == CAR_IN_PITS_UNUSED) {
                                        draw_text("P", i, y, 0);
                                    }
                                    else {
                                        number = cars[focus_car].position + cars_finished;
                                        if (number < 9) {
                                            draw_number(number + 1, i + 2, y, 0);
                                        }
                                        else {
                                            draw_number(number + 1, i, y, 0);
                                        }
                                    }
                                }
                            }
                        }
                        if (now != 0) {
                            show_area(i - 2, y, 0x14, 0x14);
                        }
                    }
                }
            }
            if ((*(int *)((char *)&mask + 1) & 1) != 0) {
                text_colour = 0xdc;
                y = 0xf;
                for (number = 0; number < 5; number++) {
                    draw_text(load_text(number + 0x3ace), x_c[number], y, 0);
                }
                if (now != 0) {
                    show_area(x_c[0], y, 0xc8, 0x10);
                }
            }
            if ((mask & 2) != 0) {
                restore_area(0xb, 0x20, 0xe6, 0x190);
                number = two_cars_first_place;
                y = 0x1d;
                this_other_car = car_in_place(0);
                if (cars[this_other_car].lap != 0) {
                    lap_time = race_time_at_lap[this_other_car][cars[this_other_car].lap - 1];
                }
                else {
                    lap_time.fraction = 0;
                    lap_time.seconds = lap_time.fraction;
                    lap_time.minutes = lap_time.seconds;
                    lap_time.hours = lap_time.minutes;
                }
                list_place_3 = 0;
                for (; list_place_3 < 0x1a; list_place_3++, number++, y += 0xf) {
                    other_car = car_in_place(number);
                    if (cars[other_car].position != number || !((cars[other_car].status == session_type || cars[other_car].status == session_type + STATUS_DROPPED_OUT ? 1 : 0) != 0)) {
                        break;
                    }
                    driver_4 = cars[other_car].driver;
                    two_cars_row_cars[list_place_3] = other_car;
                    if (teams[drivers[driver_4].team].control == 1) {
                        text_colour = 0xdc;
                    }
                    else {
                        if (cars[other_car].state == CAR_OUT) {
                            text_colour = 0x64;
                        }
                        else {
                            text_colour = 0xb;
                        }
                    }
                    draw_text(last_name(driver_name(driver_4)), x_c[1], y, 0);
                    draw_text((int)(team_names + teams[cars[other_car].team].name * 0x14), x_c[2], y, 0);
                    sprintf((int)the_text, "%d", cars[other_car].lap);
                    if (cars[other_car].state == CAR_OUT) {
                        draw_text(load_text(0x1c00), x_c[0], y, 0);
                        draw_text(load_text(0x1c01), x_c[3], y, 0);
                    }
                    else {
                        draw_number(number + 1, x_c[0], y, 0);
                        if (cars[other_car].lap != 0) {
                            lap_time_5 = race_time_at_lap[other_car][cars[other_car].lap - 1];
                        }
                        else {
                            lap_time_5.fraction = 0;
                            lap_time_5.seconds = lap_time_5.fraction;
                            lap_time_5.minutes = lap_time_5.seconds;
                            lap_time_5.hours = lap_time_5.minutes;
                        }
                        if ((cars[other_car].laps_since_pit < 0 && cars[other_car].lap > 1) || cars[other_car].state == CAR_IN_GARAGE || cars[other_car].state == CAR_IN_PIT_LANE || cars[other_car].state == CAR_IN_PITS_UNUSED || cars[other_car].state == CAR_IN_PIT) {
                            strcpy((int)this_text, load_text(0x1c01));
                            strcpy((int)the_text, "P");
                        }
                        else {
                            if (cars[other_car].state == CAR_FINISHED) {
                                sprintf((int)this_text, "%.1d.%.2d:%.2d.%.3d", cars[other_car].race_hours, cars[other_car].race_minutes, cars[other_car].race_seconds, cars[other_car].race_fraction);
                            }
                            else {
                                if (number == 0) {
                                    sprintf((int)this_text, "%.1d:%.2d:%.2d.%.3d", lap_time.hours, lap_time.minutes, lap_time.seconds, lap_time.fraction);
                                }
                                else {
                                    if ((cars[this_other_car].lap) == cars[other_car].lap) {
                                        the_hours_behind = lap_time_5.hours - lap_time.hours;
                                        gap_minutes_5 = lap_time_5.minutes - lap_time.minutes;
                                        seconds_behind = lap_time_5.seconds - lap_time.seconds;
                                        the_fraction_behind = lap_time_5.fraction - lap_time.fraction;
                                        while (the_fraction_behind < 0) {
                                            seconds_behind--;
                                            the_fraction_behind += 0x3e8;
                                        }
                                        while (seconds_behind < 0) {
                                            gap_minutes_5--;
                                            seconds_behind += 0x3c;
                                        }
                                        while (gap_minutes_5 < 0) {
                                            gap_minutes_5 += 0x3c;
                                            the_hours_behind--;
                                        }
                                        while (the_hours_behind < 0) {
                                            the_hours_behind++;
                                        }
                                        if (gap_minutes_5 > 0x32) {
                                            strcpy((int)this_text, load_text(0x1c01));
                                            strcpy((int)the_text, "--");
                                        }
                                        else {
                                            draw_text("+", x_c[3] - 5, y, 0);
                                            sprintf((int)this_text, "%.2d:%.2d.%.3d", gap_minutes_5, seconds_behind, the_fraction_behind);
                                        }
                                    }
                                    else {
                                        sprintf((int)this_text, load_text(0x3adc), cars[this_other_car].lap - cars[other_car].lap);
                                    }
                                }
                            }
                        }
                        draw_text((int)this_text, x_c[3], y, 0);
                        draw_text((int)the_text, x_c[4] + 4, y, 0);
                    }
                }
                if (now != 0) {
                    show_area(0xb, 0x20, 0xe8, 0x190);
                }
            }
        }
    }
}
