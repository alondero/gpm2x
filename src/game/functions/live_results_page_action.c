/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0051bbe0.

#include "network_state.h"
#include "message_type.h"

extern int active_control;
extern int live_results_context;
extern int race_list_owner;
extern char player_team[];
extern int scratch_buffer;
extern short page_context;
extern short two_cars_view_on;
extern signed char session_started;
extern unsigned char players_on_results;
void send_packet();
void stop_page_timer();
void load_file();
void send_go_on();
void load_slider_picture();
void open_two_cars_page();
void open_race_page();
void resume_race_clock();
void give_pit_places();
void line_up_grid();
void send_all_pit_stops();
int first_running_seat();
void show_pit_stops();

void live_results_page_action(void)
{
    if (active_control != 0) {
        if (network.mode != 0 && live_results_context != 0xc && network.player == race_list_owner) {
            send_packet(MSG_BACK_TO_RACE, 0, TO_OTHERS, 0, player_team, 1);
        }
        stop_page_timer();
        load_file("tinycars.edy", scratch_buffer, 0x5a68);
        if (page_context == 1) {
            send_go_on();
            if (two_cars_view_on != 0) {
                load_slider_picture();
                open_two_cars_page();
            } else {
                open_race_page();
                if (session_started == 1) {
                    resume_race_clock();
                }
            }
        } else {
            give_pit_places();
            line_up_grid();
            if (network.mode != 0) {
                if (network.player == 0) {
                    players_on_results = 0;
                    send_all_pit_stops();
                    goto end;
                }
            } else {
                show_pit_stops(0, first_running_seat(0), 1);
            }
        }
    end:
        ;
    }
}
