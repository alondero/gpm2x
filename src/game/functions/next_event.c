/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004c3df0.

#include "network_state.h"
#include "event.h"
#include "team.h"
#include "message_type.h"
#include "settings.h"

extern int players_after_race;
extern unsigned char event_count;
extern int players_before_race;
extern unsigned char event_index;
extern int events_to_run;
extern short page_context;
extern int page_choice_1;
extern short race_index;
extern unsigned char season_number;
extern int control_pictures;
extern short player_team;
extern char game_folder[];
extern int page_subject;
extern int page_button_pictures;
extern int main_window;
extern int load_file();
extern int show_main_page();
extern int load_team_logo();
extern int show_illegal_car_letter_page();
extern int load_icon_bar();
extern int start_time_limit();
extern int show_engine_contract_page();
extern int show_finance_page();
extern int add_to_ledger();
extern int announce_next_race();
extern int go_to_race();
extern int save_or_load();
extern int play_music();
extern int start_new_season();
extern int keep_season_history();
extern int show_fia_notice_page();
extern int record_race_result();
extern int give_champion_numbers();
extern int count_down_driver_contracts();
extern int finish_career();
extern int find_ended_team();
extern int show_contract_expired_panel();
extern int open_buy_parts_page();
extern int buy_missing_chassis();
extern int check_first_team_parts();
extern int load_new_mail_page();
extern int show_achievement_page();
extern int show_high_scores_page();
extern int show_race_news();
extern int show_all_news();
extern int show_race_results_page();
extern int show_drivers_championship_page();
extern int show_constructors_championship_page();
extern int show_results_roll_page();
extern int show_drivers_podium_page();
extern int show_teams_podium_page();
extern int show_season_end_page();
extern int show_drivers_roll_page();
extern int show_teams_roll_page();
extern int show_calendar_roll_page();
extern int show_spares_contract_page();
extern int show_tyre_contract_page();
extern int show_fuel_contract_page();
extern int show_security_contract_page();
extern int send_file();
extern int send_packet();
extern int show_waiting_notice();
extern int send_packet_251();
__declspec(dllimport) int __stdcall KillTimer(int, int);
extern int sprintf();

void next_event(void)
{
    int the_kind;
    int flag_a;
    int other_team;
    char the_name[240];
    int this_flag;
    int next_2;

    flag_a = 0;
    event_index++;
    if (event_index >= event_count) {
        player_team = 0;
        load_team_logo();
        if (event_index == 0) {
            next_2 = 1;
        }
        else {
            next_2 = events[event_index - 1].next;
        }
        page_context = 0;
        switch (next_2) {
        case 1:
            if (network.mode != 0 && network.player != 0) {
            }
            else {
                for (other_team = 0; other_team < 0xd; other_team++) {
                    if (teams[other_team].control == 1 && (teams[other_team].cash <= 0 || season_number == 0xa || (season_number == 3 && teams[0].scenario != 0))) {
                        teams[other_team].control = 5;
                    }
                }
            }
            if (network.mode == 0 && find_ended_team() != -1) {
                finish_career();
            }
            else {
                if (network.mode != 0) {
                }
                else {
                    if (find_ended_team() == -1) {
                        announce_next_race();
                    }
                }
                if (network.mode != 0) {
                    show_waiting_notice();
                    send_packet(MSG_READY_AFTER_SEASON, 0, TO_HOST, 0, (int)&race_index, 1);
                    if (network.mode == 2 && network.player != 0) {
                        KillTimer(main_window, 0x1e);
                    }
                }
            }
            break;
        case 0:
            start_time_limit();
            if (network.mode != 0) {
                player_team = network.player;
            }
            check_first_team_parts();
            show_main_page();
            break;
        case 2:
            load_icon_bar();
            page_choice_1 = 0;
            go_to_race();
            break;
        }
    }
    else {
        player_team = events[event_index].team;
        load_team_logo();
        page_context = 0xa;
        control_pictures = page_button_pictures;
        load_file("continue.edy", control_pictures, 0x14a0);
        this_flag = 0;
        if (network.mode != 0 && network.player != player_team) {
            this_flag = 1;
        }
        the_kind = events[event_index].kind;
        switch (the_kind) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (events[event_index].values[0] == 0x64) {
                if (network.mode != 0 && network.player != 0) {
                }
                else {
                    record_race_result();
                }
                flag_a = 1;
                if (network.mode != 0 && network.player == 0) {
                    sprintf((int)the_name, "%s\\SaveGame.GPS", (int)game_folder);
                    save_or_load(1, (int)the_name);
                    send_file(TO_EVERYONE, (int)the_name, MSG_LOAD_BEFORE_EVENTS);
                    flag_a = 0;
                    players_before_race = 0;
                    players_after_race = 0;
                }
            }
            else {
                if (this_flag != 0 && the_kind == 2) {
                    flag_a = 1;
                }
                else {
                    show_fia_notice_page();
                }
            }
            break;
        case 0xa:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_illegal_car_letter_page(0xa);
            }
            break;
        case 6:
            if ((settings.game_options & 0x40) != 0) {
                show_drivers_championship_page();
            }
            else {
                flag_a = 1;
            }
            break;
        case 7:
            if ((settings.game_options & 0x80) != 0) {
                show_constructors_championship_page();
            }
            else {
                flag_a = 1;
            }
            break;
        case 8:
            show_race_results_page();
            break;
        case 0xc:
            show_results_roll_page();
            break;
        case 9:
            if (events[event_index].values[0] == 0) {
                if ((settings.game_options & 0x10) != 0) {
                    show_all_news(0);
                }
                else {
                    flag_a = 1;
                }
            }
            else {
                show_race_news();
            }
            break;
        case 0x14:
            if ((settings.game_options & 0x20) != 0) {
                if (this_flag != 0) {
                    flag_a = 1;
                }
                else {
                    load_new_mail_page();
                }
            }
            else {
                flag_a = 1;
            }
            break;
        case 0x11:
            if (network.mode != 0 && network.player != 0) {
                flag_a = 1;
            }
            else {
                count_down_driver_contracts();
                flag_a = 1;
                if (race_index == 0) {
                    give_champion_numbers();
                }
            }
            break;
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
            show_contract_expired_panel();
            break;
        case 0x13:
            page_subject = teams[player_team].engine;
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_engine_contract_page();
            }
            break;
        case 0x12:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_fuel_contract_page();
            }
            break;
        case 0x15:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                open_buy_parts_page();
            }
            break;
        case 0x16:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_tyre_contract_page();
            }
            break;
        case 0x23:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_spares_contract_page();
            }
            break;
        case 0x24:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_security_contract_page();
            }
            break;
        case 0x17:
            show_drivers_podium_page();
            break;
        case 0x18:
            show_teams_podium_page();
            break;
        case 0x1b:
            show_season_end_page();
            for (other_team = 0; other_team < 0xd; other_team++) {
                keep_season_history(other_team);
            }
            break;
        case 0x19:
            show_drivers_roll_page();
            break;
        case 0x1d:
            show_teams_roll_page();
            break;
        case 0x21:
            if (events[event_index].values[0] == 0x64) {
                for (next_2 = 0; next_2 < 0xd; next_2++) {
                    add_to_ledger(next_2, 1, 0);
                }
                flag_a = 1;
            }
            else {
                if (this_flag != 0) {
                    flag_a = 1;
                }
                else {
                    show_finance_page();
                }
            }
            break;
        case 0x1e:
            show_calendar_roll_page();
            break;
        case 0x1f:
            play_music(0x22, 0);
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                show_achievement_page();
            }
            break;
        case 0x26:
            show_high_scores_page();
            break;
        case 0x64:
            if (network.mode != 0 && network.player != 0) {
            }
            else {
                start_new_season();
            }
            if (network.mode != 0) {
                show_waiting_notice();
                send_packet_251();
                send_packet(MSG_READY_FOR_RACE, 0, TO_HOST, 0, (int)&race_index, 1);
            }
            else {
                flag_a = 1;
            }
            break;
        case 0x22:
            if (this_flag != 0) {
                flag_a = 1;
            }
            else {
                buy_missing_chassis();
            }
            break;
        }
        events_to_run++;
        if (flag_a == 1) {
            next_event();
        }
    }
}
