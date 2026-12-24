/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00505fb0.

#include "team.h"
#include "network_state.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int main_window;
extern int chat_ping_after_sending;
extern int chat_ping_on_message;
extern int chat_is_centred;
extern char team_names[];
extern unsigned char chat_targets;
extern int chat_key_is_on;
extern int chat_to_back_after_sending;
extern int chat_centre_on_message;
extern int chat_key;
extern int chat_to_top_on_message;
extern int centre_window();
__declspec(dllimport) int __stdcall CheckDlgButton(int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall IsDlgButtonChecked(int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);

int __stdcall chat_options_dialog(int handle, int message, int wparam, int lparam)
{
    int dc;
    char targets;
    int other_team;
    int this_check_boxes[9];

    this_check_boxes[0] = 0x40b;
    this_check_boxes[1] = 0x40c;
    this_check_boxes[2] = 0x40d;
    this_check_boxes[3] = 0x40e;
    this_check_boxes[4] = 0x40f;
    this_check_boxes[5] = 0x410;
    this_check_boxes[6] = 0x411;
    this_check_boxes[7] = 0x3f2;
    this_check_boxes[8] = 0x3f6;
    switch (message) {
    case 0x110:
        centre_window(handle, main_window);
        for (other_team = 0; other_team < 4; other_team++) {
            if (network.players <= other_team || network.player == other_team) {
                CheckDlgButton(handle, other_team + 0x405, 2);
            }
            else {
                if ((1 << other_team & chat_targets) != 0) {
                    CheckDlgButton(handle, other_team + 0x405, 1);
                }
                else {
                    CheckDlgButton(handle, other_team + 0x405, 0);
                }
            }
            if (network.players > other_team) {
                SetWindowTextA(GetDlgItem(handle, other_team + 0x405), (int)(team_names + teams[other_team].name * 0x14));
            }
        }
        if (chat_to_top_on_message != 0) {
            CheckDlgButton(handle, 0x3f3, 1);
        }
        if (chat_ping_on_message != 0) {
            CheckDlgButton(handle, 0x409, 1);
        }
        if (chat_centre_on_message != 0) {
            CheckDlgButton(handle, 0x3f4, 1);
        }
        if (chat_ping_after_sending != 0) {
            CheckDlgButton(handle, 0x3f5, 1);
        }
        if (chat_to_back_after_sending != 0) {
            CheckDlgButton(handle, 0x40a, 1);
        }
        if (chat_is_centred != 0) {
            CheckDlgButton(handle, 0x3f8, 1);
        }
        for (other_team = 0; other_team < 9; other_team++) {
            CheckDlgButton(handle, this_check_boxes[other_team], 0);
        }
        if (chat_key_is_on != 0) {
            CheckDlgButton(handle, this_check_boxes[chat_key - 0x74], 1);
        }
        else {
            CheckDlgButton(handle, 0x3f6, 1);
        }
        return 1;
    case 0xf:
        dc = GetDC(handle);
        ReleaseDC(handle, dc);
        return 0;
    case 0x111:
        switch ((unsigned int)wparam) {
        case 0x405:
        case 0x406:
        case 0x407:
        case 0x408:
            if (network.player == wparam - 0x405) {
                return 0;
            }
            if ((unsigned int)network.players <= wparam - 0x405) {
                return 0;
            }
            CheckDlgButton(handle, wparam, IsDlgButtonChecked(handle, wparam) == 0 ? 1 : 0);
            break;
        case 1:
            targets = 0;
            for (other_team = 0; network.players > other_team; other_team++) {
                if (IsDlgButtonChecked(handle, other_team + 0x405) != 0) {
                    targets = (unsigned char)targets | 1 << other_team;
                }
            }
            chat_targets = targets;
            if (IsDlgButtonChecked(handle, 0x3f3) != 0) {
                chat_to_top_on_message = 1;
            }
            else {
                chat_to_top_on_message = 0;
            }
            if (IsDlgButtonChecked(handle, 0x409) != 0) {
                chat_ping_on_message = 1;
            }
            else {
                chat_ping_on_message = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f4) != 0) {
                chat_centre_on_message = 1;
            }
            else {
                chat_centre_on_message = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f5) != 0) {
                chat_ping_after_sending = 1;
            }
            else {
                chat_ping_after_sending = 0;
            }
            if (IsDlgButtonChecked(handle, 0x40a) != 0) {
                chat_to_back_after_sending = 1;
            }
            else {
                chat_to_back_after_sending = 0;
            }
            if (IsDlgButtonChecked(handle, 0x3f8) != 0) {
                chat_is_centred = 1;
            }
            else {
                chat_is_centred = 0;
            }
            chat_key_is_on = 1;
            for (other_team = 0; other_team < 9; other_team++) {
                if (IsDlgButtonChecked(handle, this_check_boxes[other_team]) != 0) {
                    if (other_team == 8) {
                        chat_key_is_on = 0;
                    }
                    else {
                        chat_key = other_team + 0x74;
                    }
                    break;
                }
            }
        case 2:
            EndDialog(handle, 1);
            return 1;
        case 3:
            ;
        }
        break;
    }
    return 0;
}
