/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052e690.

#include "network_state.h"
#include "coverage.h"
#include "car.h"
#include "team.h"
#include "race_action.h"

extern unsigned char lap_time_watchers;
extern short race_ticks;
extern unsigned char session_type;
extern char shown_cars[];
extern short two_cars_view_on;
extern short two_cars_message_count;
extern int draw_two_cars_panel();
extern int send_lap_times();
extern int send_race_action();
extern int memcpy();

void report_incident(int incident, int car, int other_car)
{
    int i;

    if (session_type != 5) {
    }
    else {
        if (network.mode != 0 && network.player == 0 && lap_time_watchers != 0) {
            send_race_action(0, incident, ACTION_TWO_CARS_MESSAGE, car, other_car);
            if (car < 0) {
            }
            else {
                i = 1;
                if (cars[car].position == 0) {
                    i = 1;
                }
                else {
                    if (network.mode == 0x63 || network.mode == 1) {
                        if (teams[cars[car].team].control == 1 || (other_car != -1 && teams[cars[other_car].team].control == 1)) {
                            i = 1;
                        }
                        else {
                            i = 0;
                        }
                    }
                }
                if (i != 0) {
                    send_lap_times();
                }
            }
        }
        if (two_cars_view_on == 0) {
        }
        else {
            if (two_cars_message_count >= 0x13) {
                two_cars_message_count--;
            }
            for (i = two_cars_message_count; i >= 0; i--) {
                memcpy((int)(shown_cars + (i + 1) * 0xa + 0x5e), (int)(shown_cars + i * 0xa + 0x5e), 0xa);
            }
            two_cars_messages[0].kind = incident;
            two_cars_messages[0].car = car;
            two_cars_messages[0].other_car = other_car;
            two_cars_messages[0].tick = race_ticks;
            two_cars_message_count++;
            if (incident <= 2 && car > 2 && cars[car].position != 0) {
            }
            switch (incident) {
                break;
            default:
                break;
            }
            draw_two_cars_panel(0xffff, 1);
        }
    }
}
