/* Replaces src/game/functions/join_game_dialog.c.
 *
 * Changed: the original reads the local variable uninitialised before it has a value. The function that gets it
 * does nothing with it.
 */
#include "network.h"
#include "player_ready.h"

extern char join_dialog_master_name[];
extern int join_dialog_name_box;
extern int connection_window;
extern int dde_waiting;
extern int join_dialog;
extern int dde_request;
extern int slave_leaving_string;
extern int team_name_string;
extern char master_computer_name[];
extern int teams_topic;
extern char computer_name[];
extern int player_ready_string;
extern int chosen_team_row;
extern unsigned char dde_dialog_result;
extern int here_we_go_topic;
extern int difficulty_choice;
extern char short_team_names[];
extern int dde_role;
extern int dde_conversation;
extern int centre_window();
extern int show_waiting_notice();
extern int close_dde();
extern int list_free_teams();
extern int FUN_00536cd0();
extern int wait_for_messages();
extern int clear_machines();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall lstrlenA(int);
extern int sprintf();
extern int strcpy();

int __stdcall join_game_dialog(int handle, int message, int wparam, int lparam)
{
    char the_text[100];
    char text_2[100];
    int uninitialised = 0;

    switch (message) {
    case 2:
        if (link_machines[0].name[0] == 0) {
            break;
        }
        player_ready.difficulty = difficulty_choice;
        strcpy((int)player_ready.computer, (int)computer_name);
        DdeClientTransaction((int)&player_ready, 0x3f, dde_conversation, player_ready_string, 1, 0x4090, -1, 0);
        DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8048, -1, 0);
        if (dde_dialog_result != 0) {
            show_waiting_notice();
        }
        break;
    case 0x110:
        join_dialog = handle;
        dde_request = 4;
        centre_window(handle, connection_window);
        list_free_teams(handle);
        sprintf((int)join_dialog_master_name, "%s", (int)master_computer_name);
        join_dialog_name_box = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(join_dialog_name_box, (int)join_dialog_master_name);
        chosen_team_row = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
        chosen_team_row = SendDlgItemMessageA(handle, 0x3f5, 0x150, chosen_team_row, 0);
        return 1;
    case 0x111:
        switch (wparam) {
        case 0x3f5:
            switch ((unsigned int)lparam >> 0x10 & 0xffff) {
            case 1:
                chosen_team_row = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                chosen_team_row = SendDlgItemMessageA(handle, 0x3f5, 0x150, chosen_team_row, 0);
                FUN_00536cd0(uninitialised);
                player_ready.team = chosen_team_row;
                strcpy((int)text_2, (int)(short_team_names + chosen_team_row * 0xa));
                DdeClientTransaction((int)text_2, lstrlenA((int)text_2) + 5, dde_conversation, team_name_string, 1, 0x4090, -1, 0);
                break;
            }
            return 1;
        case 0x3f2:
            strcpy((int)the_text, (int)computer_name);
            dde_waiting = 1;
            DdeClientTransaction((int)the_text, lstrlenA((int)the_text) + 5, dde_conversation, slave_leaving_string, 1, 0x4090, -1, 0);
            wait_for_messages(0x7d0);
            DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x8048, -1, 0);
            DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x8048, -1, 0);
            close_dde(0, 0, 0, 0);
            dde_role = 0;
            dde_dialog_result = 0;
            clear_machines();
            dde_dialog_result = 0;
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
