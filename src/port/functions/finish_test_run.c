/* Replaces src/game/functions/finish_test_run.c.
 *
 * Changed: the name of the set-up is cut to the nine letters that a line of the test report has room for. A longer one ran on
 * into the lap time and the remarks.
 */
#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define rand rand_hidden
#define strcpy strcpy_hidden
#define strrchr strrchr_hidden
#include <windows.h>
#undef atoi
#undef rand
#undef strcpy
#undef strrchr
#include "window.h"
#include "control.h"
#include "result.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int testing_car;
extern int test_seat;
extern unsigned short race_flags;
extern unsigned char page_text;
extern short player_team;
extern int window_handle;
extern int control_count;
extern int current_window;
int setup_becomes_known(int team, int seat);
int stop_race_clock(void);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int part_can_be_changed(int team, int seat, int component);
int store_window(int window, unsigned int handle);
int show_test_report_page();
int set_cursor(int cursor_id);
int atoi();
int rand();
int strcpy();
int strrchr();
char *strncat(char *to, const char *from, unsigned int most);

void finish_test_run(int was_completed)
{
    int this_flag;
    int the_counter;
    char this_text[200];
    unsigned int training_area;
    struct test_run *test;
    struct test_remark *out_3;
    char *the_cache;
    int driver_a;
    struct run_time *this_rowptr;

    stop_race_clock();
    race_flags = race_flags | 0x20;
    for (the_counter = 0; the_counter < control_count; the_counter = the_counter + 1) {
        page_controls[the_counter].flags =
            page_controls[the_counter].flags & 0xfffffffc;
    }
    store_window(current_window, window_handle);
    stop_race_clock();
    test = &teams[(int)player_team].tests[teams[(int)player_team].test_count];
    test->remark_count = 0;
    out_3 = test->remarks;
    test->driver = cars[testing_car].driver;
    driver_a = test->driver;
    strcpy(this_text, (char *)(teams[(int)player_team].setup_name[test_seat]));
    test->setup_name[0] = 0;
    the_cache = strrchr(this_text, 0x5c);
    if (the_cache == (char *)0x0) {
        the_cache = strrchr(this_text, 0x3a);
        if (the_cache == (char *)0x0) {
            strncat(test->setup_name, this_text, sizeof(test->setup_name) - 1);
        }
    }
    if (the_cache != (char *)0x0) {
        strncat(test->setup_name, the_cache + 1, sizeof(test->setup_name) - 1);
    }
    the_cache = strrchr(test->setup_name, 0x2e);
    if (the_cache != (char *)0x0) {
        *the_cache = 0;
    }
    test->time.minutes = last_lap_times[testing_car].time[MINUTES];
    test->time.seconds = last_lap_times[testing_car].time[SECONDS];
    test->time.fraction = last_lap_times[testing_car].time[FRACTION];
    test->was_completed = was_completed;
    if (chassis[(int)player_team][test_seat].set_up_faults != 0) {
        out_3->text = 0x2723;
        out_3 = out_3 + 1;
    }
    if (was_completed != 0) {
        training_area = (unsigned int)teams[(int)player_team].training_area;
        teams[(int)player_team].training_result[training_area] =
            teams[(int)player_team].training_result[training_area] + 4;
        setup_becomes_known((int)player_team, drivers[driver_a].seat);
        switch(training_area) {
        case 1:
            if ((teams[(int)player_team].test_laps > 10) &&
                ((rand() * 3) / 0x7fff == 0)) {
                out_3->text = 0x3b40;
            }
            else {
                out_3->text = 0x3b41;
            }
            out_3 = out_3 + 1;
            break;
        case 2:
            if (((rand() * 10) / 0x7fff == 0) &&
                (0x1e < teams[(int)player_team].test_laps)) {
                if (drivers[driver_a].quickness < 4) {
                    drivers[driver_a].quickness++;
                }
                out_3->text = 0x3b42;
            }
            else {
                out_3->text = 0x3b43;
            }
            out_3 = out_3 + 1;
            break;
        case 3:
            if (((rand() * 10) / 0x7fff == 0) ||
                (teams[(int)player_team].training_result[3] != 0)) {
                out_3->text = 0x3b44;
            }
            else {
                out_3->text = 0x3b45;
            }
            out_3 = out_3 + 1;
            break;
        case 4:
            if ((rand() * 10) / 0x7fff == 0) {
                if (drivers[driver_a].stamina < 4) {
                    drivers[driver_a].stamina++;
                }
                out_3->text = 0x3b49;
            }
            else {
                out_3->text = 0x3b4a;
            }
            out_3 = out_3 + 1;
            break;
        case 5:
            if ((teams[(int)player_team].test_laps < 10) ||
                ((rand() * 2) / 0x7fff == 0)) {
                out_3->text = 0x3b4c;
            }
            else {
                out_3->text = 0x3b4b;
            }
            out_3 = out_3 + 1;
        default:
            break;
        }
    }
    for (the_counter = 0; the_counter < 0x13; the_counter = the_counter + 1) {
        if ((part_can_be_changed((int)player_team, test_seat, the_counter) != 0) &&
            (chassis[(int)player_team][test_seat].laps_used[the_counter] == 0)) {
            out_3->text = 0x2724;
            out_3->component = the_counter;
            out_3 = out_3 + 1;
            the_counter = 100;
            break;
        }
    }
    if ((drivers[driver_a].races != 0) &&
        (0x32 < atoi(&page_text + 0x1c2))) {
        out_3->text = 0x2725;
        out_3 = out_3 + 1;
    }
    this_flag = 0;
    if (0 < teams[(int)player_team].test_count) {
        this_flag = 1;
        for (the_counter = 0; the_counter < teams[(int)player_team].test_count;
            the_counter = the_counter + 1) {
            this_rowptr = &teams[player_team].tests[the_counter].time;
            if (time_is_faster(0, test->time.minutes, test->time.seconds, test->time.fraction, 0,
                this_rowptr->minutes, this_rowptr->seconds, this_rowptr->fraction) != 0) {
            }
            else {
                this_flag = 0;
            }
        }
    }
    if (this_flag == 1) {
        out_3->text = 0x2726;
        out_3 = out_3 + 1;
    }
    if (chassis[(int)player_team][test_seat].season_built ==
        teams[(int)player_team].newest_chassis) {
        if (teams[(int)player_team].chassis_test_laps < 300) {
            out_3->text = 0x2727;
        }
        else {
            out_3->text = 0x2728;
        }
        out_3 = out_3 + 1;
    }
    else {
        if (teams[(int)player_team].engine_test_laps < 100) {
            out_3->text = 0x272a;
        }
        else {
            out_3->text = 0x2729;
        }
        out_3 = out_3 + 1;
    }
    test->remark_count = out_3 - test->remarks;
    ++teams[(int)player_team].test_count;
    show_test_report_page();
    set_cursor(0x7f00);
}
