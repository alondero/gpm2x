/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d950.

extern int message_box_window;
extern int message_box_proc;
extern int old_message_box_proc;
int message_box_message();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);

void hook_message_box(int window)
{
    message_box_window = window & 0xffff;
    message_box_proc = (int)message_box_message;
    old_message_box_proc = GetWindowLongA(message_box_window, -4);
    SetWindowLongA(message_box_window, -4, message_box_proc);
}
