/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005272f0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memcpy
#undef strcpy
#undef strlen
#include "network_state.h"
#include "popup.h"
#include "window.h"
#include "car.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char car_out_text;
extern int car_out_shown;
extern short race_view_on;
extern int page_draw;
int restore_window(int window);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int draw_pit_stops_page(void);
int show_car_out_panel(void);
unsigned int cars_out_waiting(void);
int memcpy();
int strcpy();
int strlen();

void share_waiting_cars(void)
{
    int the_count;
    size_t the_size;
    int the_cars_waiting;
    int j;
    char *place;
    int team_2;
    struct {
        unsigned char count;
        char cars [523];
    } cars_packet;

    the_cars_waiting = cars_out_waiting();
    if (((the_cars_waiting == 0) || (race_view_on == 0))) goto function_end;
    if ((((int)page_draw == (int)draw_pit_stops_page) || (windows[0].page_draw == (int)draw_pit_stops_page))) goto function_end;
    {
        if ((network.mode != 0) && (network.player == 0)) {
            for (team_2 = 1; team_2 < network.players; team_2 = team_2 + 1) {
                j = 0;
                the_size = 0xc;
                place = cars_packet.cars;
                the_count = 0;
                cars_packet.count = (unsigned char)the_cars_waiting;
                for (j = 0; j < (int)(unsigned int)cars_packet.count; j = j + 1) {
                    if (cars[cars_out[j].car].team ==
                        team_2) {
                        memcpy(place, &cars_out[j], the_size);
                        place = place + the_size;
                        the_count = the_count + 1;
                    }
                }
                strcpy(place, &car_out_text);
                place = place + strlen(&car_out_text) + 1;
                if (the_count != 0) {
                    send_packet(MSG_WAITING_CARS, 0, TO_GUESTS, 0, &cars_packet.count, (int)place - (int)&cars_packet.count);
                }
            }
        }
        restore_window(0);
        car_out_shown = 0;
        show_car_out_panel();
    }
function_end:
    ;
}
