/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005209f0.

#include "coverage.h"
#include "car.h"

extern unsigned char tv_queue_block;
extern unsigned char session_type;
extern unsigned char coverage_flags[];
extern int coverage_queue_length;
extern int report_incident();

void queue_tv_event(int car, int other_car, int event)
{
    int player;
    int the_other_driver;
    int other_team;
    int other_team_5;
    int event_n;
    int this_driver;

    other_team_5 = -1;
    event_n = event;
    if (other_car != -1) {
        other_team_5 = cars[other_car].team;
        this_driver = cars[other_car].driver;
    }
    if (car != -1) {
        other_team = cars[car].team;
        the_other_driver = cars[car].driver;
    }
    if (session_type == 5) {
        switch (event) {
        case 2:
        case 4:
        case 5:
        case 6:
            report_incident(5, car, other_car);
            player = 0;
            break;
        case 0x14:
            player = 0;
            report_incident(0xb, -1, -1);
            break;
        default:
            if (cars[car].state == CAR_OUT) {
                return;
            }
            else {
                switch (event) {
                case 7:
                    player = 1;
                    report_incident(4, car, other_car);
                    break;
                case 3:
                    player = 2;
                    break;
                case 8:
                    player = 1;
                    break;
                case 1:
                    report_incident(3, car, other_car);
                    player = 2;
                    break;
                case 0xa:
                    player = 2;
                    break;
                }
            }
        }
    }
    else {
        if (event == 0x14) {
            player = 0;
            report_incident(0xb, -1, -1);
        }
        else {
            return;
        }
    }
    if (((other_car == -1 && (car == -1 || (1 << (char)player & coverage_flags[car]) != 0)) || (other_car != -1 && (1 << (char)player & coverage_flags[other_car]) != 0) || event == 0x14) && tv_queue_block != 9 && (tv_queue_block == 0 || tv_queue_block == 1 || tv_queue_block == 0xa || event == 0x14)) {
        if (event_n == 1 || event_n == 0xa) {
            if (cars[car].state == CAR_IN_PITS_UNUSED || cars[car].state == CAR_IN_PIT_LANE || cars[car].state == CAR_IN_PIT || cars[car].state == CAR_OUT) {
                return;
            }
        }
        else {
            if ((event_n == 7 || event_n == 8) && cars[car].pit_wish == 0x64) {
                return;
            }
        }
        tv_events[coverage_queue_length].kind = event;
        tv_events[coverage_queue_length].car = car;
        tv_events[coverage_queue_length].other_car = other_car;
        coverage_queue_length++;
    }
}
