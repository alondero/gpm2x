/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a5360.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "transport.h"
#include "sponsor.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern unsigned char race_button_set;
extern unsigned short helicopter_view_on;
extern unsigned short race_flags;
extern int page_choice_1;
extern short race_index;
extern int common_button_pictures;
extern int control_pictures;
extern short player_team;
extern int main_window;
extern short current_year;
extern int testing_costs[][21];
extern int control_count;
int no_key_action();
int count_assistants(unsigned int team, int role);
int find_driver(unsigned int team, unsigned int seat);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(int value, int x, int y, int width, int height);
int show_page(int flags);
int disable_control(int control);
int start_session(int session);
int plan_transport(void);
int draw_transport_page(void);
int transport_page_action(void);
int cost_of_transport(int team);
int allocate_race();
int clear_race_results(void);
int set_cursor(int cursor_id);
int wait_for_race();

void show_transport_page(void)
{
    int lowest;
    int trip_cost;
    int the_team;
    int team_4;
    int y_2;
    int x_2;
    int cars_2;
    unsigned int button_keys_6 [18];

    team_4 = 0;
    button_keys_6[0] = 0x31;
    button_keys_6[1] = 0x71;
    button_keys_6[2] = 0x32;
    button_keys_6[3] = 0x77;
    button_keys_6[4] = 0x33;
    button_keys_6[5] = 0x65;
    button_keys_6[6] = 0x34;
    button_keys_6[7] = 0x72;
    button_keys_6[8] = 0x35;
    button_keys_6[9] = 0x74;
    button_keys_6[10] = 0x36;
    button_keys_6[0xb] = 0x79;
    button_keys_6[0xc] = 0x37;
    button_keys_6[0xd] = 0x75;
    button_keys_6[0xe] = 0x38;
    button_keys_6[0xf] = 0x69;
    button_keys_6[0x10] = 0x39;
    button_keys_6[0x11] = 0x6f;
    if ((network.mode == 2) && (network.player != 0)) {
        SetTimer(main_window, 0x1e, 4000, (TIMERPROC)0x0);
    }
    page_choice_1 = 0;
    if (network.mode != 0) {
        page_choice_1 = (int)player_team;
    }
    else {
        allocate_race();
    }
    if ((network.mode != 0) && (network.player != 0)) {
        set_cursor(0x7f02);
        start_session(8);
        control_pictures = common_button_pictures;
        set_cursor(0x7f00);
    }
    if ((race_index == 0) && (current_year == 0x7cc)) {
        plan_transport();
    }
    for (; team_4 < 0xd; team_4 = team_4 + 1) {
        lowest = transport_plans[team_4].wanted[0];
        team_transport[team_4].available[0] = count_assistants(team_4, 4) + 1;
        if (team_transport[team_4].available[0] < lowest) {
            lowest = team_transport[team_4].available[0];
        }
        team_transport[team_4].taken[0] = lowest;
        lowest = transport_plans[team_4].wanted[1];
        team_transport[team_4].available[1] = count_assistants(team_4, 5) + 1;
        if (team_transport[team_4].available[1] < lowest) {
            lowest = team_transport[team_4].available[1];
        }
        team_transport[team_4].taken[1] = lowest;
        lowest = transport_plans[team_4].wanted[2];
        team_transport[team_4].available[2] = count_assistants(team_4, 6) + 1;
        if (team_transport[team_4].available[2] < lowest) {
            lowest = team_transport[team_4].available[2];
        }
        team_transport[team_4].taken[2] = lowest;
        cars_2 = 0;
        for (the_team = 0; the_team < 3; the_team = the_team + 1) {
            if (chassis[team_4][the_team].season_built != -1) {
                cars_2 = cars_2 + 1;
            }
        }
        lowest = transport_plans[team_4].wanted[3];
        if (find_driver(team_4, 2) != 0) {
            team_transport[team_4].available[3] = 3;
        }
        else {
            team_transport[team_4].available[3] = 2;
        }
        if (team_transport[team_4].available[3] < lowest) {
            lowest = team_transport[team_4].available[3];
        }
        team_transport[team_4].taken[3] = lowest;
        team_transport[team_4].available[4] = (short)cars_2;
        team_transport[team_4].taken[4] =
            min(transport_plans[team_4].wanted[4], cars_2);
        team_transport[team_4].available[5] = 100;
        team_transport[team_4].taken[5] =
            transport_plans[team_4].wanted[5];
        team_transport[team_4].sponsors = 0;
        team_transport[team_4].home_sponsor = 0;
        for (the_team = 0; the_team < 0x1a; the_team = the_team + 1) {
            if (sponsors[the_team].team == team_4) {
                ++team_transport[team_4].sponsors;
                if (sponsors[the_team].country == current_track.country) {
                    team_transport[team_4].home_sponsor = 1;
                }
            }
        }
        team_transport[team_4].hospitality = transport_plans[team_4].hospitality;
        team_transport[team_4].flags = 0;
        trip_cost = testing_costs[teams[team_4].home_country][current_track.country];
        team_transport[team_4].person_cost = (unsigned int)(trip_cost * 0x12) / 100 / 20;
        team_transport[team_4].car_cost = (unsigned int)(trip_cost * 0x36) / 100 / 3;
        team_transport[team_4].parts_cost = (unsigned int)(trip_cost * 0x1c) / 100 / 100;
        teams[team_4].transport_cost = 0;
    }
    page_choice_1 = -1;
    if (network.mode != 0) {
        if (teams[player_team].absent == 0) {
            page_choice_1 = (int)player_team;
        }
        else {
            wait_for_race();
            return;
        }
    }
    else {
        for (the_team = 0; the_team < 0xd; the_team = the_team + 1) {
            if (teams[the_team].absent != 0) {
                team_transport[the_team].flags = 1;
            }
            else {
                if (teams[the_team].control == 1) {
                    page_choice_1 = the_team;
                    the_team = 0xd;
                }
                else {
                    teams[the_team].transport_cost = cost_of_transport(the_team);
                }
            }
        }
    }
    if (page_choice_1 == -1) {
        clear_race_results();
        start_session(4);
    }
    else {
        helicopter_view_on = 0;
        race_flags = race_flags & 0xffef;
        race_button_set = 0;
        open_page((void *)draw_transport_page, (void *)transport_page_action, (void *)no_key_action);
        for (the_team = 0; the_team < 7; the_team = the_team + 1) {
            x_2 = 0x78;
            if (the_team >= 4) {
                if (the_team >= 6) {
                    y_2 = the_team * 0x14 + 0xa0;
                }
                else {
                    y_2 = the_team * 0x14 + 0x82;
                }
            }
            else {
                y_2 = the_team * 0x14 + 100;
            }
            add_control(0, "", x_2 + 0x82, y_2 - 2, 0, button_keys_6[the_team * 2], 0, 0, 8);
            add_control(0, "", x_2 + 0x6e, y_2 - 2, 0, button_keys_6[the_team * 2 + 1], 0, 0, 0x10);
            add_press_hotspot(0, x_2 - 10, y_2, 0x78, 0x10);
        }
        add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 7, 0);
        add_control(0, "", 500, 0x199, 2, 0x401b, 1, 9, 0);
        if (network.mode != 0) {
            disable_control(control_count - 1);
        }
        show_page(0);
    }
}
