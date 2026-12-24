/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00534030.

#include "network_state.h"
#include "text.h"
#include "packet.h"
#include "network.h"
#include "player_ready.h"

extern char app_title[];
extern int connection_window;
extern char received_machines[];
extern int dde_queue[];
extern int game_is_hosted;
extern int dde_teams_data;
extern int dde_answer_was_empty;
extern int dde_waiting;
extern int dde_wait_is_over;
extern int join_dialog;
extern int dde_request;
extern int dde_message_window;
extern int here_we_go_data;
extern int dde_queue_place;
extern int slave_leaving_string;
extern int dde_topic;
extern int team_names_used_string;
extern int dde_queue_machine[];
extern int team_name_string;
extern int teams_topic;
extern int freed_team;
extern int own_machine;
extern int known_machine_count;
extern char computer_name[];
extern int player_ready_string;
extern int joiner_string;
extern char dde_dialog_result;
extern int packet_topic;
extern int can_send_string;
extern int new_machine;
extern int host_dialog;
extern int test_connection_string;
extern char dde_topic_name[];
extern int here_we_go_topic;
extern int own_link_team;
extern char text_buffer[];
extern int app_instance;
extern unsigned char dde_is_ready;
extern char short_team_names[];
extern int link_machine_size;
extern int dde_connections;
extern int dde_role;
extern int dde_instance;
extern int dde_conversation;
extern int show_message_window();
extern int allocate();
extern int send_next_dde_packet();
extern int release();
extern int close_dde();
extern int find_free_machine();
extern int find_machine_by_conversation();
extern int find_machine();
extern int team_of_machine();
extern int list_free_teams();
extern int list_machines();
extern int receive_dde_packet();
extern int look_up_disconnected_machine();
extern int clear_machines();
extern int first_free_team();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
extern int __stdcall DdeCmpStringHandles(int, int);
extern int __stdcall DdeCreateDataHandle(int, int, int, int, int, int, int);
extern int __stdcall DdeGetData(int, int, int, int);
extern int __stdcall DdePostAdvise(int, int, int);
extern int __stdcall DdeQueryStringA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall lstrcmpA(int, int);
extern int memcpy();
extern int strcpy();
__declspec(dllimport) int wsprintfA();

int __stdcall dde_callback(int type, int format, int lparam, int topic, int item, int data, int data_1, int data_2)
{
    int this_result;
    int this_machine;
    char request[0x16];
    int machine_4;
    char title_4[200];
    char text[200];
    int f;
    int this_lparam;
    char the_asked_name[128];
    int this_wparam;

    switch ((unsigned int)type) {
    case 0x8080:
        dde_waiting = 0;
        if (data != 0) {
            dde_answer_was_empty = 0;
        }
        else {
            dde_answer_was_empty = 1;
        }
        break;
    case 0x20b0:
        if (DdeCmpStringHandles(item, team_names_used_string) == 0) {
            DdePostAdvise(dde_instance, dde_topic, teams_topic);
            return 0;
        }
        return 1;
    case 0x4010:
        if (format != 1) {
            return 0;
        }
        this_wparam = DdeGetData(data, 0, 0, 0);
        if (DdeCmpStringHandles(item, teams_topic) == 0) {
            switch (dde_request) {
            case 4:
                DdeGetData(data, (int)link_machines, link_machine_size << 2, 0);
                if (link_machines[0].name[0] == 0) {
                    strcpy((int)text, load_text(0x3b52));
                    strcpy((int)title_4, load_text(0x3b53));
                    dde_message_window = show_message_window((int)text, (int)title_4);
                    DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8048, -1, 0);
                    DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x8048, -1, 0);
                    close_dde(0, 0, 0, 0);
                    dde_role = 0;
                    dde_dialog_result = 0;
                    clear_machines();
                    EndDialog(join_dialog, 0);
                    return 0x8000;
                }
                list_free_teams(join_dialog);
                own_machine = find_machine((int)computer_name);
                network.player = link_machines[find_machine((int)computer_name)].player;
                own_link_team = team_of_machine(own_machine);
                player_ready.team = own_link_team;
                break;
            }
        }
        else {
            if (DdeCmpStringHandles(item, here_we_go_topic) == 0) {
                switch (dde_request) {
                case 4:
                    DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x8048, -1, 0);
                    EndDialog(join_dialog, 0);
                    break;
                }
            }
            else {
                if (allocate((int)&this_lparam, this_wparam) == 0) {
                    DdeGetData(data, this_lparam, this_wparam, 0);
                    PostMessageA(connection_window, 0x466, this_wparam, this_lparam);
                    release((int)&this_lparam);
                    receive_dde_packet(data);
                }
            }
        }
        return 0x8000;
    case 0x80c2:
        switch (dde_request) {
        case 7:
            dde_wait_is_over = 1;
            break;
        default:
            look_up_disconnected_machine(lparam);
            break;
        }
        break;
    case 0x1062:
        if (game_is_hosted == 0) {
            return 0;
        }
        new_machine = find_free_machine();
        link_machines[new_machine].player = *(char *)&new_machine;
        if (new_machine == 4) {
            return 0;
        }
        DdeQueryStringA(dde_instance, item, (int)the_asked_name, 0x80, 0);
        if (lstrcmpA((int)the_asked_name, app_title) != 0) {
            return 0;
        }
        DdeQueryStringA(dde_instance, topic, (int)the_asked_name, 0x80, 0);
        if (lstrcmpA((int)the_asked_name, (int)dde_topic_name) != 0) {
            return 0;
        }
        return 1;
    case 0x8072:
        dde_conversation = lparam;
        return 0;
    case 0x4090:
        if (format != 1) {
            return 0;
        }
        if (DdeCmpStringHandles(item, can_send_string) == 0) {
            DdeGetData(data, (int)&machine_4, 2, 0);
            send_next_dde_packet(machine_4);
            return 0x8000;
        }
        this_wparam = DdeGetData(data, 0, 0, 0);
        if (allocate((int)&this_lparam, this_wparam) == 0) {
            DdeGetData(data, this_lparam, this_wparam, 0);
            if (DdeCmpStringHandles(item, joiner_string) == 0) {
                new_machine = find_free_machine();
                strcpy((int)(link_machines[new_machine].name), this_lparam);
                link_machines[new_machine].conversation = lparam;
                freed_team = first_free_team();
                strcpy((int)(link_machines[new_machine].team_name), (int)(short_team_names + freed_team * 0xa));
                list_machines(host_dialog);
                list_free_teams(host_dialog);
                dde_connections++;
                PostMessageA(connection_window, 0x464, 0, lparam);
            }
            else {
                if (DdeCmpStringHandles(item, team_name_string) == 0) {
                    own_machine = find_machine_by_conversation(lparam);
                    wsprintfA((int)(link_machines[own_machine].team_name), this_lparam);
                    list_machines(host_dialog);
                    list_free_teams(host_dialog);
                    DdePostAdvise(dde_instance, dde_topic, teams_topic);
                }
                else {
                    if (DdeCmpStringHandles(item, player_ready_string) == 0) {
                        own_machine = find_machine(this_lparam);
                        link_machines[own_machine].difficulty = ((struct player_ready *)this_lparam)->difficulty;
                        link_machines[own_machine].team = ((struct player_ready *)this_lparam)->team;
                    }
                    else {
                        if (DdeCmpStringHandles(item, test_connection_string) == 0) {
                            if (dde_request == 2) {
                                return 0;
                            }
                        }
                        else {
                            if (DdeCmpStringHandles(item, slave_leaving_string) == 0) {
                                own_machine = find_machine(this_lparam);
                                memcpy((int)received_machines, (int)link_machines, 0x118);
                                known_machine_count = 0;
                                for (f = 0; f < 4; f++) {
                                    link_machines[f].conversation = 0;
                                    link_machines[f].name[0] = 0;
                                    if (f == own_machine) {
                                        continue;
                                    }
                                    strcpy((int)(link_machines[known_machine_count].name), (int)(received_machines + f * 0x46));
                                    link_machines[known_machine_count].conversation = *(int *)((received_machines + 20) + f * 0x46);
                                    strcpy((int)(link_machines[known_machine_count].team_name), (int)(received_machines + f * 0x46 + 0x18));
                                    link_machines[known_machine_count].player = *(char *)&known_machine_count;
                                    (known_machine_count)++;
                                }
                                dde_connections--;
                                list_machines(host_dialog);
                                list_free_teams(host_dialog);
                                DdePostAdvise(dde_instance, dde_topic, teams_topic);
                            }
                            else {
                                PostMessageA(connection_window, 0x466, this_wparam, this_lparam);
                                DdeGetData(data, (int)request, 0x16, 0);
                                this_machine = ((struct packet_header *)(request + 1))->player;
                                send_next_dde_packet(this_machine);
                                receive_dde_packet(data);
                            }
                        }
                    }
                }
            }
            release((int)&this_lparam);
            return 0x8000;
        }
        break;
    case 0x1030:
        return 1;
    case 0x2022:
        if (DdeCmpStringHandles(item, packet_topic) == 0) {
            if (lparam == 0) {
                break;
            }
            if (link_machines[dde_queue_machine[dde_queue_place]].conversation == lparam) {
                f = dde_queue_place;
                if (dde_is_ready != 0 && dde_queue[f] != 0) {
                    this_result = dde_queue[f];
                    dde_is_ready = 0;
                    return this_result;
                }
            }
        }
        else {
            if (DdeCmpStringHandles(item, teams_topic) == 0) {
                dde_teams_data = DdeCreateDataHandle(dde_instance, (int)link_machines, 0x118, 0, teams_topic, 1, 0);
                return dde_teams_data;
            }
            else {
                if (DdeCmpStringHandles(item, here_we_go_topic) == 0) {
                    dde_teams_data = DdeCreateDataHandle(dde_instance, here_we_go_data, 4, 0, here_we_go_topic, 1, 0);
                    return dde_teams_data;
                }
            }
        }
        break;
    case 0x8040:
        return 1;
    }
    return 0;
}
