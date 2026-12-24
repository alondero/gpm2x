/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00519670.

#include "network_state.h"
#include "message_type.h"

extern int race_list_owner;
extern short page_context;
extern short two_cars_view_on;
extern short player_team;
extern int scratch_buffer;
extern int active_control;
void load_file();
void dim_control();
void show_race_results_page();
void send_packet();
void set_cursor();
void return_to_race_page();
void open_two_cars_page();
void send_go_on();

void race_list_page_action(void)
{
    switch (active_control) {
    case 0:
        break;
    case 1:
        if (network.mode != 0 && network.player == race_list_owner) {
            send_packet(MSG_BACK_TO_RACE, 0, TO_OTHERS, 0, &player_team, 1);
            dim_control(1, 1);
            set_cursor(0x7f02);
        }
        if (page_context == 10) {
            show_race_results_page();
        } else if (two_cars_view_on != 0) {
            open_two_cars_page();
        } else {
            load_file("tinycars.edy", scratch_buffer, 0x5a68);
            send_go_on();
            return_to_race_page();
        }
        break;
    }
}
