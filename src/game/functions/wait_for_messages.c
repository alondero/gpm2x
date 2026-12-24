/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537790.

extern int dde_answer_was_empty;
extern int dde_waiting;
extern int dde_wait_is_over;
void __stdcall message_wait_is_over(int, int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall PeekMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall TranslateMessage(int);
__declspec(dllimport) int __stdcall DispatchMessageA(int);

int wait_for_messages(int timeout)
{
    int pp;
    int timer_6;
    struct {
        int hwnd;
        int message;
        int wparam;
        int lparam;
        int time;
        int x;
        int y;
    } msg;
    int the_callback;

    pp = 0;
    the_callback = (int)message_wait_is_over;
    timer_6 = SetTimer(0, 0, timeout & 0xffff, the_callback);
    dde_answer_was_empty = 1;
    dde_wait_is_over = 0;
    while (dde_waiting != 0) {
        if (dde_wait_is_over != 0) {
            break;
        }
        if (PeekMessageA((int)&msg, 0, 0, 0, 1) != 0) {
            if (msg.message == 0x10 || msg.message == 0x400) {
                continue;
            }
            TranslateMessage((int)&msg);
            DispatchMessageA((int)&msg);
        } else {
        }
    }
    KillTimer(0, timer_6);
    return dde_answer_was_empty;
}
