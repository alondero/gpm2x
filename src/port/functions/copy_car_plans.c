/* Replaces src/game/functions/copy_car_plans.c.
 *
 * Changed: copies the name of the set-up with copy_setup_name (src/port/setup_names.c). In a game that the original saved, a
 * name can run on into that of the next car; copied over itself like that it had no end, and the game crashed.
 */
#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "network_state.h"
#include "text.h"
#include "team.h"
#include "../setup_names.h"
#include "chassis.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern unsigned char session_type;
extern unsigned int page_choice_1;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags);
int chassis_parts_score(int team, int seat);
int send_car_setup(unsigned int target, unsigned int team, unsigned int seat);
int clear_car_report(int team, int seat);
int setup_change_work(int part, int other_part);
int mechanics_have_work(int team, int work);
unsigned int car_is_running(int car);
int sprintf();
int strcpy();

unsigned int copy_car_plans(int team, int seat, int other_team, int other_seat)
{
    struct chassis *car_chassis;
    int ret_2;
    char text_9[200];
    int this_loop;
    int work;

    ret_2 = 1;
    car_chassis = &chassis[team][seat];
    if ((session_type != 0) && (car_is_running(other_team * 3 + other_seat) != 0)) {
        if (other_seat == 2) {
            show_message_box(main_window, load_text(0x3baf), load_title(0x1af8), 0);
        }
        else {
            sprintf(text_9, load_text(0x3bae), other_seat + 1);
            show_message_box(main_window, text_9, load_title(0x1af8), 0);
        }
        return 0;
    }
    work = setup_change_work((int)(chassis[other_team][other_seat].part), car_chassis);
    if (mechanics_have_work(page_choice_1, work) == 0) {
        show_message_box(main_window, load_text(0x3b95), load_title(0x1af8), 0);
        return 0;
    }
    else {
        chassis[other_team][other_seat].gears = car_chassis->gears;
        chassis[other_team][other_seat].front_wing = car_chassis->front_wing;
        chassis[other_team][other_seat].rear_wing = car_chassis->rear_wing;
        chassis[other_team][other_seat].tyre_pressure = car_chassis->tyre_pressure;
        chassis[other_team][other_seat].brake_balance = car_chassis->brake_balance;
        for (this_loop = 0; this_loop < 7; this_loop = this_loop + 1) {
            chassis[other_team][other_seat].gear_ratio[this_loop] =
                car_chassis->gear_ratio[this_loop];
        }
        for (this_loop = 0; this_loop < 4; this_loop = this_loop + 1) {
            *((unsigned char *)((int)chassis[other_team][other_seat].suspension) + this_loop) = car_chassis->suspension[this_loop];
        }
        chassis[other_team][other_seat].suspension_error = car_chassis->suspension_error;
        chassis[other_team][other_seat].centre_of_gravity = car_chassis->centre_of_gravity;
        chassis[other_team][other_seat].ballast = car_chassis->ballast;
        chassis[other_team][other_seat].weight = chassis_parts_score(other_team, other_seat);
        if (other_team == team) {
            copy_setup_name(other_team, seat, other_seat);
        }
        clear_car_report(other_team, other_seat);
        if (network.mode != 0) {
            send_car_setup(TO_OTHERS, other_team, other_seat);
        }
    }
    return 1;
}
