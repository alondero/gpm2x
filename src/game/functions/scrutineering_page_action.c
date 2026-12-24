/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8080.

#include "network_state.h"

extern unsigned char session_type;
extern unsigned int active_control;
int cancel_delayed_call(void);
int stop_page_timer(void);
int load_backdrop(char *name, unsigned int flags);
int free_track_pictures(void);
int apply_car_incidents(void);
int stop_waiting_for_music(void);
int finish_race(void);
int start_link_poll_timer(int fast);

void scrutineering_page_action(void)
{
    if (active_control != 0) {
        stop_waiting_for_music();
        cancel_delayed_call();
        stop_page_timer();
        load_backdrop("dumgame.pcx", 0x104);
        session_type = 0;
        apply_car_incidents();
        finish_race();
        free_track_pictures();
        if (network.mode != 0) {
            start_link_poll_timer(0);
        }
    }
}
