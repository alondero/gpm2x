/* Replaces src/game/functions/closing_dialog_proc.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: the number of the
 * message, which Windows takes as "handled".
 */
#include "network_state.h"

extern int closing_dialog;
extern int closing_dialog_timer;
extern int closing_packet_number;
extern int main_window;
void centre_window(int handle, int other_handle);
int send_packet();
__declspec(dllimport) int __stdcall SetWindowTextA(int handle, int text);
__declspec(dllimport) int __stdcall ShowWindow(int handle, int mode);
__declspec(dllimport) int __stdcall SetTimer(int handle, int id, int delay, int proc);
__declspec(dllimport) int __stdcall BeginPaint(int handle, int *paint);
__declspec(dllimport) int __stdcall GetClientRect(int handle, int *rect);
__declspec(dllimport) int __stdcall EndPaint(int handle, int *paint);
__declspec(dllimport) int __stdcall EndDialog(int handle, int result);
__declspec(dllimport) int __stdcall KillTimer(int handle, int id);

int __stdcall closing_dialog_proc(int dialog, unsigned int message, int wparam, int lparam)
{
    int the_paint[16];
    int the_hdc;
    int this_rect[4];

    switch (message) {
    case 0x110:
        closing_dialog = dialog;
        centre_window(dialog, main_window);
        SetWindowTextA(dialog, network.title);
        ShowWindow(dialog, 5);
        closing_dialog_timer = SetTimer(dialog, 1, 0x7d0, 0);
        return 1;
    case 0x113:
        send_packet(9, 0, 0, 0, closing_packet_number);
        return 1;
    case 0xf:
        the_hdc = BeginPaint(dialog, the_paint);
        GetClientRect(dialog, this_rect);
        EndPaint(dialog, the_paint);
        return 1;
        break;
    case 0x204:
        EndDialog(dialog, 0);
        return 1;
    case 0x10:
        closing_dialog = 0;
        KillTimer(dialog, closing_dialog_timer);
        return 1;
    default:
        return 0;
    case 0x44:
        return 1;
    }
}
