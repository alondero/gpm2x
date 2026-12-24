/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507d60.

#include "network_state.h"

extern int notice_dialog_call;
extern int notice_window;
extern int notice_was_cancelled;
extern int notice_kind;
extern int notice_shown;
extern int notice_answer;
extern unsigned char session_type;
extern int notice_timer_proc;
extern int notice_timer_id;
extern int serial_transfer_wanted;
int notice_dialog();
int close_notice();
int notice_timer();
int hold_input();
int get_input_is_held();
int set_cursor();
int strcpy();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance, int name, int owner, int proc, int param);
__declspec(dllimport) int __stdcall GetWindowLongA(int handle, int index);
__declspec(dllimport) int __stdcall SetTimer(int handle, int id, int interval, int proc);

int open_notice(int text, int kind, int answer)
{
    int owner;

    owner = network.window;
    if (serial_transfer_wanted != 0) {
        return 0;
    }
    close_notice();
    strcpy((char *)&notice_dialog_call + 0x14, text);
    notice_dialog_call = (int)notice_dialog;
    notice_window = CreateDialogParamA(GetWindowLongA(owner, -6), 0x6d, owner, notice_dialog_call, 2);
    notice_kind = kind;
    notice_answer = answer;
    notice_was_cancelled = 0;
    notice_shown = 0;
    if (get_input_is_held() == 0) {
        hold_input();
        notice_shown = 1;
    }
    set_cursor(0x7f02);
    notice_timer_proc = (int)notice_timer;
    if (network.player == 0 || session_type != 0) {
        notice_timer_id = SetTimer(0, 1, 0x61a8, notice_timer_proc);
    } else {
        notice_timer_id = SetTimer(0, 1, 0x3a98, notice_timer_proc);
    }
    return notice_window;
}
