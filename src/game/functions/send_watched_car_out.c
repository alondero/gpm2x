/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052f410.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "network_state.h"
#include "text.h"
#include "car.h"
#include "message_type.h"
#include "race_action.h"

extern short grid_slots[];
extern short race_team;
extern short focus_car;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short race_seat;
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
unsigned char * driver_name(int driver);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message_over_race(unsigned int handle, unsigned int text, unsigned int title, unsigned int flags);
int trim_name(int name, int trimmed);
int update_race_panel(unsigned int mask, unsigned int now);
int set_pit_lap_fields(int car);
int start_race_clock(void);
int send_car_out(unsigned int seat, int team);
int restore_area(int x, int y, int width, int height);
int refresh_windows(void);
int store_window(int window, unsigned int handle);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
unsigned int car_passes_check(int car, UINT string_id);
int send_plain_race_text(unsigned int target, unsigned int handle, unsigned int first, unsigned int second, unsigned int flags);
int send_race_action(unsigned int must_be_kept, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);
int sprintf();
int strcpy();

void send_watched_car_out(void)
{
    int sprite_k;
    char driver_text[52];
    char message_j[52];
    char this_text[200];
    struct {
        unsigned char seat;
        unsigned char team;
    } packet_2;

    if ((network.mode != 0) && (network.player != 0)) {
        packet_2.seat = (unsigned char)race_seat;
        packet_2.team = (unsigned char)race_team;
        send_packet(MSG_WATCHED_CAR_OUT, 0, TO_HOST, 0, &packet_2.seat, 2);  }
    else {
        if (session_type != 5) {
            if ((session_type == 2) && (car_passes_check((int)focus_car, 0x3b6e) == 0)) {
                return;
            }
            if ((cars[focus_car].state == CAR_FINISHED) ||
                ((cars[focus_car].state == CAR_OUT ||
                (cars[focus_car].lap >= cars[focus_car].lap_limit)))) {
                if ((session_type == 1) || ((race_flags & 8) != 0)) {
                    strcpy(message_j, load_text(0x240f));
                }
                else if (session_type == 2) {
                    strcpy(message_j, load_text(0x240e));
                }
                else {
                    strcpy(message_j, load_text(0x2410));
                }
                trim_name((int)driver_name((int)cars[focus_car].driver), (int)driver_text);
                sprintf(this_text, load_text(0x1bf5), driver_text, message_j);
                if ((network.mode != 0) && (network.player == 0) &&
                    (cars[focus_car].team != network.player)) {
                    send_plain_race_text((int)cars[focus_car].team, main_window,
                        this_text, load_title(0x1bf6), 0);
                }
                else {
                    show_message_over_race(main_window, this_text, load_title(0x1bf6), 0);
                }
            }
            else if ((cars[focus_car].state == CAR_IN_GARAGE) &&
                (cars[focus_car].status < STATUS_NOT_RUNNING)) {
                sprite_k = 0x82;
                restore_area((int)cars[focus_car].x,
                    (int)cars[focus_car].y, 0xc, 0xc);
                if ((cars[focus_car].lap == 0) &&
                    (cars[focus_car].status < STATUS_NOT_RUNNING)) {
                    cars[focus_car].track_position = grid_slots[sprite_k];
                    sprite_k = sprite_k + 1;
                    cars[focus_car].x = grid_slots[sprite_k];
                    sprite_k = sprite_k + 1;
                    cars[focus_car].y = grid_slots[sprite_k];
                    sprite_k = sprite_k + 1;
                    cars[focus_car].heading = grid_slots[sprite_k] * 2;
                    sprite_k = sprite_k + 1;
                    cars[focus_car].lane_target = grid_slots[sprite_k];
                    sprite_k = sprite_k + 1;
                    cars[focus_car].lane_offset =
                        cars[focus_car].lane_target;
                    cars[focus_car].stop_counter = 0;
                    cars[focus_car].stop_time = 0;
                    show_area((int)cars[focus_car].x,
                        (int)cars[focus_car].y, 0xc, 0xc);
                }
                cars[focus_car].laps_since_pit = 0;
                race_flags = race_flags & 0xff7f;
                refresh_windows();
                send_car_out((int)race_seat, (int)race_team);
                if ((network.mode != 0) && (network.player == 0)) {
                    send_race_action(0, 0, ACTION_PIT_REQUEST_DONE, (int)focus_car, 0);
                }
                set_pit_lap_fields((int)focus_car);
                update_race_panel(0x80, 1);
                store_window(0, main_window);
                start_race_clock();
            }
        }
    }
}
