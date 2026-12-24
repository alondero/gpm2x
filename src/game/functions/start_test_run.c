/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fbcc0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf
#include "text.h"
#include "control.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char * component_names[];
extern int current_window;
extern int control_count;
extern int window_handle;
extern int app_instance;
extern int main_window;
extern char title_buffer[];
extern short player_team;
extern char text_buffer[];
extern char page_text;
extern short cars_on_track;
extern short race_view_on;
extern short ticks_between_cars;
extern int test_seat;
extern int testing_car;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int draw_control(int control, unsigned int flags);
int work_out_performance(int for_race);
int book_payment(unsigned int team, int item, int amount);
int start_race_clock(void);
int send_car_out(unsigned int seat, int team);
int start_car_on_track(unsigned int seat, int team);
int store_window(int window, unsigned int handle);
HCURSOR set_cursor(LPCSTR cursor_id);
int put_car_before_line(int car, short distance);
unsigned int part_can_fail(unsigned int team, unsigned int seat, int component);
int copy_performance_to_cars(void);
int atoi();
int sprintf();

void start_test_run(void)
{
    int best_index_8;
    int this_durability;
    int the_best;
    int the_team;
    int e;
    char this_text[200];

    the_team = (int)player_team;
    the_best = 0x65;
    this_durability = atoi(&page_text + 0x1c2);
    for (e = 0; e < 0x13; e = e + 1) {
        if (part_can_fail((int)player_team, test_seat, e) != 0) {
            if (chassis[player_team][test_seat].condition[e] < the_best) {
                best_index_8 = e;
                the_best = chassis[player_team][test_seat].condition[e];
            }
        }
    }
    if (this_durability > 100) {
        show_message(main_window, load_text(0x2734), load_title(0x68), 0);
        this_durability = 100;
    }
    else {
        if (this_durability < 3) {
            show_message(main_window, load_text(0x2746), load_title(0x68), 0);
            this_durability = 3;
        }
        else {
            if (the_best == 0) {
                sprintf(this_text, load_text(0x2736), component_names[best_index_8]);
                show_message(main_window, this_text, load_title(0x68), 0);
                return;
            }
            else {
                if (this_durability > the_best) {
                    sprintf(this_text, load_text(0x2735), component_names[best_index_8], this_durability,
                        the_best);
                    show_message(main_window, this_text, load_title(0x68), 0);
                    this_durability = the_best;
                }
            }
        }
    }
    sprintf(&page_text + 0x1c2, "%d", this_durability);
    draw_control(9, 0);
    set_cursor(0x7f02);
    for (e = 0; control_count > e; e = e + 1) {
        page_controls[e].flags = page_controls[e].flags | 3;
    }
    work_out_performance(1);
    if ((teams[the_team].chassis_test_laps < 300) &&
        (chassis[player_team][test_seat].season_built ==
        teams[player_team].newest_chassis)) {
        teams[the_team].chassis_test_laps =
            (short)(teams[the_team].chassis_test_laps + this_durability);
    }
    if (teams[the_team].engine_test_laps < 100) {
        teams[the_team].engine_test_laps =
            (short)(teams[the_team].engine_test_laps + this_durability);
    }
    teams[the_team].test_laps = (unsigned char)this_durability;
    book_payment(the_team, 0x15, this_durability * 2000);
    for (e = 0; e < 0x27; e = e + 1) {
        cars[e].status = STATUS_NOT_RUNNING;
    }
    store_window(current_window, window_handle);
    race_view_on = 0;
    cars[testing_car].tyre_set = 0;
    cars[testing_car].lap = 0;
    cars[testing_car].laps_since_pit = 0xffff;
    cars[testing_car].pit_wish = 0;
    cars[testing_car].status = STATUS_ENTERED;
    cars[testing_car].braking = 1;
    cars[testing_car].fuel_laps = 5;
    cars[testing_car].pit_lap[0] = 3;
    cars[testing_car].tyres[0].condition = 0x5a;
    cars[testing_car].tyres[0].laps = 3;
    copy_performance_to_cars();
    cars_on_track = 0;
    ticks_between_cars = 0;
    send_car_out(test_seat, (int)player_team);
    start_car_on_track(test_seat, (int)player_team);
    put_car_before_line(testing_car, 0x14);
    start_race_clock();
}
