/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004118c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "message_type.h"

extern unsigned char menus_are_on;
extern int link_timer_procedure;
extern int link_timer;
int exit_after_leaving(void);
int restart_after_leaving(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
HCURSOR set_cursor(LPCSTR cursor_id);
int hold_input(void);

void leave_link_game(int is_leaving_program)
{
    unsigned char packet[2];

    if ((network.mode == 2) && (network.players >= 2)) {
        packet[0] = (unsigned char)network.player;
        packet[1] = (unsigned char)is_leaving_program;
        send_packet(MSG_WANTS_TO_LEAVE, 0, TO_HOST, 0, &packet[0], 2);
    }
    else {
        send_packet(MSG_PLAYER_LEAVES, 0, TO_OTHERS, 0, &menus_are_on, 1);
    }
    set_cursor(0x7f02);
    hold_input();
    if (is_leaving_program != 0) {
        link_timer_procedure = exit_after_leaving;
    }
    else {
        link_timer_procedure = restart_after_leaving;
    }
    link_timer = SetTimer((HWND)0x0, 0, 6000, link_timer_procedure);
}
