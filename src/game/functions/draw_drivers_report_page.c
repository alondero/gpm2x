/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004680a0.

#include "text.h"
#include "track.h"
#include "chassis.h"
#include "driver.h"

extern short page_context;
extern char weather_now;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char cheats_on;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int scratch_buffer;
extern int draw_text();
extern int draw_line();
extern int text_width();
extern int draw_bevel();
extern int driver_name();
extern int draw_picture();
extern int draw_page_background();
extern int load_helmet();
extern int find_driver();
extern int draw_page_title();
extern int driver_can_report();
extern int is_setup_known();
extern int ideal_suspension();
extern int brake_balance_error();
extern int chassis_is_too_heavy();
extern int top_gear_is_wrong();
extern int gear_ratio_error();
extern int tyre_pressure_error();
extern int centre_of_gravity_error();
extern int wing_angle_for_weather();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strcpy();

void draw_drivers_report_page(void)
{
    int quickness_2;
    int q;
    char text_9[200];
    int this_text;
    struct chassis *this_car_chassis;
    int the_unread[4];
    int the_driver;
    int count_2;
    int unread_i;
    int opinion;
    int a;
    int the_bottom;
    int wing_angle_9;
    int count_3;
    int d;
    char the_below_ideal[4][40];
    int this_suspension;
    int other_driver_k;
    char the_above_ideal[4][40];
    int unread_6[4];
    int unread_9;
    int count_8;

    q = 0xaa;
    unread_9 = 0x190;
    the_bottom = 0x84;
    unread_i = 0x10;
    a = the_bottom;
    this_car_chassis = &chassis[page_choice_1][page_choice_2];
    draw_page_background(0x5b);
    draw_page_title();
    if (page_context == 7) {
        the_driver = find_driver(page_choice_1, page_choice_2) - 1;
        if (the_driver != -1) {
            load_helmet(the_driver);
            draw_picture(0, 0x21f, 0x20, 0x40, 0x40, scratch_buffer);
            text_colour = 0xb;
            draw_text(driver_name(the_driver), 0x212 - text_width(driver_name(the_driver), 0), 0x2d, 0);
        }
        else {
            draw_text(load_text(0x19e8), 0x212 - text_width(load_text(0x19e8), 0), 0x2d, 0);
        }
    }
    text_colour = 0xb;
    draw_text(load_text(0x3b2c), 0x1e, 0x4a, 4);
    text_colour = 0xdc;
    for (d = 0; d < 6; d++) {
        strcpy((int)text_9, load_text(0x3ab6));
        switch (d) {
        case 0:
            opinion = 0;
            wing_angle_9 = wing_angle_for_weather();
            if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                if (this_car_chassis->front_wing < wing_angle_9) {
                    strcpy((int)text_9, load_text(0x2427));
                    opinion = 1;
                }
                else {
                    if (this_car_chassis->front_wing > wing_angle_9) {
                        strcpy((int)text_9, load_text(0x23ba));
                        opinion = 1;
                    }
                }
            }
            else {
                if (this_car_chassis->front_wing == wing_angle_9) {
                }
                else {
                    if (this_car_chassis->front_wing >= wing_angle_9 - 5 && this_car_chassis->front_wing <= wing_angle_9 + 5) {
                        strcpy((int)text_9, load_text(0x3b94));
                        opinion = 2;
                    }
                    else {
                        if (this_car_chassis->front_wing < wing_angle_9 - 5) {
                            strcpy((int)text_9, load_text(0x2427));
                            opinion = 1;
                        }
                        else {
                            if (this_car_chassis->front_wing > wing_angle_9 + 5) {
                                strcpy((int)text_9, load_text(0x23ba));
                                opinion = 1;
                            }
                        }
                    }
                }
            }
            wing_angle_9 = wing_reference_angle();
            if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                if (this_car_chassis->rear_wing < wing_angle_9) {
                    strcpy((int)text_9, load_text(0x2426));
                    opinion = 1;
                }
                else {
                    if (this_car_chassis->rear_wing > wing_angle_9) {
                        strcpy((int)text_9, load_text(0x23bb));
                        opinion = 1;
                    }
                }
            }
            else {
                if (this_car_chassis->rear_wing == wing_angle_9) {
                }
                else {
                    if (this_car_chassis->rear_wing >= wing_angle_9 - 5 && this_car_chassis->rear_wing <= wing_angle_9 + 5 && opinion != 1) {
                        strcpy((int)text_9, load_text(0x3b94));
                        opinion = 2;
                    }
                    else {
                        if (this_car_chassis->rear_wing < wing_angle_9 - 5) {
                            strcpy((int)text_9, load_text(0x2426));
                            opinion = 1;
                        }
                        else {
                            if (this_car_chassis->rear_wing > wing_angle_9 + 5) {
                                strcpy((int)text_9, load_text(0x23bb));
                                opinion = 1;
                            }
                        }
                    }
                }
            }
            if (opinion != 0 && weather_now >= 2) {
                strcat((int)text_9, load_text(0x3b69));
            }
            break;
        case 1:
            if (top_gear_is_wrong(page_choice_1, page_choice_2) > 0) {
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    switch (gear_ratio_error(page_choice_1, page_choice_2)) {
                    case 1:
                        strcpy((int)text_9, load_text(0x3b5a));
                        break;
                    case 2:
                        strcpy((int)text_9, load_text(0x3b59));
                        break;
                    case 3:
                        strcpy((int)text_9, load_text(0x3b5b));
                        break;
                    default:
                        strcpy((int)text_9, load_text(0x242e));
                        break;
                    }
                }
                else {
                    strcpy((int)text_9, load_text(0x242e));
                }
            }
            break;
        case 2:
            if (chassis_is_too_heavy(page_choice_1, page_choice_2) == 1) {
                strcpy((int)text_9, load_text(0x23b5));
            }
            else {
                switch (centre_of_gravity_error(page_choice_1, page_choice_2)) {
                case 1:
                    if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                        strcpy((int)text_9, load_text(0x23b8));
                    }
                    else {
                        strcpy((int)text_9, load_text(0x3b8b));
                    }
                    break;
                case 2:
                    if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                        strcpy((int)text_9, load_text(0x23b9));
                    }
                    else {
                        strcpy((int)text_9, load_text(0x3b8b));
                    }
                    break;
                }
            }
            break;
        case 3:
            switch (brake_balance_error(page_choice_1, page_choice_2)) {
            case 1:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    strcpy((int)text_9, load_text(0x23b6));
                }
                else {
                    strcpy((int)text_9, load_text(0x3b8c));
                }
                break;
            case 2:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    strcpy((int)text_9, load_text(0x23b7));
                }
                else {
                    strcpy((int)text_9, load_text(0x3b8c));
                }
                break;
            }
            break;
        case 4:
            count_8 = tyre_pressure_error(page_choice_1, page_choice_2);
            switch (count_8) {
            case 1:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    strcpy((int)text_9, load_text(0x2435));
                }
                else {
                    strcpy((int)text_9, load_text(0x3b8d));
                }
                break;
            case 2:
                if (driver_can_report(page_choice_1, page_choice_2) != 0) {
                    strcpy((int)text_9, load_text(0x2434));
                }
                else {
                    strcpy((int)text_9, load_text(0x3b8d));
                }
                break;
            }
            if ((count_8 == 1 || count_8 == 2) && weather_now >= 2) {
                strcat((int)text_9, load_text(0x3b69));
            }
            break;
        case 5:
            count_8 = 0;
            other_driver_k = find_driver(page_choice_1, page_choice_2) - 1;
            if (other_driver_k != -1) {
                quickness_2 = drivers[other_driver_k].quickness;
                for (the_driver = 0; the_driver < 4; the_driver++) {
                    if (this_car_chassis->suspension[the_driver] != ideal_suspension(current_track.suspension, quickness_2, the_driver)) {
                        count_8++;
                    }
                }
            }
            if (other_driver_k == -1) {
                strcpy((int)text_9, load_text(0x3acd));
            }
            else {
                if (count_8 != 0) {
                    count_2 = 0;
                    count_3 = 0;
                    sprintf((int)text_9, load_text(0x3ac1));
                    wing_angle_9 = 0;
                    for (the_driver = 0; the_driver < 4; the_driver++) {
                        this_suspension = ideal_suspension(current_track.suspension, quickness_2, the_driver);
                        if (this_car_chassis->suspension[the_driver] > this_suspension) {
                            strcpy((int)the_above_ideal[count_3], load_text(the_driver + 0x3ac4));
                            the_unread[count_3] = the_driver;
                            count_3++;
                        }
                        else {
                            if (this_car_chassis->suspension[the_driver] < this_suspension) {
                                strcpy((int)the_below_ideal[count_2], load_text(the_driver + 0x3ac4));
                                unread_6[count_2] = the_driver;
                                count_2++;
                            }
                        }
                    }
                    if (count_3 != 0) {
                        sprintf((int)text_9, load_text(count_3 + 0x3ba0), (int)the_above_ideal[0], (int)the_above_ideal[1], (int)the_above_ideal[2], (int)the_above_ideal[3]);
                        strcat((int)text_9, "~");
                    }
                    else {
                        text_9[0] = 0;
                    }
                    if (count_2 != 0) {
                        sprintf(strchr((int)text_9, 0), load_text(count_2 + 0x3b9c), (int)the_below_ideal[0], (int)the_below_ideal[1], (int)the_below_ideal[2], (int)the_below_ideal[3]);
                        if (count_3 == 0) {
                            strcat((int)text_9, "~");
                        }
                    }
                    if (weather_now >= 2) {
                        strcat((int)text_9, load_text(0x3b69));
                    }
                }
            }
            break;
        }
        if (cheats_on == 0 && is_setup_known(page_choice_1, page_choice_2, d) == 0) {
            strcpy((int)text_9, load_text(0x3b92));
        }
        a = the_bottom;
        text_colour = 0xdc;
        draw_text(load_text(d + 0x3aad), 0x23, a, 0);
        text_colour = 0xb;
        draw_text((int)text_9, q, a, 0);
        this_text = (int)text_9;
        while ((this_text = strchr(this_text, 0x7e)) != 0) {
            the_bottom += 0x10;
            this_text++;
        }
        the_bottom += 0x14;
        draw_bevel(0x19, a - 5, 0x262, the_bottom - 5, 0xa, 0xa, 0);
        draw_line(q - 5, a - 5, q - 5, the_bottom - 5, 0xa);
    }
}
