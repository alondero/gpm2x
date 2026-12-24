/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538a90.

#include "network_state.h"
#include "text.h"
#include "link_settings.h"

extern char window_title_prefix[];
extern char add_session_to_list[];
extern int chosen_session_row;
extern int session_list_box;
extern char chosen_session[];
extern char text_buffer[];
extern int app_instance;
extern int centre_window();
extern int list_direct_play_sessions();
extern int free_session_list();
__declspec(dllimport) int __stdcall EnableWindow(int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall IsWindowEnabled(int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int sprintf();
struct block_16 { char bytes[16]; };

int __stdcall sessions_dialog(int handle, int message, int wparam, int lparam)
{
    int session;
    char this_lparam[200];
    int list_result;
    int session_count;

    switch (message) {
    case 0x110:
        centre_window(handle, network.window);
        session_list_box = GetDlgItem(handle, 0x3ee);
        list_result = list_direct_play_sessions(0, (int)add_session_to_list, session_list_box, 0);
        if (list_result < 0) {
            EndDialog(handle, 0);
            return 0;
        }
        session_count = SendMessageA(session_list_box, 0x18b, 0, 0);
        chosen_session_row = 0;
        if (session_count != 0) {
            sprintf((int)this_lparam, "%s%s", window_title_prefix, (int)link_settings.master_computer);
            chosen_session_row = SendMessageA(session_list_box, 0x18c, -1, (int)this_lparam);
            if (chosen_session_row == -1) {
                chosen_session_row = 0;
                SendMessageA(session_list_box, 0x186, 0, 0);
            }
            SetFocus(GetDlgItem(handle, 1));
        }
        else {
            EnableWindow(GetDlgItem(handle, 1), 0);
            SetFocus(GetDlgItem(handle, 2));
        }
        SetWindowTextA(handle, load_text(0x3e82));
        break;
    case 0x111:
        if (((unsigned int)wparam >> 0x10 & 0xffff) == 1) {
            chosen_session_row = SendMessageA(session_list_box, 0x188, 0, 0);
            EnableWindow(GetDlgItem(handle, 1), 1);
            return 1;
        }
        else {
            if (((unsigned int)wparam >> 0x10 & 0xffff) == 2) {
                wparam = 1;
            }
        }
        switch (wparam & 0xffff) {
        case 1:
            if (IsWindowEnabled(GetDlgItem(handle, 1)) == 0) {
                return 0;
            }
            session = SendMessageA(session_list_box, 0x199, chosen_session_row, 0);
            if (session != 0) {
                *(struct block_16 *)chosen_session = *(struct block_16 *)(session);
            }
        case 2:
            free_session_list(session_list_box);
            EndDialog(handle, wparam == 1 ? 1 : 0);
            break;
        }
        break;
    }
    return 0;
}
