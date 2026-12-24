/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00480420.

#include "network_state.h"
#include "car.h"
#include "message_type.h"

typedef int code();

extern unsigned int prefers_two_cars_page;
extern short race_team;
extern unsigned short focus_car;
extern unsigned int race_buttons_held;
extern unsigned int race_buttons_need_draw;
extern unsigned short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short race_seat;
extern unsigned int race_page_is_opened_by_packet;
extern unsigned int race_clock_needs_start;
int show_race_page(void);
int change_screen(code *draw, int fade);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int open_two_cars_page(void);
int send_team_cars(int team);
int send_car_places(int kind, unsigned int target);
int set_window_title(int mode);

void open_race_page(void)
{
    int the_values[5];
    int this_loop;

    if (prefers_two_cars_page != 0) {
        open_two_cars_page();
    }
    else {
        if (((network.mode != 0) && (network.player == 0)) && ((race_flags & 8) == 0)) {
            the_values[0] = PAGE_RACE;
            for (this_loop = 1; network.players > this_loop; this_loop = this_loop + 1) {
                send_team_cars(this_loop);
                send_car_places(2, this_loop, 0);
                the_values[1] = (int)cars[this_loop * 3].position;
                the_values[2] = (int)cars[this_loop * 3 + 1].position;
                the_values[3] = (int)cars[this_loop * 3 + 2].position;
                the_values[4] = (unsigned int)session_type;
                if (race_page_is_opened_by_packet == 0) {
                    send_packet(MSG_SHOW_PAGE, 0, this_loop, 0, the_values, 0x14);
                }
            }
        }
        if (network.mode != 0) {
            set_window_title(0);
        }
        focus_car = race_team * 3 + race_seat;
        race_view_on = 1;
        change_screen(show_race_page, 1);
        race_buttons_need_draw = 0;
        race_buttons_held = 0;
        race_clock_needs_start = 1;
    }
}
