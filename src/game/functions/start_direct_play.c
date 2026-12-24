/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005386a0.

#include "network_state.h"

extern char chosen_game_identifier[];
extern int game_identifier;
extern int direct_play_host_left;
extern char enough_players;
extern int network_game;
int create_network_game();
void start_link_poll_timer();

int start_direct_play()
{
    int result;

    enough_players = 0;
    network.players = 0;
    network_game = 0;
    network.players = 0;
    direct_play_host_left = 0;
    game_identifier = (int)chosen_game_identifier;
    result = create_network_game(chosen_game_identifier);
    if (result < 0) {
        return 0;
    }
    start_link_poll_timer(0);
    network.mode = 2;
    return 1;
}
