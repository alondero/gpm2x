/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00528120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "text.h"
#include "lap.h"
#include "result.h"
#include "car.h"
#include "driver.h"
#include "team.h"

extern short announced_fastest_car;
extern char car_out_text;
extern char text_buffer[];
extern int app_instance;
unsigned char * driver_name(int driver);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
unsigned int time_is_faster(int hours, int minutes, int seconds, int fraction, int other_hours, int other_minutes, int other_seconds, int other_fraction);
int add_car_out(int car, int kind, unsigned int value);
int sprintf();
int strcpy();

void show_qualifying_news(void)
{
    int this_team;
    int p;
    int flag_a;
    int car_2;
    char text_9[200];
    int b;

    flag_a = 0;
    text_9[0] = 0;
    this_team = 0;
    for (; (this_team < 0xe && (!flag_a)); this_team = this_team + 1) {
        if (teams[this_team].control == 1) {
            b = 0;
            for (; (b < 3 && (!flag_a)); b = b + 1) {
                car_2 = (int)teams[this_team].race_driver[b];
                if (0 <= car_2) {
                    if (((cars[car_2].told_not_qualifying == 0) &&
                        (cars[car_2].grid_slot < 0x1e)) &&
                        (qualifying_times.rows[cars[car_2].grid_slot].qualified == 2)) {
                        sprintf(text_9, load_text(0x2702), driver_name((int)cars[car_2].driver));
                        cars[car_2].told_not_qualifying = 1;
                        flag_a = 1;
                    }
                    else if ((cars[car_2].provisional_grid_slot <
                        cars[car_2].grid_slot) &&
                        (cars[car_2].provisional_grid_slot != 9999)) {
                        sprintf(text_9, load_text(0x2706), driver_name((int)cars[car_2].driver));
                        flag_a = 1;
                    }
                    else if ((cars[car_2].grid_slot <
                        cars[car_2].provisional_grid_slot) &&
                        (cars[car_2].provisional_grid_slot != 9999)) {
                        sprintf(text_9, load_text(0x2705), driver_name((int)cars[car_2].driver));
                        flag_a = 1;
                    }
                    else {
                        if ((time_is_faster(0, (int)last_lap_times[car_2].time[MINUTES],
                            (int)last_lap_times[car_2].time[SECONDS],
                            (int)last_lap_times[car_2].time[FRACTION], 0,
                            (int)cars[car_2].reported_minutes,
                            (int)cars[car_2].reported_seconds,
                            (int)cars[car_2].reported_fraction) != 0) &&
                            (cars[car_2].reported_minutes != 9999) &&
                            (0 < cars[car_2].lap) &&
                            (lap_times[car_2][(unsigned int)cars[car_2].lap - 1].is_clean == 1)) {
                            sprintf(text_9, load_text(0x2704), driver_name((int)cars[car_2].driver));
                            flag_a = 1;
                        }
                    }
                    if ((cars[car_2].grid_slot < 0x1e) &&
                        (qualifying_times.rows[cars[car_2].grid_slot].qualified != 0)) {
                        cars[car_2].provisional_grid_slot =
                            cars[car_2].grid_slot;
                        cars[car_2].reported_minutes =
                            last_lap_times[car_2].time[MINUTES];
                        cars[car_2].reported_seconds =
                            last_lap_times[car_2].time[SECONDS];
                        cars[car_2].reported_fraction =
                            last_lap_times[car_2].time[FRACTION];
                    }
                }
            }
        }
    }
    if ((3 < qualifying_times.count) && (qualifying_times.rows[0].car != announced_fastest_car)) {
        sprintf(text_9, load_text(0x2707), driver_name((int)qualifying_times.rows[0].driver));
        announced_fastest_car = qualifying_times.rows[0].car;
        flag_a = 1;
        play_commentary(0x49, 0, 9, (int)drivers[qualifying_times.rows[0].driver].id, 0, 0, 0);
    }
    for (this_team = 0; (this_team < 0xe && (!flag_a)); this_team = this_team + 1) {
        if (teams[this_team].control == 1) {
            b = 0;
            for (; (b < 3 && (!flag_a)); b = b + 1) {
                car_2 = (int)teams[this_team].race_driver[b];
                if ((0 <= car_2) &&
                    ((cars[car_2].grid_slot < 0x1e &&
                    (qualifying_times.rows[cars[car_2].grid_slot].qualified != 0)))) {
                    for (p = 0; p < cars[car_2].grid_slot;
                        p = p + 1) {
                        if ((teams[qualifying_times.rows[p].team].control == 0) &&
                            (cars[car_2].told_beaten_by[qualifying_times.rows[p].car] == 0)) {
                            cars[car_2].told_beaten_by[qualifying_times.rows[p].car] = 1;
                            sprintf(text_9, load_text(0x2703), driver_name((int)qualifying_times.rows[p].driver),
                                driver_name((int)cars[car_2].driver));
                            flag_a = 1;
                        }
                    }
                }
            }
        }
        else {
            break;
        }
    }
    if ((flag_a) && (text_9[0] != 0)) {
        strcpy(&car_out_text, text_9);
        add_car_out(car_2, 0x1b, 0);
    }
}
