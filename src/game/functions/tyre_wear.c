/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d3a0.

#include "car.h"
#include "chassis.h"
#include "team.h"

extern char weather_now;
extern unsigned char session_type;
extern int compound_for_weather();
extern int report_car_incident();
extern int car_number();
extern int rand();

int tyre_wear(int compound, int car)
{
    int tyre_pressure_2;
    int the_result;

    switch (compound) {
    case 6:
        the_result = 1;
        if (weather_now == 0) {
            the_result = 0x14;
        }
        else {
            if (weather_now == 1) {
                the_result = 3;
            }
        }
        if (car != -1) {
            if (teams[cars[car].team].control != 1) {
                if (weather_now <= 1 && cars[car].lap >= 5) {
                    cars[car].pit_request = 1;
                }
            }
            else {
                if (compound_for_weather() != 6) {
                    report_car_incident(car, car_number(car), 0x65, 0);
                }
            }
        }
        break;
    case 8:
        the_result = 5;
        break;
    case 9:
        if (session_type == 2) {
            the_result = 6;
        }
        else {
            the_result = 3;
        }
        break;
    case 0xa:
        the_result = 2;
        break;
    case 0xb:
        the_result = 1;
        break;
    case 7:
        the_result = 0xa;
        break;
    }
    if (car != -1) {
        tyre_pressure_2 = chassis[cars[car].team][cars[car].seat].tyre_pressure;
        if (tyre_pressure_2 < -0x5a) {
            tyre_pressure_2 = 0xb4;
        }
        if (tyre_pressure_2 < 0) {
            tyre_pressure_2 = 0;
        }
        if (tyre_pressure_2 < 0x5a) {
            if (rand() * 3 / 0x7fff == 0) {
                the_result--;
            }
        }
        else {
            if (tyre_pressure_2 > 0x5a && rand() * 3 / 0x7fff == 0) {
                the_result++;
            }
        }
    }
    return the_result;
}
