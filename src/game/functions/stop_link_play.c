/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538730.

#include "network_state.h"

void close_direct_play_session();
int close_network_game();
int release_network_game();

int stop_link_play()
{
    int close_result;
    int release_result;

    close_direct_play_session();
    close_result = close_network_game();
    network.mode = 0;
    network.players = 0;
    if (network.player != 0) {
        return 1;
    }
    release_result = release_network_game();
    if (close_result < 0 || release_result < 0) {
        return 0;
    }
    return 1;
}
