/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bab0.

#include "network_state.h"

extern unsigned char session_type;
extern int active_control;
void play_music();
void disable_control();
void stop_page_timer();
void start_page_timer();
int light_next_start_light();
void leave_start_lights();
void wait_for_network();
void add_system_menu();

void start_lights_page_action()
{
    if (active_control == 0) {
    } else {
        if (session_type == 5) {
            play_music(0x30, 0);
            disable_control(0);
            disable_control(1);
            stop_page_timer();
            start_page_timer(light_next_start_light, 8);
        } else {
            leave_start_lights();
            wait_for_network(0x5dc);
            if (network.mode != 0 && network.mode == 2) {
                add_system_menu();
            }
        }
    }
}
