/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00513300.

#include "network_state.h"
#include "car.h"
#include "message_type.h"

extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int sending_all_pit_stops;
extern unsigned int pit_stops_expected;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int pit_choice_is_fixed(int player, int slot);
int show_pit_stops(int team, unsigned int seat, int param_3);
int send_team_cars(int team);

void send_pit_stops(int target, unsigned int seat, unsigned int stops)
{
    struct {
        unsigned int page;
        int session_started;
        unsigned int session_type;
        unsigned int is_fixed;
        unsigned int is_fixed_2;
        unsigned int is_fixed_3;
        unsigned int the_seat;
        unsigned int pit_stops;
        unsigned int race_flags;
        int sending_all_pit_stops;
        int state;
        int state_2;
        int state_3;
        unsigned int lap;
        unsigned int lap_2;
        unsigned int lap_3;
    } packet;

    packet.page = PAGE_PIT_STOPS;
    packet.session_started = (int)session_started;
    packet.session_type = (unsigned int)session_type;
    packet.is_fixed = 0;
    packet.is_fixed_2 = 0;
    packet.is_fixed_3 = 0;
    packet.the_seat = seat;
    packet.pit_stops = stops;
    packet.race_flags = (unsigned int)race_flags;
    packet.sending_all_pit_stops = sending_all_pit_stops;
    packet.state = 0;
    packet.state_2 = 0;
    packet.state_3 = 0;
    packet.lap = 0;
    packet.lap_2 = 0;
    packet.lap_3 = 0;
    if (network.mode != 0) {
        send_team_cars(target);
        packet.is_fixed = pit_choice_is_fixed(target, 0);
        packet.is_fixed_2 = pit_choice_is_fixed(target, 1);
        packet.is_fixed_3 = pit_choice_is_fixed(target, 2);
        packet.state = (int)cars[target * 3].state;
        packet.state_2 = (int)cars[target * 3 + 1].state;
        packet.state_3 = (int)cars[target * 3 + 2].state;
        packet.lap = (unsigned int)cars[target * 3].lap;
        packet.lap_2 = (unsigned int)cars[target * 3 + 1].lap;
        packet.lap_3 = (unsigned int)cars[target * 3 + 2].lap;
        if ((sending_all_pit_stops == 0) && (pit_stops_expected != 0)) {
        }
        else {
            send_packet(MSG_SHOW_PAGE, 0, target, 0, &packet.page, 0x40);
        }
        goto done;
        show_pit_stops(target, seat, 1);
    }
done:
    ;
}
