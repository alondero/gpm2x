/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005397a0.

#include "network.h"

extern int own_direct_play_player;
int send_direct_play();

int send_link_packet(int target, int data, int size)
{
    int result_a;
    int connection;

    switch (target) {
    case 0xfc:
        connection = link_players[0].connection;
        break;
    case 0xfb:
        connection = 0;
        break;
    }
    result_a = send_direct_play(own_direct_play_player, connection, 1, data, size);
    if (result_a < 0) {
        return 0;
    }
    return 1;
}
