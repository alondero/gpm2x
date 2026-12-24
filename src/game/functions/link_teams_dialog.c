/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d1e0.

#include "network_state.h"
#include "link_settings.h"
#include "message_type.h"

extern char window_title_prefix[];
extern int session_details;
extern int link_teams_dialog_handle;
extern int main_window;
extern int run_timer();
extern int show_career_options_page();
extern int list_link_teams();
extern int centre_window();
extern int read_session_details();
extern int stop_link_play();
extern int close_direct_play_session();
extern int send_link_packet();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int strcpy();
extern int strlen();

int __stdcall link_teams_dialog(int handle, int param_2, int timer, int param_4)
{
    int session_number;
    char unused_1[4];
    int dialog_item;
    int the_length;
    struct {
        char data;
        char player;
        unsigned char wparam;
        char pad_1[1];
    } packet_n;

    switch ((unsigned int)param_2) {
    case 0x110:
        centre_window(handle, main_window);
        link_teams_dialog_handle = handle;
        dialog_item = GetDlgItem(handle, 0x3f5);
        list_link_teams(dialog_item);
        dialog_item = GetDlgItem(handle, 0x3f7);
        session_number = read_session_details();
        if (session_number >= 0) {
            SetWindowTextA(dialog_item, *(int *)(session_details + 0x30));
        }
        the_length = strlen(window_title_prefix);
        strcpy((int)link_settings.master_computer, *(int *)(session_details + 0x30) + the_length);
        return 1;
    case 0x113:
        run_timer(timer);
        break;
    case 0x111:
        switch (timer & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)timer >> 0x10 & 0xffff) {
            case 1:
                packet_n.data = 4;
                packet_n.player = network.player;
                packet_n.wparam = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                packet_n.wparam = SendDlgItemMessageA(handle, 0x3f5, 0x150, packet_n.wparam, 0);
                send_link_packet(TO_HOST, (int)&packet_n.data, 3);
                break;
            }
            return 1;
        case 0x3f2:
            link_teams_dialog_handle = 0;
            EndDialog(handle, 0);
            close_direct_play_session();
            stop_link_play();
            show_career_options_page();
            break;
        }
    case 0x10:
        link_teams_dialog_handle = 0;
        EndDialog(handle, 1);
        break;
    }
    return 0;
}
