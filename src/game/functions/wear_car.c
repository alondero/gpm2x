/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049bba0.

#include "network_state.h"
#include "engine.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"
#include "race_action.h"

extern char weather_now;
extern char car_incident[];
extern short track_points;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short running_cars;
extern int fitted_part();
extern int update_race_panel();
extern int compound_for_weather();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int tyre_wear();
extern int FUN_0049d630();
extern int play_commentary();
extern int part_can_fail();
extern int report_car_incident();
extern int plan_incident();
extern int setup_is_extreme();
extern int car_number();
extern int add_car_out();
extern int tyre_temperature_level();
extern int send_car_action();
extern int rand();

void wear_car(int car)
{
    int wear_4;
    int the_wing_wear;
    int component_8;
    int wear_limit;
    char setting_difference_6;
    int other_seat;
    struct tyre_set *the_tyre_set;
    struct chassis *car_chassis_8;
    int this_part;
    short *condition;
    int the_team;

    the_team = cars[car].team;
    other_seat = cars[car].seat;
    wear_4 = 0;
    the_tyre_set = &cars[car].tyres[cars[car].tyre_set];
    car_chassis_8 = &chassis[the_team][other_seat];
    if (cars[car].laps_since_pit == -1) {
    }
    else {
        wear_4 = tyre_wear(the_tyre_set->compound, car);
        setting_difference_6 = (char)cars[car].tyre_use - 0x17;
        if (setting_difference_6 > 0) {
            if (rand() * 0x17 / 0x7fff < setting_difference_6) {
                wear_4++;
            }
            cars[car].stability = cars[car].stability + setting_difference_6 / 0xa + 1;
            if (tyre_temperature_level(car) == 2) {
                report_car_incident(car, car_number(car), 0x76, 0);
            }
        }
        else {
            if (setting_difference_6 < 0) {
                setting_difference_6 = 0x17 - (char)cars[car].tyre_use;
                if (rand() * 0x17 / 0x7fff < setting_difference_6) {
                    wear_4 >>= 1;
                }
                cars[car].stability = cars[car].stability - setting_difference_6 / 0xc;
                if (tyre_temperature_level(car) == -2) {
                    report_car_incident(car, car_number(car), 0x77, 0);
                }
            }
            else {
                if (cars[car].stability > 0x64) {
                    cars[car].stability--;
                }
                else {
                    if (cars[car].stability < 0x64) {
                        cars[car].stability++;
                    }
                }
            }
        }
        if (compound_for_weather() != the_tyre_set->compound) {
            report_car_incident(car, car_number(car), 0x79, 0);
        }
        cars[car].brake_slowdown = (cars[car].stability - 0x64) * 5 + cars[car].base_brake_slowdown;
        if (weather_now >= 2 && cars[car].stability > 0x5b) {
            cars[car].stability--;
        }
        if (cars[car].stability >= 0x78) {
            plan_incident(car, 3);
        }
        if (cars[car].stability <= 0x50) {
            plan_incident(car, 0xc);
        }
        if (cars[car].laps_since_pit >= 0 && (session_type != 5 || cars[car].lap > 1)) {
            if (the_tyre_set->condition < wear_4) {
                the_tyre_set->condition = 0;
                cars[car].incident_point = rand() * (track_points - 4) / 0x7fff + 2;
                cars[car].pit_wish = 0x64;
                car_incident[car] = 3;
                report_car_incident(car, car, 0x68, 0);
            }
            else {
                the_tyre_set->condition = the_tyre_set->condition - wear_4;
            }
            if (the_tyre_set->condition < 0xa && rand() * 0xa / 0x7fff == 0 && (race_flags & 8) == 0) {
                play_commentary(0x42, 0, 0xc, drivers[cars[car].driver].id, 0, 0, 0);
            }
            (the_tyre_set->laps)++;
            if (cars[car].fuel_laps > 0) {
                cars[car].fuel_laps--;
                setting_difference_6 = (char)cars[car].fuel_mix - 0x17;
                if (setting_difference_6 > 0) {
                    if (rand() * 0x3c / 0x7fff < setting_difference_6) {
                        cars[car].fuel_laps--;
                    }
                }
                else {
                    if (setting_difference_6 < 0) {
                        setting_difference_6 = 0x17 - (char)cars[car].fuel_mix;
                        if (rand() * 0x3c / 0x7fff < setting_difference_6) {
                            cars[car].fuel_laps++;
                        }
                    }
                }
                if (cars[car].fuel_laps < 2 && teams[cars[car].team].control == 1) {
                    report_car_incident(car, car_number(car), 0x78, 0);
                }
            }
        }
        if (cars[car].fuel_laps <= 0 && cars[car].state != CAR_IN_PIT_LANE && cars[car].state != CAR_IN_PIT && cars[car].state != CAR_IN_PITS_UNUSED && ((session_type == 5 && cars[car].lap < cars[car].lap_target) || session_type != 5)) {
            cars[car].fuel_laps = 0;
            cars[car].state = CAR_OUT;
            car_incident[car] = 2;
            report_car_incident(car, car, 0x6a, 0);
            update_race_panel(0xffff, 1);
            if (network.mode != 0) {
                send_car_action(1, car, ACTION_CAR_STATE, cars[car].state, cars[car].status);
            }
        }
        for (component_8 = 0; component_8 < 0x13; component_8++) {
            if (part_can_fail(the_team, other_seat, component_8) != 0) {
                condition = &chassis[the_team][other_seat].condition[component_8];
                wear_4 = 0;
                if (component_8 <= 7) {
                    this_part = fitted_part(the_team, other_seat, component_8, 0, 2);
                    if (rand() * 5 / 0x7fff == 0) {
                        wear_4 = 1;
                        if (rand() * 0xe6 / 0x7fff < 0x64 - this_part * 6) {
                            wear_4 = 2;
                        }
                    }
                }
                else {
                    if (component_8 >= 0xb && rand() * 0xd / 0x7fff == 0) {
                        wear_4 = 1;
                    }
                }
                if (*condition - wear_4 <= 0) {
                    if (teams[cars[car].team].control != 1) {
                        *condition = rand() * 0x32 / 0x7fff + 0x14;
                    }
                    else {
                        *condition = 0;
                        plan_incident(car, 4);
                        play_commentary(0x42, 0, 9, drivers[cars[car].driver].id, 0, 0, 0);
                    }
                }
                else {
                    *condition = *condition - wear_4;
                    if (*condition < 0x19 && teams[cars[car].team].control == 1) {
                        if (component_8 <= 7) {
                            report_car_incident(car, car, 0x74, component_8);
                        }
                        else {
                            if (component_8 >= 0xb && component_8 < 0x13) {
                                report_car_incident(car, car, 0x74, component_8);
                            }
                        }
                    }
                }
            }
            chassis[the_team][other_seat].laps_used[component_8]++;
        }
        FUN_0049d630(car);
        if (cars[car].state != CAR_IN_PIT_LANE) {
            update_race_panel(0x18, 1);
            if (teams[cars[car].team].control == 1 && cars[car].laps_since_pit >= 1) {
                add_car_out(car, 0x1c, 0);
            }
        }
        if (teams[cars[car].team].control != 1) {
            switch (the_tyre_set->compound) {
            case 6:
                if (weather_now <= 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[car].lap < 5) {
                        cars[car].tyres[cars[car].tyre_set].compound = compound_for_weather();
                    }
                    else {
                        cars[car].pit_request = 1;
                    }
                }
                break;
            default:
                if (weather_now > 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[car].lap < 5) {
                        cars[car].tyres[cars[car].tyre_set].compound = compound_for_weather();
                    }
                    else {
                        cars[car].pit_request = 1;
                    }
                }
                if (weather_now == 2 && rand() * 3 / 0x7fff == 1) {
                    cars[car].pit_request = 0;
                }
                break;
            }
            if (the_tyre_set->condition <= 0xa) {
                cars[car].pit_request = 1;
            }
            if (cars[car].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                cars[car].pit_request = 1;
            }
        }
        else {
            if (the_tyre_set->condition <= 0xa) {
                report_car_incident(car, car_number(car), 0x65, 0);
            }
            if (cars[car].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                report_car_incident(car, car_number(car), 0x66, 0);
            }
            if ((char)setup_is_extreme(car) == 1) {
                plan_incident(car, 0xc);
                play_commentary(0x42, 0, 9, drivers[cars[car].driver].id, 0, 0, 0);
            }
            else {
                if (weather_now > 2 && rand() * 5 / 0x7fff == 0) {
                    switch (the_tyre_set->compound) {
                        break;
                    default:
                        plan_incident(car, 0xc);
                        play_commentary(0x42, 0, 9, drivers[cars[car].driver].id, 0, 0, 0);
                        break;
                    case 6:
                        ;
                    }
                }
            }
        }
        if (running_cars > 0xb && cars[car].lap > 0x2f) {
            if (gearbox_is_strong_enough(the_team, other_seat, engines[teams[the_team].engine].horsepower) == 0 && ((teams[the_team].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[the_team].control == 1 && rand() * 0xb / 0x7fff == 1))) {
                plan_incident(car, 9);
                car_chassis_8->set_up_faults |= 0x20;
                play_commentary(0x45, 0, 0xb, drivers[cars[car].driver].id, 0, 0, 0);
            }
            if (cooling_is_good_enough(the_team, car) == 0 && ((teams[the_team].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[the_team].control == 1 && rand() * 9 / 0x7fff == 1))) {
                plan_incident(car, 0x47);
                car_chassis_8->set_up_faults |= 0x40;
                play_commentary(0x45, 0, 0xc, drivers[cars[car].driver].id, 0, 0, 0);
            }
        }
        if (cars[car].lap == session_track.laps - 0x15 && running_cars > 0xe) {
            wear_limit = car_chassis_8->part[2] * 2 + 0x1a;
            if (rand() * wear_limit / 0x7fff == 1 && cars[car].top_gear == car_chassis_8->gears) {
                cars[car].top_gear--;
                report_car_incident(car, car_number(car), 0x75, 0);
            }
        }
        if (session_type != 4) {
            wear_4 = 0;
            if (car_chassis_8->front_wing == 0 || car_chassis_8->rear_wing == 0) {
                wear_4 = 0x11;
                car_chassis_8->set_up_faults |= 0x80;
            }
            the_wing_wear = car_chassis_8->tyre_pressure;
            if (the_wing_wear < -0x5a) {
                the_wing_wear = 0xb4;
            }
            if (the_wing_wear < 0) {
                the_wing_wear = 0;
            }
            if (the_wing_wear < 0xa) {
                car_chassis_8->set_up_faults |= 4;
                wear_4 = 0xc;
            }
            else {
                if (the_wing_wear > 0xaa) {
                    car_chassis_8->set_up_faults |= 8;
                    wear_4 = 0xc;
                }
            }
            if (car_chassis_8->brake_balance > 0x50) {
                wear_4 = 0xc;
                car_chassis_8->set_up_faults |= 2;
            }
            else {
                if (car_chassis_8->brake_balance < 0x1e) {
                    wear_4 = 0xc;
                    car_chassis_8->set_up_faults |= 2;
                }
            }
            if (cars[car].fuel_laps == 0) {
                car_chassis_8->set_up_faults |= 0x100;
                wear_4 = 2;
            }
            if (wear_4 != 0) {
                plan_incident(car, wear_4);
            }
        }
    }
}
