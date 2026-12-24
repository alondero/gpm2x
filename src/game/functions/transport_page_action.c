/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a68a0.

#include "network_state.h"
#include "text.h"
#include "team.h"
#include "driver.h"
#include "sponsor.h"
#include "transport.h"
#include "message_type.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int show_main_page();
extern char session_type;
extern int start_session();
extern char unsaved_changes;
extern short player_team;
extern char text_buffer[];
extern int find_driver();
extern char title_buffer[];
extern int send_three_numbers();
extern int cost_of_transport();
extern int free_track_pictures();
extern int share_out_staff();
extern int load_team_logo();
extern int show_message();
extern int mouse_x;
extern int show_message_box();
extern int disable_control();
extern int active_control;
extern int app_instance;
extern int free_race_cars();
extern int draw_transport_row();
extern int wait_for_race();
extern int clear_race_results();
extern int show_page();
extern int restore_control_area();
extern int main_window;
extern int page_choice_1;
extern int send_packet();
extern int wait_for_network();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int rand();

void transport_page_action(void)
{
    int sponsor_interest_5;
    struct {
        short team;
        char wanted[14];
    } packet;
    int driver_2;
    int the_taken;

    switch (active_control) {
    case 1:
    case 4:
    case 7:
    case 0xa:
    case 0xd:
    case 0x10:
        driver_2 = (active_control - 1) / 3;
        if (team_transport[page_choice_1].available[driver_2] > team_transport[page_choice_1].taken[driver_2]) {
            team_transport[page_choice_1].taken[driver_2]++;
            draw_transport_row(driver_2, 1);
        }
        return;
    case 2:
    case 5:
    case 8:
    case 0xb:
    case 0xe:
    case 0x11:
        driver_2 = (active_control - 2) / 3;
        if (team_transport[page_choice_1].taken[driver_2] > 0) {
            team_transport[page_choice_1].taken[driver_2]--;
            draw_transport_row(driver_2, 1);
        }
        return;
    case 3:
    case 6:
    case 9:
    case 0xc:
    case 0xf:
    case 0x12:
        driver_2 = (active_control - 3) / 3;
        the_taken = team_transport[page_choice_1].available[driver_2] * (mouse_x - 0x78) / 0x64;
        the_taken = (team_transport[page_choice_1].available[driver_2] < the_taken + 1 ? team_transport[page_choice_1].available[driver_2] : the_taken + 1) > 0 ? (team_transport[page_choice_1].available[driver_2] < the_taken + 1 ? team_transport[page_choice_1].available[driver_2] : the_taken + 1) : 0;
        team_transport[page_choice_1].taken[driver_2] = the_taken;
        draw_transport_row(driver_2, 1);
        return;
    case 0x13:
        team_transport[page_choice_1].hospitality++;
        if (team_transport[page_choice_1].hospitality >= 5) {
            team_transport[page_choice_1].hospitality = 4;
        }
        draw_transport_row(6, 1);
        return;
    case 0x14:
        if (team_transport[page_choice_1].hospitality-- == 0) {
            team_transport[page_choice_1].hospitality = 0;
        }
        draw_transport_row(6, 1);
        return;
    case 0x15:
        the_taken = ((mouse_x - 0x78) * 5) / 0x64;
        team_transport[page_choice_1].hospitality = (the_taken < 4 ? the_taken : 4) > 0 ? (the_taken < 4 ? the_taken : 4) : 0;
        draw_transport_row(6, 1);
        return;
    case 0x17:
        load_team_logo();
        free_track_pictures();
        free_race_cars();
        session_type = 0;
        show_main_page();
        return;
    case 0x16:
        if (team_transport[page_choice_1].taken[4] < 2 && team_transport[page_choice_1].available[4] >= 2) {
            show_message(main_window, load_text(0x2401), load_title(0x2404), 0);
            return;
        }
        if (team_transport[page_choice_1].taken[3] < 2 && team_transport[page_choice_1].available[3] >= 2) {
            show_message(main_window, load_text(0x2402), load_title(0x2404), 0);
            return;
        }
        if (team_transport[page_choice_1].available[0] + team_transport[page_choice_1].available[1] + team_transport[page_choice_1].available[2] <= 0xb) {
        }
        else {
            if (team_transport[page_choice_1].taken[0] + team_transport[page_choice_1].taken[1] + team_transport[page_choice_1].taken[2] < 0xb) {
                show_message(main_window, load_text(0x2403), load_title(0x2404), 0);
                return;
            }
        }
        unsaved_changes = 1;
        if (teams[page_choice_1].cash < cost_of_transport(page_choice_1)) {
            show_message_box(main_window, load_text(0x1c59), load_title(0x1c5a), 0x30);
            team_transport[page_choice_1].flags = team_transport[page_choice_1].flags | 1;
        }
        share_out_staff();
        teams[page_choice_1].transport_cost = cost_of_transport(page_choice_1);
        for (driver_2 = 0; driver_2 < 0x1a; driver_2++) {
            if (sponsors[driver_2].team == page_choice_1) {
                sponsor_interest_5 = teams[page_choice_1].sponsor_interest[driver_2];
                if (team_transport[page_choice_1].hospitality >= sponsors[driver_2].wealth) {
                    sponsor_interest_5 = sponsor_interest_5 * 0x69;
                }
                else {
                    if (team_transport[page_choice_1].hospitality < sponsors[driver_2].wealth) {
                        sponsor_interest_5 = sponsor_interest_5 * 0x5a;
                    }
                    else {
                        sponsor_interest_5 = sponsor_interest_5 * 0x64;
                    }
                }
                sponsor_interest_5 = (unsigned int)sponsor_interest_5 / 0x64;
                teams[page_choice_1].sponsor_interest[driver_2] = sponsor_interest_5;
            }
        }
        for (driver_2 = 0; driver_2 < 6; driver_2++) {
            transport_plans[page_choice_1].wanted[driver_2] = team_transport[page_choice_1].taken[driver_2];
        }
        transport_plans[page_choice_1].hospitality = team_transport[page_choice_1].hospitality;
        if (network.mode != 0 && network.player != 0) {
            packet.team = page_choice_1;
            memcpy((int)packet.wanted, (int)(transport_plans[page_choice_1].wanted), 0xe);
            send_packet(MSG_TRANSPORT_PLAN, 0, TO_HOST, 0, (int)&packet.team, 0x10);
            wait_for_network(0x5dc);
        }
        if (team_transport[page_choice_1].taken[3] == 3 && rand() * 7 / 0x7fff == 0) {
            driver_2 = find_driver(page_choice_1, 2);
            if (driver_2 != 0) {
                if (drivers[driver_2].experience < 1) {
                    drivers[driver_2].experience++;
                }
                if (network.mode != 0 && network.player != 0) {
                }
                send_three_numbers(driver_2, 9, 1);
                wait_for_network(0x5dc);
            }
        }
        if (network.mode != 0) {
            clear_race_results();
            disable_control(active_control);
            restore_control_area(active_control, 1);
            wait_for_race();
            return;
        }
        do {
            page_choice_1++;
            if (page_choice_1 == 0xd) {
                clear_race_results();
                start_session(4);
                return;
            }
        } while (teams[page_choice_1].control != 1);
        driver_2 = player_team;
        player_team = page_choice_1;
        load_team_logo();
        show_page(0);
        player_team = driver_2;
        return;
    }
}
