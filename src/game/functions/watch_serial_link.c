/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005093e0.

#include "network_state.h"

extern char has_baton;
extern int baton_wait_ticks;
extern int baton_hold_ticks;
extern int ticks_without_baton;
extern int connecting_ticks;
extern int connection_check_ticks;
void write_link_packet();
void link_failed();

void watch_serial_link(void)
{
    int wait_limit;

    wait_limit = baton_wait_ticks;
    if (connecting_ticks > 0) {
        connecting_ticks++;
        if (connecting_ticks > 0xd3) {
            if (network.player == 0) {
                link_failed(3);
            } else {
                link_failed(1);
            }
            return;
        }
        if (connection_check_ticks > 0) {
            connection_check_ticks++;
            if (connection_check_ticks > 0x33) {
                link_failed(2);
            }
        }
    }
    if (has_baton == 0) {
        return;
    }
    if (network.player == 0) {
        wait_limit = baton_hold_ticks;
    }
    ticks_without_baton++;
    if (ticks_without_baton > wait_limit) {
        write_link_packet(1, 0);
    }
}
