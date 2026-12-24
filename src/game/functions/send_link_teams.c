/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044cfd0.

#include "network_state.h"
#include "network.h"

extern char link_team_player[];
void no_action();
int send_direct_play();
int memcpy();

void send_link_teams()
{
    char data[16];

    no_action("DP_MSG_DPLAY_DATA sent");
    data[0] = 2;
    data[1] = network.players;
    memcpy(&data[2], link_team_player, 0xe);
    send_direct_play(link_players[network.player].connection, 0, 1, data, 0x10);
}
