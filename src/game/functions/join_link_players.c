/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00506790.


#include "network_state.h"

struct player_record {
    char data[34];
};

extern struct player_record link_players[];

int join_link_players(struct player_record *player)
{
    int unread;

    unread = 0;
    if (network.players >= 4) {
        return -1;
    }
    network.player = network.players;
    network.player = *(short *)((char *)player + 2);
    link_players[network.player] = *player;
    return network.player;
}
