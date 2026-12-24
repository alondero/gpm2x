/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044ca00.

#include "network_state.h"
#include "text.h"
#include "network.h"

extern char app_title[];
extern int waiting_player_name_box;
extern char enough_players;
extern int link_dialog;
extern unsigned char link_team_player[];
extern char text_buffer[];
extern int app_instance;
extern int show_career_options_page();
extern int send_link_teams();
extern int list_link_teams();
extern int start_link_game();
extern int centre_window();
extern int create_chat_window();
extern int stop_link_play();
extern int close_direct_play_session();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int memset();

int __stdcall waiting_players_dialog(int handle, int message, int wparam, int lparam)
{
    int wparam_2;
    int must_start;
    int the_item_handle;

    switch (message) {
    case 0x110:
        centre_window(handle, network.window);
        memset((int)link_team_player, 0x64, 0xe);
        *(char *)link_team_player = 0;
        link_dialog = handle;
        waiting_player_name_box = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(waiting_player_name_box, (int)(link_players[0].name));
        SetWindowTextA(handle, load_text(0x3e92));
        the_item_handle = GetDlgItem(handle, 0x3f5);
        list_link_teams(the_item_handle);
        return 1;
    case 0x111:
        switch (wparam & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)wparam >> 0x10 & 0xffff) {
            case 1:
                wparam_2 = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                wparam_2 = SendDlgItemMessageA(handle, 0x3f5, 0x150, wparam_2, 0);
                if (link_team_player[wparam_2] >= 0x64) {
                    link_team_player[wparam_2] = 0;
                    link_team_player[link_players[network.player].team] = 0x64;
                    link_players[network.player].team = (char)wparam_2;
                }
                send_link_teams();
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (network.players == 1) {
                if (MessageBoxA(handle, load_text(0x3e94), app_title, 0x24) == 6) {
                    EndDialog(handle, 0);
                    stop_link_play();
                    show_career_options_page();
                }
                break;
            }
            if ((wparam & 0xffff) == 0x3e9) {
                must_start = 1;
            }
            else {
                must_start = 2;
            }
            enough_players = 1;
            EndDialog(handle, must_start);
            create_chat_window();
            start_link_game(must_start);
            break;
        case 2:
            link_dialog = 0;
            EndDialog(handle, 0);
            close_direct_play_session();
            stop_link_play();
            show_career_options_page();
            break;
        }
        break;
    }
    return 0;
}
