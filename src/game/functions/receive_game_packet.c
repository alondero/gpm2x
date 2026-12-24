/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fceb0.

#include "packet.h"
#include "network_state.h"
#include "text.h"
#include "event.h"
#include "popup.h"
#include "transport.h"
#include "network.h"
#include "sponsor.h"
#include "result.h"
#include "window.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern char app_title[];
extern char no_key_action[];
extern char draw_team_drivers_page[];
extern char draw_pick_driver_to_hire_panel[];
extern char draw_pick_driver_to_view_panel[];
extern char draw_recruitment_panel[];
extern char draw_formula_one_drivers_panel[];
extern char draw_link_team_selection_panel[];
extern char draw_engine_contract_page[];
extern char draw_internals_page[];
extern char draw_pick_internal_part_panel[];
extern char draw_externals_page[];
extern char draw_part_shelf_panel[];
extern char draw_car_setup_page[];
extern char draw_race_page[];
extern char draw_pick_car_on_track_page[];
extern char draw_transport_page[];
extern char draw_scrutineering_page[];
extern char draw_qualifying_times_page[];
extern char draw_personnel_summary_page[];
extern char draw_high_scores_page[];
extern char draw_news_page[];
extern char draw_spares_contract_page[];
extern char draw_tyre_contract_page[];
extern char draw_fuel_contract_page[];
extern char draw_security_contract_page[];
extern char draw_supplier_offer_panel[];
extern char draw_start_lights_page[];
extern char draw_live_results_page[];
extern char draw_two_cars_page[];
extern char pit_choices_fixed[];
extern int unread_team_panel_flag;
extern char file_being_sent[];
extern int packet_count;
extern unsigned char players_at_announcement;
extern int race_list_owner;
extern unsigned char players_leaving;
extern int shared_save_kind;
extern int shared_saves_received;
extern int waiting_for_link_players;
extern unsigned char players_ready;
extern int players_after_race;
extern int players_before_race;
extern int events_to_run;
extern short race_team;
extern short focus_car;
extern short page_context;
extern unsigned char teams_received;
extern unsigned char players_on_results;
extern char player_focus_cars[];
extern char lap_positions[];
extern char car_incident[];
extern char player_at_announcement[];
extern short laps_to_run;
extern int car_out_count;
extern short race_view_on;
extern unsigned char session_type;
extern char coverage_flags[];
extern unsigned short race_flags;
extern int coverage_queue_length;
extern short two_cars_view_on;
extern char session_started;
extern short race_seat;
extern int page_draw;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char chosen_link_team;
extern char team_names[];
extern char season_number;
extern int panel_draw;
extern char text_buffer[];
extern short player_team;
extern char game_folder[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern short current_year;
extern int control_count;
extern int active_control;
extern int session_was_resumed;
extern int network_load_is_expected;
extern int race_page_is_opened_by_packet;
extern int link_is_blocked;
extern int pit_stops_expected;
extern int show_panel();
extern int close_panel();
extern int show_main_page();
extern int load_team_logo();
extern int palette_is_black();
extern int stop_link_timer();
extern int load_backdrop();
extern int save_screen();
extern int show_career_options_page();
extern int log_players();
extern int show_link_team_selection_panel();
extern int show_area();
extern int show_message(int, int, int, short);
extern int show_page();
extern int enable_control();
extern int clear_icon_bar();
extern int load_external_part_pictures();
extern int load_internal_part_pictures();
extern int show_pick_internal_part_panel();
extern int fitted_part();
extern int show_part_shelf_panel();
extern int fill_setup_fields();
extern int start_session();
extern int open_race_page();
extern int update_race_panel();
extern int show_pick_car_on_track_page();
extern int pick_car_on_track_page_action();
extern int resume_race_clock();
extern int start_race_clock();
extern int stop_race_clock();
extern int fade_to_black();
extern int announce_next_race();
extern int show_banned_teams_page();
extern int show_transport_page();
extern int show_qualifying_times_page();
extern int draw_session_times_page();
extern int save_or_load();
extern int resume_saved_session();
extern int play_commentary();
extern int change_engine();
extern int send_and_start_events();
extern int start_events();
extern int next_event();
extern int keep_ended_contracts();
extern int keep_stand_in_drivers();
extern int show_contract_changes();
extern int receive_event();
extern int show_career_end_page();
extern int find_ended_team();
extern int end_careers();
extern int show_own_career_end();
extern int receive_tag_packet();
extern int load_high_scores();
extern int insert_high_score();
extern int add_news();
extern int show_all_news();
extern int close_windows();
extern int hide_windows();
extern int store_window();
extern int push_window();
extern int pop_window();
extern int finish_link_wait();
extern int load_team_file();
extern int tell_players_leaving();
extern int leave_network_game();
extern int send_file();
extern int send_packet();
extern int notice_is_open();
extern int show_waiting_notice();
extern int show_notice();
extern int open_notice();
extern int close_notice();
extern int wait_for_network();
extern int set_baton_times();
extern int log_link_text();
extern int no_action();
extern int set_cursor();
extern int close_waiting_notice();
extern int send_save_choice();
extern int hold_input();
extern int release_input();
extern int refresh_race_pages();
extern int send_packet_250();
extern int begin_session();
extern int show_race_order_page();
extern int show_start_lights_page();
extern int focus_on_team();
extern int show_after_session();
extern int add_race_message();
extern int show_pit_stops();
extern int show_tv_report_panel();
extern int show_race_list_page();
extern int race_list_page_action();
extern int live_results_page_action();
extern int add_system_menu();
extern int share_waiting_cars();
extern int show_two_cars_page();
extern int send_watched_car_out();
extern int record_pit_time();
extern int receive_car_places();
extern int show_received_qualifying_times();
extern int show_received_failures();
extern int read_car_setup_bytes();
extern int send_race_panel();
extern int stop_race_list_timer();
extern int run_race_action();
extern int send_go_on();
extern int set_window_title();
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
__declspec(dllimport) int __stdcall Sleep(int);
__declspec(dllimport) int __stdcall _hwrite(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int memcpy();
extern int memset();
extern int sprintf();
extern int strchr();
extern int strcpy();

// Below the declarations, because above them it would change the operand order.
#include "coverage.h"
#include "lap.h"
#include "link_settings.h"
#include "message_type.h"
#include "settings.h"

// The data of a packet is read in one of two ways: message_bytes takes bytes, message_words takes integers.
// first, second_word and index hold its first three values; index also counts the loops.
void receive_game_packet(struct packet_header *packet, char *data)
{
    char warning_text[200];
    int bytes_sent;
    int unread_other;
    int event_file_handle;
    int event_count;
    int *message_words;
    int commentary[7];
    char full_path[200];
    int unread_result;
    int restore;
    int type_of_packet;
    int setup_team;
    int index;
    int page_choice_before;
    char unread_info;
    int car;
    int next_choice;
    int no_change;
    int sending_player;
    struct packet_header packet_copy;
    int race_page_on_main;
    unsigned char part_received;
    int the_player_name;
    struct lap_time *lap_total;
    int first;
    int *event_source;
    int silent;
    short *unread_numbers;
    int window_stored;
    int race_page_open;
    int kept_focus_car;
    struct packet_header packet_for_file;
    int growing_file;
    char arrived_file[200];
    char line_of_dashes[200];
    int second_word;
    int message_number;
    unsigned char *message_bytes;

    message_bytes = (unsigned char *)data;
    message_words = (int *)data;
    unread_numbers = (short *)data;
    type_of_packet = packet->type;
    bytes_sent = packet->size;
    race_page_open = 0;
    race_page_on_main = 0;
    if ((int)file_being_sent != 0) {
        sprintf((int)arrived_file, "%s\\%s", (int)game_folder, (int)file_being_sent);
    }
    refresh_race_pages();
    if (ui_mode == 0xb && (page_draw == (int)draw_race_page || windows[0].page_draw == (int)draw_race_page)) {
        race_page_open = 1;
        if (page_draw == (int)draw_race_page) {
            race_page_on_main = 1;
        }
    }
    switch (type_of_packet) {
    case MSG_CHAT_LINE:
        return;
    case SM_MSG_LOAD_FILE_PROMPT:
        no_action("SM_MSG_LOAD_FILE_PROMPT");
        if (network.player != 0 && notice_is_open() == 0) {
            show_waiting_notice();
        }
        return;
    case SM_MSG_LOAD_NET_FILE:
        switch (*message_bytes) {
        case 0:
        case 1:
        case 2:
            no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_AS_GIVEN");
        case 3:
            no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_FILE_FROM_MSG");
            packet_for_file = *packet;
            if (link_settings.folder[0] != 0) {
                packet_copy = *packet;
                packet_copy.type = message_bytes[1];
                sprintf((int)full_path, "%s%s", (int)link_settings.folder, message_bytes + 2);
                part_received = 0x80;
                receive_game_packet(&packet_copy, (int)full_path);
                if (page_draw != (int)draw_transport_page) {
                    close_notice();
                }
                return;
            }
            else {
                part_received = message_bytes[2];
                sprintf((int)full_path, "%s\\TempFile.Net", (int)game_folder, message_bytes + 2);
                if ((part_received & 0x7f) == 0) {
                    growing_file = _lcreat((int)full_path, 0);
                }
                else {
                    growing_file = _lopen((int)full_path, 1);
                    _llseek(growing_file, 0, 2);
                }
                _hwrite(growing_file, message_bytes + 3, packet->size - 3);
                _lclose(growing_file);
                Sleep(0x14);
            }
            if ((char)(part_received & 0x7f) == 3) {
                first = 2;
            }
            first = 3;
            if ((part_received & 0x80) != 0) {
                no_action("LAST PART OF FILE");
                close_waiting_notice();
                switch (*message_bytes) {
                case 0:
                    no_action("SM_MSG_LOAD_NET_FILE->NET_LOAD_START:get file");
                    save_or_load(0x400, (int)full_path);
                    player_team = network.player;
                    strcpy((int)(link_players[player_team].name), (int)(team_names + teams[player_team].name * 0x14));
                    load_team_logo();
                    resume_saved_session();
                    if (network.mode == 2) {
                        send_packet(SM_MSG_LOADED_GAME_START, 0, TO_HOST, 0, (int)&player_team, 2);
                    }
                    break;
                default:
                    packet_for_file.type = message_bytes[1];
                    receive_game_packet(&packet_for_file, (int)full_path);
                    if ((network.mode == 0x63 || network.mode == 1) && page_draw != (int)draw_transport_page) {
                        close_notice();
                    }
                }
            }
            break;
        }
        return;
    case SM_MSG_LOAD_START_FILE:
        no_action("SM_MSG_LOAD_START_FILE");
        save_or_load(0x400, message_bytes);
        player_team = network.player;
        strcpy((int)(link_players[player_team].name), (int)(team_names + teams[player_team].name * 0x14));
        waiting_for_link_players = 0;
        load_team_logo();
        resume_saved_session();
        clear_icon_bar();
        log_players();
        send_packet(SM_MSG_LOADED_GAME_START, 0, TO_HOST, 0, (int)&player_team, 2);
        return;
    case SM_MSG_LOADED_GAME:
    case SM_MSG_LOADED_GAME_MODAL:
    case SM_MSG_LOADED_GAME_QUEUE:
    case SM_MSG_LOADED_GAME_TYPE:
    case SM_MSG_LOADED_GAME_START:
        switch (type_of_packet) {
        case SM_MSG_LOADED_GAME:
            no_action("SM_MSG_LOADED_GAME");
            break;
        case SM_MSG_LOADED_GAME_START:
            no_action("SM_MSG_LOADED_GAME_START");
            break;
        case SM_MSG_LOADED_GAME_MODAL:
            no_action("SM_MSG_LOADED_GAME_MODAL");
            break;
        case SM_MSG_LOADED_GAME_QUEUE:
            no_action("SM_MSG_LOADED_GAME_QUEUE");
            break;
        case SM_MSG_LOADED_GAME_TYPE:
            no_action("SM_MSG_LOADED_GAME_TYPE");
            break;
        }
        players_ready++;
        if (players_ready == network.players) {
            send_packet_250();
            close_notice();
            switch (type_of_packet) {
            case SM_MSG_LOADED_GAME:
                send_save_choice(TO_OTHERS, 2, 0, 0);
                break;
            case SM_MSG_LOADED_GAME_MODAL:
            case SM_MSG_LOADED_GAME_START:
                send_go_on();
                break;
            case SM_MSG_LOADED_GAME_QUEUE:
                send_packet(MSG_ALL_LOADED_QUEUE, 0, TO_OTHERS, 0, (int)&player_team, 2);
                close_notice();
                player_team = network.player;
                load_team_logo();
                next_event();
                break;
            case SM_MSG_LOADED_GAME_TYPE:
                send_packet(MSG_ALL_LOADED_TYPE, 0, TO_EVERYONE, 0, message_bytes, 1);
                close_notice();
                break;
            }
            if (network.mode != 0 && network.mode == 2 && session_type != 0 && two_cars_view_on != 0) {
                start_race_clock();
            }
        }
        return;
    case MSG_WANTS_TO_LEAVE:
        players_leaving = 1;
        send_packet(MSG_PLAYER_IS_LEAVING, 0, TO_GUESTS, 0, message_bytes, 2);
        return;
    case MSG_PLAYER_IS_LEAVING:
        if (network.player != 0) {
            if (*message_bytes == network.player && message_bytes[1] == 1) {
                send_packet(MSG_LEFT_PROGRAM, 0, TO_HOST, 0, message_bytes, 2);
            }
            else {
                send_packet(MSG_LEFT_FOR_MENU, 0, TO_HOST, 0, message_bytes, 2);
            }
            if (*message_bytes != network.player) {
                if (*message_bytes != 0) {
                    show_message(main_window, load_text(0x3b50), app_title, 0);
                }
                else {
                    show_message(main_window, load_text(0x3b52), app_title, 0);
                }
            }
        }
        return;
    case MSG_LEFT_FOR_MENU:
    case MSG_LEFT_PROGRAM:
        players_leaving++;
        if (players_leaving == network.players) {
            leave_network_game();
            if (*message_bytes != network.player) {
                if (*message_bytes != 0) {
                    show_message(main_window, load_text(0x3b50), app_title, 0);
                }
                else {
                    show_message(main_window, load_text(0x3b52), app_title, 0);
                }
            }
            if (*message_bytes == network.player && message_bytes[1] != 0) {
                DestroyWindow(main_window);
            }
            else {
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
            }
        }
        return;
    case MSG_ALL_LOADED_TYPE:
        finish_link_wait(*message_bytes);
        return;
    case MSG_TEAM_CHOICE:
        if (panel_draw == (int)draw_link_team_selection_panel) {
            sending_player = *message_words;
            message_words++;
            if (network.player != sending_player) {
                chosen_link_team = *message_words;
                show_panel(0);
            }
        }
        return;
    case MSG_TEAM_CHOICE_TURN:
        if (*message_words == 0x64) {
            close_notice();
            unread_team_panel_flag = 0;
            show_link_team_selection_panel();
        }
        else {
            if (*message_words == 0xc8) {
            }
            else {
                if (network.player == *message_words) {
                    no_change = 0xc8;
                    send_packet(MSG_TEAM_CHOICE_TURN, 0, TO_OTHERS, 0, (int)&no_change, 4);
                }
                else {
                    next_choice = 0x64;
                    send_packet(MSG_TEAM_CHOICE_TURN, 0, TO_OTHERS, 0, (int)&next_choice, 4);
                    close_notice();
                    unread_team_panel_flag = 0;
                    show_link_team_selection_panel();
                }
            }
        }
        return;
    case MSG_RUNNING_CARS:
        first = *message_bytes;
        message_bytes++;
        for (index = 0; index < first; index++) {
            second_word = *message_bytes;
            message_bytes++;
            cars[second_word].qualifying_minutes = 0x270f;
            cars[second_word].best_lap_is_new = 0;
            cars[second_word].grid_slot = index;
            cars[second_word].status = STATUS_QUALIFYING;
        }
        if (page_draw == (int)draw_qualifying_times_page) {
            draw_session_times_page();
            show_area(0, 0, 0x280, 0x1cc);
        }
        return;
    case MSG_LOAD_NOTICE:
        message_number = *message_words;
        message_words++;
        unread_result = *message_words;
        message_words++;
        unread_other = *message_words;
        message_words++;
        close_notice();
        switch (message_number) {
        case 1:
            strcpy((int)warning_text, load_text(0x3b5d));
            break;
        case 2:
            strcpy((int)warning_text, load_text(0x3b5e));
            break;
        case 0xa:
            break;
        case 0xb:
            break;
        case 0xc:
            break;
        case 0xd:
            break;
        }
        show_message(main_window, (int)warning_text, app_title, 0);
        return;
    case MSG_ALL_LOADED_QUEUE:
        set_cursor(0x7f00);
        close_notice();
        send_and_start_events();
        return;
    case MSG_PLAYER_NUMBER:
        network.player = (unsigned char)packet->value;
        network.players = (unsigned int)(unsigned short)packet->value >> 8 & 0xff;
        network.mode = 2;
        link_players[network.player].is_host = 0;
        link_players[network.player].number = (unsigned char)packet->value;
        return;
    case MSG_PLAYER_NAMES:
        the_player_name = (int)message_bytes;
        log_link_text(load_text(0x3b93));
        for (index = 0; network.players > index; index++) {
            log_link_text(the_player_name);
            the_player_name = strchr(the_player_name, 0) + 1;
        }
        memset((int)line_of_dashes, 0x2d, 0xc6);
        log_link_text((int)line_of_dashes);
        return;
    case MSG_PACKET_SENT:
        if (packet->mark != 0) {
            switch (packet->value) {
            case MSG_LEFT_PROGRAM:
                stop_link_timer();
                leave_network_game();
                DestroyWindow(network.window);
                break;
            case MSG_LEFT_FOR_MENU:
                stop_link_timer();
                leave_network_game();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case MSG_HOST_LEFT_PROGRAM:
                leave_network_game();
                DestroyWindow(network.window);
                break;
            case MSG_HOST_LEFT:
                leave_network_game();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case MSG_PLAYER_LEAVES:
                stop_link_timer();
                hold_input();
                wait_for_network(0xbb8);
                link_is_blocked = 0;
                leave_network_game();
                wait_for_network(0x7d0);
                DestroyWindow(main_window);
                break;
            case MSG_HOST_RESTARTS:
                leave_network_game();
                if (palette_is_black() != 0) {
                    fade_to_black((int)no_key_action);
                }
                show_career_options_page();
                break;
            case 0xe:
                leave_network_game();
                DestroyWindow(network.window);
                break;
            case MSG_PLAYER_LEFT:
                leave_network_game();
                break;
            case MSG_TEAM_CHOICE_TURN:
                break;
            case MSG_CAREER_END:
            case MSG_LOAD_FAILED:
            case MSG_CAREERS_ENDED:
                leave_network_game();
                break;
            case MSG_LOAD_AFTER_SEASON:
                if (network.player == 0) {
                    close_notice();
                    if (find_ended_team() != -1) {
                        end_careers();
                    }
                    else {
                        announce_next_race();
                    }
                }
                break;
            }
        }
        return;
    case MSG_LOAD_GAME:
        close_notice();
        save_or_load(0x400, (int)arrived_file);
        player_team = network.player;
        load_team_logo();
        show_main_page();
        return;
    case MSG_CONTRACT_OFFER:
        memcpy((int)(&teams[*message_bytes].contracts[message_bytes[1]]), message_bytes + 2, 4);
        if (ui_mode == 0xb) {
            if (page_draw == (int)draw_personnel_summary_page) {
                show_page(0);
            }
        }
        else {
            if (ui_mode == 0xa && panel_draw == (int)draw_recruitment_panel) {
                show_panel(0);
            }
        }
        return;
    case MSG_CONTRACT:
        memcpy((int)(&teams[*message_bytes].contracts[message_bytes[1]]), message_bytes + 2, 0x34);
    case MSG_CONTRACT_AND_DRIVER:
        if (type_of_packet == MSG_CONTRACT_AND_DRIVER) {
            memcpy((int)(&drivers[*message_bytes]), message_bytes + 2, 0x34);
        }
        if (ui_mode == 0xb) {
            if (page_draw == (int)draw_personnel_summary_page || page_draw == (int)draw_team_drivers_page) {
                show_page(0);
            }
        }
        else {
            if (ui_mode == 0xa && (panel_draw == (int)draw_pick_driver_to_hire_panel || panel_draw == (int)draw_formula_one_drivers_panel || panel_draw == (int)draw_pick_driver_to_view_panel)) {
                show_panel(0);
            }
        }
        return;
    case MSG_SPONSOR:
        memcpy((int)(&sponsors[*message_bytes]), message_bytes + 2, 0x1a);
        return;
    case MSG_CAR_PLACES:
    case MSG_KEPT_CAR_PLACES:
        if (race_page_open != 0 && network_load_is_expected == 0) {
            restore = 0;
            if (race_page_on_main == 0 && push_window(0) != -1) {
                restore = 1;
            }
            receive_car_places(message_bytes);
            if (restore != 0) {
                pop_window();
            }
        }
        return;
    case MSG_HOST_RESTARTS:
    case MSG_LOAD_FAILED:
        show_message(main_window, load_text(0x3b1d), app_title, 0);
        tell_players_leaving();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case MSG_HOST_LEFT:
    case MSG_HOST_LEFT_PROGRAM:
        show_message(main_window, load_text(0x3b52), app_title, 0);
        leave_network_game();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case MSG_PLAYER_LEFT:
    case MSG_PLAYER_LEAVES:
        first = packet->player;
        { goto LAB_004fe386; }
        goto LAB_004fe386;
    LAB_004fe386:
        ;
        if (network.player == 0) {
            show_message(main_window, load_text(0x3b50), app_title, 0);
        }
        else {
            show_message(main_window, load_text(0x3b52), app_title, 0);
        }
        leave_network_game();
        if (palette_is_black() != 0) {
            fade_to_black((int)no_key_action);
        }
        show_career_options_page();
        return;
    case MSG_TEAM_TO_SAVE:
        if (network.mode == 0x63 || network.mode == 1) {
            load_team_file((int)arrived_file);
        }
        else {
            load_team_file(message_bytes);
        }
        shared_saves_received++;
        if (network.players <= shared_saves_received) {
            wait_for_network(0x5dc);
            send_go_on();
            close_notice();
            if (save_or_load(shared_save_kind, "") == 0) {
                send_save_choice(TO_GUESTS, 1, 0, 0);
            }
            wait_for_network(0x1f4);
        }
        return;
    case MSG_EVENTS:
        if (network.player != 0) {
            if (network.mode == 0x63 || network.mode == 1) {
                event_file_handle = _lopen((int)arrived_file, 0);
                _lread(event_file_handle, (int)&event_count, 4);
                _lread(event_file_handle, (int)events, 0xdc0);
                _lclose(event_file_handle);
            }
            else {
                event_source = (int *)data;
                event_count = *event_source;
                event_source++;
                memcpy((int)events, event_source, 0xdc0);
            }
            events_to_run = event_count;
        }
        else {
            start_events();
        }
        close_notice();
        return;
    case MSG_LOAD_BEFORE_EVENTS:
        if (network.player != 0) {
            if (network.mode == 0x63 || network.mode == 1) {
                strcpy((int)full_path, (int)arrived_file);
            }
            else {
                strcpy((int)full_path, message_bytes);
            }
            save_or_load(0x400, (int)full_path);
            player_team = network.player;
            load_team_logo();
            players_ready = 0;
            release_input();
            if (network.mode == 2) {
                send_packet(SM_MSG_LOADED_GAME_QUEUE, 0, TO_HOST, 0, (int)&player_team, 2);
            }
            else {
                set_cursor(0x7f00);
                close_notice();
                wait_for_network(0x1f4);
                send_and_start_events();
            }
        }
        else {
            if (network.mode == 2) {
                players_ready = 1;
            }
            else {
                player_team = network.player;
                load_team_logo();
                next_event();
            }
        }
        return;
    case MSG_LINE_PROGRESS:
        message_bytes++;
        first = *message_bytes;
        message_bytes++;
        index = *message_bytes;
        message_bytes++;
        teams[first].line_progress[index] = *message_bytes;
        message_bytes++;
        return;
    case MSG_NEW_PARTS:
        silent = *message_bytes;
        message_bytes++;
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        for (index = 0; index < 0x10; index++) {
            teams[first].part_owned[second_word][index] = *message_bytes;
            message_bytes++;
        }
        if (silent == 0 && ui_mode == 0xa && page_choice_3 == second_word) {
            if (panel_draw == (int)draw_pick_internal_part_panel) {
                close_panel(4);
                show_pick_internal_part_panel(page_choice_3);
            }
            else {
                if (panel_draw == (int)draw_part_shelf_panel) {
                    close_panel(4);
                    show_part_shelf_panel();
                }
            }
        }
        if (silent == 0 && player_team == first) {
            show_message(main_window, load_text(0x3b85), app_title, 0);
        }
        return;
    case MSG_LOAD_AND_RESUME:
    case MSG_HOST_LOADED_GAME:
    case MSG_LOAD_BEFORE_RACE:
    case MSG_LOAD_AFTER_RACE:
    case MSG_LOAD_AND_GO_ON:
    case MSG_LOAD_AFTER_SEASON:
        if (network.mode == 0x63 || network.mode == 1) {
            strcpy((int)full_path, (int)arrived_file);
        }
        else {
            strcpy((int)full_path, message_bytes);
        }
        save_or_load(0x400, (int)full_path);
        if (network.mode == 2) {
            players_ready = 0;
            open_notice(load_text(0x3b24), 1, 0);
            send_packet(SM_MSG_LOADED_GAME_TYPE, 0, TO_HOST, 0, (int)&type_of_packet, 4);
        }
        else {
            finish_link_wait(type_of_packet);
        }
        return;
    case MSG_TEAM_FILE:
        if (network.mode == 0x63 || network.mode == 1) {
            load_team_file((int)arrived_file);
        }
        else {
            load_team_file(message_bytes);
        }
        return;
    case MSG_TEAM_BEFORE_RACE:
        if (packet->player != 0) {
            if (network.mode == 0x63 || network.mode == 1) {
                load_team_file((int)arrived_file);
            }
            else {
                load_team_file(message_bytes);
            }
        }
        teams_received++;
        if (teams_received >= network.players) {
            for (index = 0; network.players > index; index++) {
                focus_on_team(index);
                player_focus_cars[index] = *(char *)&focus_car;
            }
            send_packet(MSG_START_SESSION, 0, TO_EVERYONE, 0, (int)&player_team, 2);
        }
        return;
    case MSG_STAGES_TO_PLAY:
        settings.stages_to_play = *data;
        return;
    case MSG_START_SESSION:
        set_baton_times(0x5a, 0xa);
        close_notice();
        start_session(4);
        return;
    case MSG_SHOW_PAGE:
        if (network_load_is_expected != 0) {
            return;
        }
        if (*message_words != PAGE_RACE_LIST) {
            close_notice();
        }
        if (pit_stops_expected != 0 && *message_words != PAGE_GO_ON) {
            return;
        }
        pit_stops_expected = 0;
        if (network.player == 0) {
            stop_race_clock();
        }
        switch (*message_words) {
        case PAGE_RACE:
            if (race_page_open == 0 && two_cars_view_on == 0 && (int)&cars[0] != 0) {
                first = network.player * 3;
                message_words++;
                cars[first].position = *message_words;
                message_words++;
                cars[first + 1].position = *message_words;
                message_words++;
                cars[first + 2].position = *message_words;
                message_words++;
                session_type = *message_words;
                open_race_page();
            }
            break;
        case PAGE_LIVE_RESULTS:
            close_windows();
            show_race_order_page();
            break;
        case PAGE_QUALIFYING_TIMES:
            close_windows();
            race_view_on = 0;
            if (palette_is_black() != 0) {
                fade_to_black((int)no_key_action);
            }
            show_qualifying_times_page(1);
            break;
        case PAGE_START_LIGHTS:
            close_windows();
            message_words++;
            first = *message_words;
            if (session_type <= first) {
                session_type = (char)first;
                show_start_lights_page();
            }
            break;
        case PAGE_PIT_STOPS:
            message_words++;
            session_started = *message_words;
            message_words++;
            first = *message_words;
            if (session_type <= first) {
                pit_stops_expected = 1;
                session_type = (char)first;
                message_words++;
                pit_choices_fixed[0] = *message_words;
                message_words++;
                pit_choices_fixed[1] = *message_words;
                message_words++;
                pit_choices_fixed[2] = *message_words;
                message_words++;
                first = *message_words;
                message_words++;
                second_word = *message_words;
                if ((race_flags & 0x10) != 0) {
                    message_words++;
                    race_flags = *message_words | 0x10;
                }
                else {
                    message_words++;
                    race_flags = *message_words;
                    race_flags = race_flags & 0xffef;
                }
                message_words++;
                session_was_resumed = *message_words;
                message_words++;
                cars[network.player * 3].state = *message_words;
                message_words++;
                cars[network.player * 3 + 1].state = *message_words;
                message_words++;
                cars[network.player * 3 + 2].state = *message_words;
                message_words++;
                cars[network.player * 3].lap = *message_words;
                message_words++;
                cars[network.player * 3 + 1].lap = *message_words;
                message_words++;
                cars[network.player * 3 + 2].lap = *message_words;
                hide_windows();
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                show_pit_stops(network.player, first, second_word);
            }
            break;
        case PAGE_SCRUTINEERING:
            if (page_draw == (int)draw_scrutineering_page) {
                break;
            }
            close_windows();
            message_words++;
            race_finishers.rows[0].car = *message_words;
            message_words++;
            race_finishers.rows[1].car = *message_words;
            message_words++;
            race_finishers.rows[2].car = *message_words;
            message_words++;
            fade_to_black((int)no_key_action);
            show_after_session();
            break;
        case PAGE_WAIT_FOR_PLAYER:
            message_words++;
            if (network.player != *message_words) {
                show_notice(load_text(0x3b24), 1, 0);
            }
            if (network.player == 0 && race_page_open != 0) {
                stop_race_clock();
            }
            break;
        case PAGE_WAIT_FOR_TEAM:
            message_words++;
            if (network.player != *message_words) {
                show_notice(load_text(0x3b24), 1, 0);
            }
            else {
                if (network.player != 0) {
                    show_notice(load_text(0x3b25), 1, 0);
                }
            }
            if (network.player == 0 && race_page_open != 0) {
                stop_race_clock();
            }
            break;
        case PAGE_GO_ON:
            if (network.player == 0 && (race_page_open != 0 || page_draw == (int)draw_two_cars_page || windows[0].page_draw == (int)draw_two_cars_page)) {
                resume_race_clock();
            }
            break;
        case PAGE_RACE_LIST:
            message_words++;
            first = *message_words;
            message_words++;
            second_word = *message_words;
            message_words++;
            send_race_panel(packet->player, first, second_word);
            break;
        case PAGE_WAIT:
            if (network.player == 0) {
                stop_race_clock();
            }
            show_notice(load_text(0x3b24), 1, 0);
            break;
        case PAGE_BANNED_TEAMS:
            show_banned_teams_page();
            break;
        case PAGE_TRANSPORT:
            show_transport_page();
            break;
        }
        if (page_draw == (int)draw_session_times_page && race_view_on == 0) {
            start_race_clock();
        }
        return;
    case MSG_CAR_SETUP:
        car = (int)&cars[*message_bytes];
        message_bytes++;
        read_car_setup_bytes(car, message_bytes);
        return;
    case MSG_SUPPLIER_OR_DRIVERS:
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        index = *message_bytes;
        message_bytes++;
        switch (second_word) {
        case 1:
            teams[first].tyre_supplier = (char)index;
            teams[first].tyre_races_left = *message_bytes;
            teams[first].tyre_races = teams[first].tyre_races_left;
            if (ui_mode == 0xb && page_draw == (int)draw_tyre_contract_page) {
                show_page(0);
            }
            break;
        case 2:
            teams[first].fuel_supplier = (char)index;
            teams[first].fuel_races_left = *message_bytes;
            teams[first].fuel_races = teams[first].fuel_races_left;
            if (ui_mode == 0xb && page_draw == (int)draw_fuel_contract_page) {
                show_page(0);
            }
            break;
        case 3:
            teams[first].parts_supplier = (char)index;
            teams[first].parts_races_left = *message_bytes;
            teams[first].parts_races = teams[first].parts_races_left;
            if (ui_mode == 0xb && page_draw == (int)draw_spares_contract_page) {
                show_page(0);
            }
            break;
        case 4:
            teams[first].security_adviser = (char)index;
            if (index != 5 && *message_bytes != 0) {
                teams[first].security_races_left = *message_bytes;
                teams[first].security_races = teams[first].security_races_left;
            }
            if (ui_mode == 0xb && page_draw == (int)draw_security_contract_page) {
                show_page(0);
            }
            break;
        case 5:
            change_engine(first, index);
            break;
        case 9:
            teams[first].engine_races_left = (char)index;
            if (ui_mode == 0xb && (page_draw == (int)draw_personnel_summary_page || page_draw == (int)draw_engine_contract_page)) {
                show_page(0);
            }
            break;
        case 8:
            teams[first].engine_seasons = 1;
            teams[first].engine = (char)index;
            if (ui_mode == 0xb && (page_draw == (int)draw_personnel_summary_page || page_draw == (int)draw_engine_contract_page)) {
                show_page(0);
            }
            break;
        case 6:
            for (index = 0; index < 0x4e; index++) {
                first = *message_bytes;
                message_bytes++;
                drivers[index].seat = first & 3;
                drivers[index].team = first >> 2;
            }
            if (ui_mode == 0xb && (page_draw == (int)draw_team_drivers_page || page_draw == (int)draw_personnel_summary_page)) {
                show_page(0);
            }
            else {
                if (ui_mode == 0xa) {
                    if (panel_draw != (int)draw_pick_driver_to_view_panel && panel_draw != (int)draw_formula_one_drivers_panel) {
                    }
                    show_panel(0);
                }
            }
            break;
        }
        if (ui_mode == 0xa && panel_draw == (int)draw_supplier_offer_panel && first != 5) {
            show_panel(0);
        }
        return;
    case MSG_PIT_STOP:
        index = *message_words;
        message_words++;
        first = *message_words;
        message_words++;
        second_word = *message_words;
        message_words++;
        if (index == 1) {
            record_pit_time(first, second_word);
        }
        cars[first].lap = *message_words;
        message_words++;
        cars[first].stop_counter = *message_words;
        message_words++;
        cars[first].stop_time = *message_words;
        message_words++;
        return;
    case MSG_QUALIFYING_TIMES:
        if (palette_is_black() != 0) {
            first = 1;
            fade_to_black((int)no_key_action);
        }
        else {
            first = 0;
        }
        if (page_draw != (int)draw_qualifying_times_page) {
            page_draw = (int)draw_qualifying_times_page;
            control_count = 0;
        }
        show_received_qualifying_times(data);
        add_system_menu();
        if (first != 0) {
            load_backdrop("dumgame.pcx", 0x104);
        }
        return;
    case MSG_FAILED_TO_QUALIFY:
        show_received_failures(data);
        return;
    case MSG_RACE_ORDER:
    case MSG_RETIREMENTS:
    case MSG_LIVE_RESULTS:
    case MSG_QUALIFYING_LIST:
    case MSG_CAR_LAP_TIMES:
    case MSG_LAP_CHART:
    case MSG_CAR_DATA:
    case MSG_CARS_ON_TRACK:
    case MSG_CAR_POSITIONS:
    case MSG_FASTEST_PIT_TIMES:
    case MSG_COVERAGE_LIST:
    case MSG_NEW_LAP_TIMES:
        kept_focus_car = focus_car;
        stop_race_list_timer();
        close_notice();
        race_list_owner = (char)*message_bytes;
        message_bytes++;
        if (type_of_packet == MSG_NEW_LAP_TIMES) {
            message_bytes++;
        }
        else {
            focus_car = *message_bytes;
            message_bytes++;
        }
        switch (type_of_packet) {
        case MSG_RACE_ORDER:
            laps_to_run = *message_bytes;
            message_bytes++;
            message_bytes++;
            for (index = 0; index < 0x27; index++) {
                cars[index].status = *message_bytes;
                message_bytes++;
                race_times[index].laps = *message_bytes;
                message_bytes++;
                race_times[index].time[MINUTES] = *message_bytes;
                message_bytes++;
                race_times[index].time[SECONDS] = *message_bytes;
                message_bytes++;
                race_times[index].time[FRACTION] = *message_bytes << 8;
                message_bytes++;
                race_times[index].time[FRACTION] = race_times[index].time[FRACTION] + *message_bytes;
                message_bytes++;
            }
            break;
        case MSG_RETIREMENTS:
            laps_to_run = *message_bytes;
            message_bytes++;
            message_bytes++;
            for (index = 0; index < 0x27; index++) {
                cars[index].status = *message_bytes;
                message_bytes++;
                cars[index].state = *message_bytes;
                message_bytes++;
                cars[index].lap = *message_bytes;
                message_bytes++;
                race_times[index].laps = cars[index].lap;
                car_incident[index] = *message_bytes;
                message_bytes++;
                race_times[index].time[MINUTES] = *message_bytes;
                message_bytes++;
                race_times[index].time[SECONDS] = *message_bytes;
                message_bytes++;
                race_times[index].time[FRACTION] = *message_bytes << 8;
                message_bytes++;
                race_times[index].time[FRACTION] = race_times[index].time[FRACTION] + *message_bytes;
                message_bytes++;
                race_times[index].team = cars[index].team;
                race_times[index].driver = cars[index].driver;
            }
            break;
        case MSG_LIVE_RESULTS:
            unread_info = *message_bytes;
            break;
        case MSG_QUALIFYING_LIST:
            for (index = 0; index < 0x27; index++) {
                cars[index].status = *message_bytes;
                message_bytes++;
                cars[index].best_lap_number = *message_bytes;
                message_bytes++;
                cars[index].lap = *message_bytes;
                message_bytes++;
                cars[index].best_minutes = *message_bytes;
                message_bytes++;
                cars[index].best_seconds = *message_bytes;
                message_bytes++;
                cars[index].best_fraction = *message_bytes << 8;
                message_bytes++;
                cars[index].best_fraction = cars[index].best_fraction + *message_bytes;
                message_bytes++;
                if (cars[index].best_fraction == 0x270f) {
                    cars[index].best_seconds = 0x270f;
                    cars[index].best_minutes = cars[index].best_seconds;
                }
            }
            break;
        case MSG_CAR_LAP_TIMES:
        case MSG_NEW_LAP_TIMES:
            cars[focus_car].lap = *message_bytes;
            message_bytes++;
            memcpy((int)(lap_times[focus_car]), message_bytes, bytes_sent - 3);
            if (type_of_packet == MSG_NEW_LAP_TIMES) {
                page_choice_before = page_choice_1;
                page_choice_1 = focus_car;
                show_page(0);
                set_cursor(0x7f00);
                page_choice_1 = page_choice_before;
                return;
            }
            break;
        case MSG_LAP_CHART:
            cars[focus_car].lap = *message_bytes;
            message_bytes++;
            memcpy((int)(lap_positions + focus_car * 0x5a), message_bytes, bytes_sent - 3);
            break;
        case MSG_CAR_DATA:
            focus_car = *message_bytes;
            message_bytes++;
            cars[focus_car].status = *message_bytes;
            message_bytes++;
            cars[focus_car].fuel_laps = *message_bytes;
            message_bytes++;
            cars[focus_car].lap_target = *message_bytes;
            message_bytes++;
            cars[focus_car].lap = *message_bytes;
            message_bytes++;
            cars[focus_car].race_hours = *message_bytes;
            message_bytes++;
            cars[focus_car].race_minutes = *message_bytes;
            message_bytes++;
            cars[focus_car].race_fraction = *message_bytes << 8;
            message_bytes++;
            cars[focus_car].race_fraction = cars[focus_car].race_fraction + *message_bytes;
            message_bytes++;
            cars[focus_car].pit_lap[0] = *message_bytes;
            message_bytes++;
            cars[focus_car].pit_lap[1] = *message_bytes;
            message_bytes++;
            cars[focus_car].pit_lap[2] = *message_bytes;
            message_bytes++;
            cars[focus_car].pit_lap[3] = *message_bytes;
            message_bytes++;
            car_incident[focus_car] = *message_bytes;
            message_bytes++;
            cars[focus_car].team = focus_car / 3;
            cars[focus_car].seat = focus_car % 3;
            memcpy((int)(chassis[cars[focus_car].team][cars[focus_car].seat].condition), message_bytes, 0x28);
            break;
        case MSG_CAR_POSITIONS:
            for (index = 0; index < 0x27; index++) {
                cars[index].state = *message_bytes;
                message_bytes++;
                cars[index].position = *message_bytes;
                message_bytes++;
            }
            update_race_panel(0x40, 1);
            return;
        case MSG_CARS_ON_TRACK:
            for (index = 0; index < 0x27; index++) {
                cars[index].state = *message_bytes;
                message_bytes++;
                cars[index].position = *message_bytes;
                message_bytes++;
                cars[index].status = *message_bytes;
                message_bytes++;
            }
            if (network.player != race_list_owner) {
                set_window_title(1);
            }
            if (windows[0].page_draw == (int)draw_race_page) {
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                show_pick_car_on_track_page();
            }
            return;
        case MSG_FASTEST_PIT_TIMES:
            memcpy((int)&fastest_pit_times, message_bytes, 0x30e);
            break;
        case MSG_COVERAGE_LIST:
            memcpy((int)coverage_flags, message_bytes - 2, 0x27);
            break;
        }
        if (network.player != race_list_owner && race_list_owner != -1) {
            set_window_title(1);
        }
        cars[focus_car].team = focus_car / 3;
        cars[focus_car].seat = focus_car % 3;
        page_choice_1 = type_of_packet - MSG_RACE_ORDER;
        show_race_list_page();
        focus_car = kept_focus_car;
        return;
    case MSG_CAR_ACTION:
    case MSG_KEPT_CAR_ACTION:
        if (network_load_is_expected == 0) {
            run_race_action(message_words);
        }
        return;
    case MSG_COVERAGE:
        memcpy((int)coverage_flags, message_bytes, 0x27);
        return;
    case MSG_TEAM_CARS:
        if ((int)&cars[0] != 0 && network_load_is_expected == 0) {
            setup_team = *message_bytes;
            message_bytes++;
            message_bytes = (unsigned char *)read_car_setup_bytes((int)&cars[setup_team * 3], message_bytes);
            message_bytes = (unsigned char *)read_car_setup_bytes((int)&cars[setup_team * 3 + 1], message_bytes);
            message_bytes = (unsigned char *)read_car_setup_bytes((int)&cars[setup_team * 3 + 2], message_bytes);
        }
        return;
    case MSG_ALL_POSITIONS:
        for (index = 0; index < 0x1a; index++) {
            cars[*message_bytes].position = index;
            message_bytes++;
        }
        update_race_panel(0x40, 1);
        return;
    case MSG_POSITIONS:
        first = *message_bytes;
        message_bytes++;
        for (index = 0; index < first; index++) {
            second_word = *message_bytes;
            message_bytes++;
            cars[second_word].position = *message_bytes;
            message_bytes++;
        }
        update_race_panel(0x40, 1);
        return;
    case MSG_RACE_TEXT:
        first = *message_bytes;
        switch (first) {
        case 0:
            break;
        case 1:
            if (race_view_on == 0 || two_cars_view_on != 0) {
                return;
            }
            break;
        }
        show_message(main_window, message_bytes + 2, strchr(message_bytes + 2, 0) + 1, message_bytes[1]);
        return;
    case MSG_DRIVER_ATTRIBUTE:
        first = *message_words;
        message_words++;
        second_word = *message_words;
        message_words++;
        index = *message_words;
        message_words++;
        if ((index < 0 && (&drivers[first].character)[second_word] < index) || index > 0x64) {
            index = 0;
        }
        else {
            if (index > 0 && (&drivers[first].character)[second_word] > 4 - index) {
                index = 4 - (&drivers[first].character)[second_word];
            }
        }
        (&drivers[first].character)[second_word] = (&drivers[first].character)[second_word] + index;
        if ((&drivers[first].character)[second_word] < 0 || (&drivers[first].character)[second_word] > 0xa) {
            (&drivers[first].character)[second_word] = 0;
        }
        else {
            if ((&drivers[first].character)[second_word] > 4) {
                (&drivers[first].character)[second_word] = 4;
            }
        }
        return;
    case MSG_RACE_MESSAGE:
        add_race_message(message_bytes);
        return;
    case MSG_RACE_DRIVERS:
        for (index = 0; index < 0xe; index++) {
            teams[index].race_driver[0] = *message_bytes;
            message_bytes++;
            teams[index].race_driver[1] = *message_bytes;
            message_bytes++;
            teams[index].race_driver[2] = *message_bytes;
            message_bytes++;
        }
        return;
    case MSG_ON_RESULTS:
        players_on_results++;
        if (players_on_results >= network.players) {
            send_packet(MSG_ALL_ON_RESULTS, 0, TO_EVERYONE, 0, (int)&player_team, 2);
        }
        return;
    case MSG_ALL_ON_RESULTS:
        close_notice();
        begin_session(0);
        return;
    case MSG_WATCHED_CAR_OUT:
        first = race_seat;
        second_word = race_team;
        index = focus_car;
        race_seat = *message_bytes;
        message_bytes++;
        race_team = *message_bytes;
        message_bytes++;
        focus_car = race_team * 3 + race_seat;
        send_watched_car_out();
        focus_car = index;
        race_team = second_word;
        race_seat = first;
        return;
    case MSG_TV_EVENTS:
        if (race_page_open != 0) {
            coverage_queue_length = *message_words;
            message_words++;
            for (index = 0; index < coverage_queue_length; index++) {
                tv_events[index].kind = *message_words;
                message_words++;
                tv_events[index].car = *message_words;
                message_words++;
                tv_events[index].other_car = *message_words;
                message_words++;
            }
            show_tv_report_panel();
        }
        return;
    case MSG_WAITING_CARS:
        if (race_page_open != 0) {
            window_stored = 0;
            first = 0xc;
            car_out_count = *message_bytes;
            message_bytes++;
            for (index = 0; car_out_count > index; index++) {
                memcpy((int)(&cars_out[index]), message_bytes, first);
                message_bytes += first;
            }
            if (race_page_on_main == 0 && push_window(0) != -1) {
                window_stored = 1;
            }
            share_waiting_cars();
            if (window_stored != 0) {
                pop_window();
            }
        }
        return;
    case MSG_LAP_TIMES:
        if (network_load_is_expected == 0) {
            for (index = 0; index < 0x27; index++) {
                cars[index].position = 0x27;
                cars[index].status = STATUS_NOT_RUNNING;
            }
            first = *message_bytes;
            message_bytes++;
            for (index = 0; index < first; index++) {
                second_word = *message_bytes;
                message_bytes++;
                cars[second_word].laps_since_pit = *message_bytes;
                message_bytes++;
                cars[second_word].lap = *message_bytes;
                message_bytes++;
                cars[second_word].state = *message_bytes;
                message_bytes++;
                cars[second_word].status = STATUS_RACE;
                cars[second_word].position = index;
                lap_total = &race_time_at_lap[second_word][cars[second_word].lap - 1];
                lap_total->hours = *message_bytes;
                message_bytes++;
                lap_total->minutes = *message_bytes;
                message_bytes++;
                lap_total->seconds = *message_bytes;
                message_bytes++;
                lap_total->fraction = *message_bytes;
                message_bytes++;
                lap_total->fraction = *message_bytes << 8 | lap_total->fraction;
                message_bytes++;
            }
        }
        if (two_cars_view_on != 0) {
            update_race_panel(2, 1);
        }
        else {
            show_two_cars_page();
        }
        return;
    case MSG_NEWS:
        first = *message_words;
        message_words++;
        second_word = *message_words;
        message_words++;
        index = *message_words;
        message_words++;
        add_news(first, second_word, index);
        if (ui_mode == 0xb && page_draw == (int)draw_news_page) {
            page_context = 0;
            show_all_news(page_choice_1);
        }
        return;
    case MSG_COMMENTARY:
        for (first = 0; first < 7; first++) {
            commentary[first] = *message_words;
            message_words++;
        }
        play_commentary(commentary[0], commentary[1] | 6, commentary[2], commentary[3], commentary[4], commentary[5], commentary[6]);
        return;
    case MSG_EVENT:
        receive_event(message_words);
        return;
    case MSG_ENDED_CONTRACTS:
        keep_ended_contracts(message_words, bytes_sent);
        return;
    case MSG_STAND_IN_DRIVERS:
        keep_stand_in_drivers(message_words, bytes_sent);
        show_contract_changes();
        return;
    case MSG_TEAM_DETAILS:
        first = *message_words;
        message_words++;
        current_year = *message_words;
        message_words++;
        season_number = *message_words;
        message_words++;
        teams[first].engine = *message_words;
        message_words++;
        teams[first].cash = *message_words;
        message_words++;
        teams[first].chassis_percent = *message_words;
        message_words++;
        teams[first].chassis_work_needed = *message_words;
        message_words++;
        teams[first].chassis_work = *message_words;
        message_words++;
        teams[first].chassis_year = *message_words;
        message_words++;
        for (index = 0; index < 3; index++) {
            chassis[first][index].engine_fitted = *message_words;
            message_words++;
            chassis[first][index].season_built = *message_words;
            message_words++;
        }
        return;
    case MSG_READY_FOR_RACE:
        players_before_race++;
        if (network.players == players_before_race) {
            close_notice();
            sprintf((int)full_path, "%s\\SaveGame.GPS", (int)game_folder);
            save_or_load(1, (int)full_path);
            send_file(TO_EVERYONE, (int)full_path, MSG_LOAD_BEFORE_RACE);
        }
        return;
    case MSG_READY_AFTER_RACE:
        players_after_race++;
        if (network.players == players_after_race) {
            close_notice();
            sprintf((int)full_path, "%s\\SaveGame.GPS", (int)game_folder);
            save_or_load(1, (int)full_path);
            send_file(TO_EVERYONE, (int)full_path, MSG_LOAD_AFTER_RACE);
        }
        return;
    case MSG_READY_AFTER_SEASON:
        players_after_race++;
        if (network.players == players_after_race) {
            close_notice();
            sprintf((int)full_path, "%s\\SaveGame.GPS", (int)game_folder);
            save_or_load(1, (int)full_path);
            send_file(TO_EVERYONE, (int)full_path, MSG_LOAD_AFTER_SEASON);
        }
        return;
    case MSG_FITTED_PARTS:
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        for (index = 0; index < 0x13; index++) {
            fitted_part(first, second_word, index, *(unsigned char *)(message_bytes++), 1);
            chassis[first][second_word].condition[index] = *message_bytes;
            message_bytes++;
        }
        teams[first].cash = *(int *)message_bytes;
        if (page_choice_1 == first && page_choice_2 == second_word) {
            if (page_draw == (int)draw_internals_page) {
                load_internal_part_pictures();
            }
            else {
                if (page_draw == (int)draw_externals_page) {
                    load_external_part_pictures();
                }
            }
            show_page(0);
        }
        return;
    case MSG_BACK_TO_RACE:
        set_window_title(0);
        race_page_is_opened_by_packet = 1;
        if (page_draw == (int)draw_live_results_page) {
            page_context = 1;
            active_control = 1;
            live_results_page_action();
        }
        else {
            if (page_draw == (int)draw_pick_car_on_track_page) {
                active_control = 1;
                pick_car_on_track_page_action();
            }
            else {
                active_control = 1;
                race_list_page_action();
            }
        }
        race_page_is_opened_by_packet = 0;
        return;
    case MSG_HIGH_SCORE:
        load_high_scores();
        insert_high_score(message_bytes);
        if (page_draw == (int)draw_high_scores_page) {
            show_page(0);
        }
        return;
    case MSG_WING_ANGLES:
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        chassis[first][second_word].front_wing = *message_bytes;
        message_bytes++;
        chassis[first][second_word].rear_wing = *message_bytes;
        message_bytes++;
        if (ui_mode == 0xb && page_draw == (int)draw_car_setup_page && page_choice_1 == first && page_choice_2 == second_word) {
            fill_setup_fields();
            show_page(0);
        }
        return;
    case MSG_CAR_STATE:
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        cars[first].state = second_word;
        return;
    case MSG_TYRE_PRESSURE:
        first = *message_words;
        message_words++;
        second_word = *message_words;
        message_words++;
        chassis[first][second_word].tyre_pressure = *message_words;
        message_words++;
        if (ui_mode == 0xb && page_draw == (int)draw_car_setup_page && page_choice_1 == first && page_choice_2 == second_word) {
            fill_setup_fields();
            show_page(0);
        }
        return;
    case MSG_GEAR_RATIOS:
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        chassis[first][second_word].gears = *message_bytes;
        message_bytes++;
        for (index = 0; index < 7; index++) {
            chassis[first][second_word].gear_ratio[index] = *message_bytes;
            message_bytes++;
        }
        if (ui_mode == 0xb && page_draw == (int)draw_car_setup_page && page_choice_1 == first && page_choice_2 == second_word) {
            fill_setup_fields();
            show_page(0);
        }
        return;
    case MSG_CAREER_END:
        show_own_career_end(message_words);
        return;
    case MSG_DIFFICULTY:
        first = *message_bytes;
        message_bytes++;
        teams[first].difficulty = *message_bytes;
        message_bytes++;
        return;
    case MSG_LOAD_IS_COMING:
        network_load_is_expected = 1;
        return;
    case MSG_SETUP_KNOWN:
        first = *message_bytes;
        message_bytes++;
        second_word = *message_bytes;
        message_bytes++;
        for (index = 0; index < 6; index++) {
            teams[first].setup_is_known[index][second_word] = *message_bytes;
            message_bytes++;
        }
        return;
    case MSG_PACKETS_ANSWERED:
        packet_count = 0;
        close_notice();
        return;
    case MSG_START_TIMER:
        if (network.mode == 2 && network.player != 0) {
            SetTimer(main_window, 0x1e, 0xfa0, 0);
        }
        return;
    case MSG_STOP_TIMER:
        KillTimer(main_window, 0x1e);
        return;
    case MSG_AT_ANNOUNCEMENT:
        player_at_announcement[packet->player] = 1;
        players_at_announcement++;
        if (players_at_announcement == network.players) {
            enable_control(1, 1);
            store_window(0, main_window);
        }
        return;
    case MSG_CAREERS_ENDED:
        leave_network_game();
        show_career_end_page();
        return;
    case MSG_SESSION_STARTED:
        session_started = *message_words;
        if (session_started != 0 && page_draw == (int)draw_start_lights_page) {
            open_race_page();
        }
        return;
    case MSG_TRANSPORT_PLAN:
        first = *unread_numbers;
        unread_numbers++;
        memcpy((int)(transport_plans[first].wanted), unread_numbers, 0xe);
        return;
    case MSG_TAG_INPUT:
    case MSG_TAG_PLAYERS:
        receive_tag_packet(message_words);
        return;
    case MSG_BACKDROP:
        if (network.mode == 0x63 || network.mode == 1) {
            load_backdrop((int)arrived_file, 0);
        }
        else {
            load_backdrop(message_bytes, 0);
        }
        save_screen();
        show_page(0);
        return;
    }
}
