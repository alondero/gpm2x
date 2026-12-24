/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005370e0.

#include "text.h"
#include "link_settings.h"

extern char app_title[];
extern char join_game_dialog[];
extern int connection_window;
extern int master_answered;
extern int master_name_length;
extern int dde_instance_handle;
extern int dde_waiting;
extern int master_name_dialog;
extern int dde_request;
extern int team_names_used_string;
extern char master_name_title[];
extern char team_name_string[];
extern char master_computer_name[];
extern int join_dialog_proc;
extern int teams_topic;
extern char computer_name[];
extern int joiner_string;
extern char dde_dialog_result;
extern int packet_topic;
extern int test_connection_string;
extern int kept_cursor;
extern int here_we_go_topic;
extern char text_buffer[];
extern int app_instance;
extern int dde_role;
extern int dde_conversation;
extern int centre_window();
extern int connect_dde();
extern int wait_for_messages();
extern int remove_window_menu();
extern int add_window_menu();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
extern int __stdcall DdeDisconnect(int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EnableWindow(int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadCursorA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetClassLongA(int, int, int);
__declspec(dllimport) int __stdcall SetCursor(int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall lstrlenA(int);
extern int sprintf();
extern int strcpy();

int __stdcall ask_master_name_dialog(int handle, int message, int wparam, int lparam)
{

    switch (message) {
    case 0x110:
        centre_window(handle, connection_window);
        master_name_dialog = handle;
        dde_request = 7;
        SetWindowTextA(handle, app_title);
        SetWindowTextA(GetDlgItem(handle, 0x3f0), (int)link_settings.master_computer);
        SetFocus(GetDlgItem(handle, 0x3f0));
        return 0;
    case 0x111:
        switch (wparam) {
        case 1:
            master_name_length = SendDlgItemMessageA(handle, 0x3f0, 0xe, 0, 0) + 1;
            SendDlgItemMessageA(handle, 0x3f0, 0xd, (unsigned short)master_name_length, (int)master_computer_name);
            *(char *)((team_name_string + 15) + master_name_length) = 0;
            if (*(char *)master_computer_name == 0) {
                MessageBoxA(handle, load_text(0x3e96), app_title, 0x2000);
                break;
            }
            dde_conversation = connect_dde((int)master_computer_name);
            kept_cursor = SetCursor(LoadCursorA(0, 0x7f02));
            SetClassLongA(handle, -0xc, LoadCursorA(0, 0x7f02) & 0xffff);
            sprintf((int)master_name_title, load_text(0x3e97), (int)master_computer_name);
            SetWindowTextA(handle, (int)master_name_title);
            EnableWindow(GetDlgItem(handle, 1), 0);
            EnableWindow(GetDlgItem(handle, 2), 0);
            remove_window_menu(handle);
            dde_waiting = 1;
            DdeClientTransaction((int)computer_name, lstrlenA((int)computer_name) + 1, dde_conversation, test_connection_string, 1, 0x4090, -1, 0);
            master_answered = wait_for_messages(0x4e20);
            SetCursor(kept_cursor);
            SetClassLongA(handle, -0xc, (unsigned short)kept_cursor);
            if (master_answered != 0) {
                if (dde_conversation != 0) {
                    DdeDisconnect(dde_conversation);
                }
                sprintf((int)master_name_title, load_text(0x3e98), (int)master_computer_name);
                SetWindowTextA(handle, (int)master_name_title);
                add_window_menu(handle);
                EnableWindow(GetDlgItem(handle, 1), 1);
                EnableWindow(GetDlgItem(handle, 2), 1);
                MessageBoxA(handle, load_text(0x3e99), app_title, 0);
                break;
            }
            else {
                add_window_menu(handle);
                EnableWindow(GetDlgItem(handle, 1), 1);
                EnableWindow(GetDlgItem(handle, 2), 1);
                sprintf((int)master_name_title, load_text(0x3e9a), (int)master_computer_name);
                SetWindowTextA(handle, (int)master_name_title);
                strcpy((int)link_settings.master_computer, (int)master_computer_name);
                dde_role = 3;
                dde_dialog_result = 1;
                DdeClientTransaction((int)computer_name, lstrlenA((int)computer_name) + 1, dde_conversation, joiner_string, 1, 0x4090, -1, 0);
                DdeClientTransaction(0, 0, dde_conversation, packet_topic, 1, 0x1038, -1, 0);
                DdeClientTransaction(0, 0, dde_conversation, teams_topic, 1, 0x1038, -1, 0);
                DdeClientTransaction(0, 0, dde_conversation, here_we_go_topic, 1, 0x1038, -1, 0);
                DdeClientTransaction(0, 0, dde_conversation, team_names_used_string, 1, 0x20b0, -1, 0);
                EndDialog(handle, 0);
                join_dialog_proc = (int)join_game_dialog;
                DialogBoxParamA(dde_instance_handle, 0x68, connection_window, join_dialog_proc, 0);
            }
            return 0;
        case 2:
            EndDialog(handle, 0);
            dde_dialog_result = 0;
            return 0;
        }
        break;
    }
    return 0;
}
