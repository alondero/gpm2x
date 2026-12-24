/* Replaces src/game/functions/host_game_dialog.c.
 *
 * Changed: the original reads the local variable never_set before it has a value. The function that gets it does
 * nothing with it.
 */
#include "text.h"
#include "network.h"

extern char app_title[];
extern int host_dialog_name_box;
extern int connection_window;
extern char host_dialog_name[];
extern int game_is_hosted;
extern int dde_waiting;
extern int dde_request;
extern int dde_topic;
extern int teams_topic;
extern char computer_name[];
extern int chosen_team_row;
extern char dde_dialog_result;
extern int host_dialog;
extern int here_we_go_topic;
extern char text_buffer[];
extern int app_instance;
extern char short_team_names[];
extern int dde_connections;
extern int dde_instance;
extern int centre_window();
extern int close_dde();
extern int list_free_teams();
extern int list_machines();
extern int FUN_00536cd0();
extern int wait_for_messages();
extern int __stdcall DdePostAdvise(int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int sprintf();
extern int strcpy();

int __stdcall host_game_dialog(int handle, int message, int wparam, int lparam)
{
    int never_set = 0;

    switch (message) {
    case 0x110:
        centre_window(handle, connection_window);
        dde_request = 3;
        game_is_hosted = 1;
        host_dialog = handle;
        list_machines(handle);
        list_free_teams(handle);
        sprintf((int)host_dialog_name, "%s", (int)computer_name);
        host_dialog_name_box = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(host_dialog_name_box, (int)host_dialog_name);
        SetWindowTextA(handle, load_text(0x3e92));
        return 1;
    case 0x111:
        switch ((unsigned int)wparam) {
        case 0x3f5:
            switch ((unsigned int)lparam >> 0x10 & 0xffff) {
            case 1:
                chosen_team_row = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                chosen_team_row = SendDlgItemMessageA(handle, 0x3f5, 0x150, chosen_team_row, 0);
                FUN_00536cd0(never_set);
                strcpy((int)(link_machines[0].team_name), (int)(short_team_names + chosen_team_row * 0xa));
                DdePostAdvise(dde_instance, dde_topic, teams_topic);
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (dde_connections == 0) {
                if (MessageBoxA(handle, load_text(0x3e94), app_title, 0x24) == 6) {
                    EndDialog(handle, 0);
                    dde_dialog_result = 3;
                }
                else {
                    break;
                }
            }
            else {
                dde_waiting = 1;
                game_is_hosted = 0;
                DdePostAdvise(dde_instance, dde_topic, here_we_go_topic);
                wait_for_messages(0x7d0);
                EndDialog(handle, 0);
                if (wparam == 3) {
                    dde_dialog_result = 2;
                }
                else {
                    dde_dialog_result = 1;
                }
            }
            return 1;
        case 2:
            EndDialog(handle, 0);
            dde_dialog_result = 0;
            link_machines[0].name[0] = 0;
            dde_waiting = 1;
            DdePostAdvise(dde_instance, dde_topic, teams_topic);
            wait_for_messages(0xfa0);
            close_dde(0, 0, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}
