/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050c600.

#include "network_state.h"
#include "car.h"
#include "team.h"
#include "message_type.h"

typedef int code();

extern short ticks_between_cars;
extern short ticks_to_next_car;
extern char target_weather;
extern short race_view_on;
extern unsigned short race_flags;
extern char race_page_open;
int no_key_action(void);
int palette_is_black(void);
unsigned int compound_for_weather(void);
int start_race_clock(void);
int send_car_out(unsigned int seat, int team);
int start_car_on_track(unsigned int seat, int team);
int fade_to_black(code *callback);
int show_qualifying_times_page(int busy);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int put_car_before_line(int car, short distance);
int fit_new_tyres();

void send_out_qualifiers(void)
{
    struct {
        unsigned int page;
        unsigned int qualifiers;
    } page_packet;
    int car;

    race_view_on = 0;
    race_page_open = 1;
    if (palette_is_black() != 0) {
        fade_to_black(no_key_action);
    }
    ticks_between_cars = 0x23;
    ticks_to_next_car = ticks_between_cars;
    for (car = 0; car < 0x27; car = car + 1) {
        if ((teams[cars[car].team].control == 1) &&
            (cars[car].best_minutes == 9999) &&
            (cars[car].status < STATUS_NOT_RUNNING)) {
            if (!((cars[car].state != CAR_FINISHED) &&
                (cars[car].state != CAR_OUT) &&
                (cars[car].lap < cars[car].lap_limit))) {
            }
            else {
                if (!((cars[car].state != CAR_RUNNING) &&
                    (cars[car].state != CAR_IN_PIT))) {
                }
                else {
                    if (!(target_weather < 2)) {
                        fit_new_tyres(car, compound_for_weather(), 0);
                    }
                    if (cars[car].fuel_laps < 5) {
                        cars[car].fuel_laps = 5;
                    }
                    send_car_out(cars[car].seat,
                        (int)cars[car].team);
                    start_car_on_track(cars[car].seat,
                        (int)cars[car].team);
                    put_car_before_line(car, car * 6 + 0x14);
                }
            }
        }
    }
    show_qualifying_times_page(1);
    start_race_clock();
    if (((network.mode != 0) && (network.player == 0)) && ((race_flags & 8) == 0)) {
        page_packet.page = PAGE_QUALIFYING_TIMES;
        page_packet.qualifiers = 0;
        send_packet(MSG_SHOW_PAGE, 0, TO_GUESTS, 0, &page_packet.page, 8);
    }
}
