/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411ac0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"

extern unsigned char menus_are_on;
extern unsigned int main_window;
extern unsigned int link_is_blocked;
int ask_to_exit(void);
int leave_link_game(int is_leaving_program);
int play_silence(void);
int clear_notice_stack(void);

void confirm_exit(void)
{
    if (ask_to_exit() == 1) {
        play_silence();
        if ((link_is_blocked == 0) && (network.mode == 1)) {
            DestroyWindow(main_window);
        }
        else if (network.mode != 0) {
            clear_notice_stack();
            leave_link_game(1);
        }
        else {
            DestroyWindow(main_window);
        }
    }
    else {
        menus_are_on = 1;
    }
}
