/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00482880.

#include "control.h"
#include "car.h"

extern int page_draw;
extern char race_button_pictures[];
extern unsigned char race_speed;
extern short teams_to_run_count;
extern unsigned char session_type;
extern short teams_run;
extern short race_view_on;
extern short cars_finished;
extern unsigned char picking_car_on_track;
extern unsigned short race_flags;
extern short focus_car;
extern char slider_pictures[];
extern char draw_race_page[];
extern char text_colour;
extern char ui_mode;
extern int draw_number();
extern int draw_text();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_shadowed_picture();
extern int show_area();
extern int draw_control();
extern int find_control();
extern int restore_control_area();
extern int draw_bar();
extern int restore_area();
extern int car_is_running();
extern int draw_session_progress();
extern int car_number();
extern int sprintf();

void draw_race_panel(int mask, int now)
{
    int y;
    int flag;
    int maximum_7;
    int stop_index;
    int this_control;
    int x;
    char this_text[200];

    flag = 0;
    if (focus_car >= 0 && car_is_running(focus_car) != 0) {
        flag = 1;
    }
    if (race_view_on == 0 || ui_mode != 0xb || page_draw != (int)draw_race_page) {
    }
    else {
        text_colour = 0xb;
        if ((mask & 2) != 0) {
            this_control = find_control(6);
            if (this_control != -1 && focus_car != -1) {
                y = page_controls[this_control].top + 7;
                x = page_controls[this_control].left;
                restore_area(x, y, 0x91, 0x10);
                stop_index = draw_text(driver_name(cars[focus_car].driver), x + 4, y + 2, 0);
                stop_index = draw_text(" ", stop_index, y + 2, 0);
                text_colour = 0xdc;
                draw_number(car_number(focus_car), stop_index, y + 2, 0);
                text_colour = 0xb;
                if ((race_flags & 0x10) != 0) {
                    if (cars[focus_car].seat == 0) {
                        draw_bevel(page_controls[this_control].right - 0x16, y + 3, page_controls[this_control].right - 0xc, y + 0xd, 0xe0, 0xe0, 0);
                    }
                    else {
                        if (cars[focus_car].seat == 1) {
                            draw_bevel(page_controls[this_control].right - 0x16, y + 3, page_controls[this_control].right - 0xc, y + 0xd, 0xdc, 0xdc, 0);
                        }
                        else {
                            draw_bevel(page_controls[this_control].right - 0x16, y + 3, page_controls[this_control].right - 0xc, y + 0xd, 0xb, 0xb, 0);
                        }
                    }
                }
                if (now != 0) {
                    show_area(x, y, 0xb1, 0x13);
                }
            }
        }
        if ((mask & 1) != 0) {
            this_control = find_control(0x26);
            if (this_control != -1 && focus_car != -1) {
                y = page_controls[this_control].top;
                x = page_controls[this_control].left - 4;
                restore_area(x, y, 0xb4, 0x1c);
                if (flag != 0) {
                    draw_picture(0, cars[focus_car].pace + page_controls[this_control].left, y + 4, 5, 0x15, (int)slider_pictures);
                    draw_picture(0, cars[focus_car].fuel_mix + page_controls[this_control + 1].left, y + 4, 5, 0x15, (int)slider_pictures);
                    draw_picture(0, cars[focus_car].tyre_use + page_controls[this_control + 2].left, y + 4, 5, 0x15, (int)slider_pictures);
                }
                if (now != 0) {
                    show_area(x, y, 0xb4, 0x1c);
                }
            }
        }
        if ((mask & 0x20) != 0) {
            this_control = find_control(7);
            if (this_control != -1) {
                restore_area(page_controls[this_control].left, page_controls[this_control].top + 1, 0x3a, 0x1a);
                draw_picture(0, page_controls[this_control].left + race_speed - 5, page_controls[this_control].top + 5, 5, 0x15, (int)slider_pictures);
                if (now != 0) {
                    show_area(page_controls[this_control].left, page_controls[this_control].top + 1, 0x3a, 0x1a);
                }
            }
        }
        if ((mask & 0x80) != 0) {
            this_control = find_control(0x37);
            if (this_control != -1) {
                x = 0x1a6;
                y = 0x195;
                for (stop_index = 0; stop_index < 4; stop_index++) {
                    if (focus_car == -1 || cars[focus_car].pit_lap[stop_index] == 0xff || flag == 0) {
                        restore_control_area(this_control + stop_index, 0);
                    }
                    else {
                        draw_control(this_control + stop_index, 4);
                    }
                }
                if (now != 0) {
                    show_area(x, y, 0xa0, 0x14);
                }
            }
        }
        if ((mask & 4) != 0) {
            this_control = find_control(0x26);
            if (this_control != -1 && focus_car != -1) {
                x = page_controls[this_control].left;
                y = page_controls[this_control].top - 0x16;
                maximum_7 = cars[focus_car].lap_target > 1 ? cars[focus_car].lap_target : 1;
                stop_index = cars[focus_car].lap < maximum_7 ? cars[focus_car].lap : maximum_7;
                sprintf((int)this_text, "%d/%d", stop_index, cars[focus_car].lap_target);
                restore_area(x, y, 0x3c, 0x11);
                if (flag != 0) {
                    draw_bar(x + 0x19, y, 0x1c, 0x11, stop_index, maximum_7, 0x1c);
                    draw_text((int)this_text, x + 0x35 - text_width((int)this_text, 0), y + 3, 0);
                }
                if (now != 0) {
                    show_area(x, y, 0x3c, 0x1e);
                }
            }
        }
        if ((mask & 0x10) != 0) {
            this_control = find_control(0x27);
            if (this_control != -1 && focus_car != -1) {
                x = page_controls[this_control].left;
                y = page_controls[this_control].top - 0x16;
                if (cars[focus_car].fuel_laps > cars[focus_car].fuel_capacity) {
                    cars[focus_car].fuel_laps = cars[focus_car].fuel_capacity;
                }
                stop_index = (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) > 0 ? (cars[focus_car].fuel_laps < 0x64 ? cars[focus_car].fuel_laps : 0x64) : 0;
                restore_area(x, y, 0x3c, 0x11);
                if (flag != 0) {
                    draw_bar(x + 0x16, y, 0x1f, 0x11, stop_index, cars[focus_car].fuel_capacity, 0x1c);
                    sprintf((int)this_text, "%d", stop_index);
                    draw_text((int)this_text, x + 0x35 - text_width((int)this_text, 0), y + 3, 0);
                }
                if (now != 0) {
                    show_area(x, y, 0x3c, 0x1e);
                }
            }
        }
        if ((mask & 8) != 0) {
            this_control = find_control(0x28);
            if (this_control != -1 && focus_car != -1) {
                x = page_controls[this_control].left;
                y = page_controls[this_control].top - 0x16;
                stop_index = cars[focus_car].tyres[cars[focus_car].tyre_set].condition;
                stop_index = stop_index < 0x64 ? stop_index : 0x64;
                sprintf((int)this_text, "%d%%", stop_index);
                restore_area(x, y, 0x3c, 0x11);
                if (flag != 0) {
                    draw_bar(x + 0x14, y, 0x21, 0x11, stop_index, 0x64, 0x1c);
                    draw_text((int)this_text, x + 0x35 - text_width((int)this_text, 0), y + 3, 0);
                }
                if (now != 0) {
                    show_area(x, y, 0x3c, 0x1e);
                }
            }
        }
        if ((mask & 0x40) != 0) {
            y = 0x192;
            restore_area(2, y, 0x14, 0x14);
            draw_shadowed_picture(0x27 - picking_car_on_track, 0, y, 0x1e, 0x1c, (int)race_button_pictures);
            if (focus_car >= 0) {
                if (cars[focus_car].state == CAR_NOT_IN_SESSION || cars[focus_car].state == CAR_OUT) {
                    draw_text("R", 8, y + 6, 0);
                }
                else {
                    if (session_type < 4 || (race_flags & 8) != 0) {
                        draw_text("--", 8, y + 6, 0);
                    }
                    else {
                        if (cars[focus_car].state == CAR_FINISHED) {
                            draw_text("F", 8, y + 6, 0);
                        }
                        else {
                            if (cars[focus_car].state == CAR_IN_PIT_LANE || cars[focus_car].state == CAR_IN_PIT || cars[focus_car].state == CAR_IN_PITS_UNUSED) {
                                draw_text("P", 8, y + 6, 0);
                            }
                            else {
                                stop_index = cars[focus_car].position + cars_finished;
                                if (stop_index < 9) {
                                    draw_number(stop_index + 1, 8, y + 6, 0);
                                }
                                else {
                                    draw_number(stop_index + 1, 6, y + 6, 0);
                                }
                            }
                        }
                    }
                }
            }
            if (now != 0) {
                show_area(0, y, 0x20, 0x20);
            }
        }
        if ((*(int *)((char *)&mask + 1) & 2) != 0) {
            draw_session_progress(teams_run, teams_to_run_count, now);
        }
    }
}
