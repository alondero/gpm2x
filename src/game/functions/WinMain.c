/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00401510.

#include <windows.h>

#include "network_state.h"

extern int save_to_load;
int start_game();
int shut_down();
int always_true();
int show_career_options_page();
int show_intro();
int poll_link_messages();

int __stdcall WinMain(HINSTANCE instance, HINSTANCE previous_instance, LPSTR text, int show_command)
{
    MSG msg;

    if (start_game(instance, previous_instance, show_command, text) == 0) {
        return 0;
    }
    if (save_to_load != 0) {
        show_career_options_page();
    } else {
        show_intro();
    }
    while (1) {
        if (PeekMessageA(&msg, 0, 0, 0, 1) != 0) {
            if (msg.message == 0x12) {
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
            always_true();
        } else {
            if (network.mode != 0) {
                poll_link_messages();
            }
            if (always_true() != 0) {
                WaitMessage();
                goto loop_end;
            }
        }
    loop_end:;
    }
    shut_down();
    return msg.wParam;
}
