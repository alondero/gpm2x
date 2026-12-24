/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6190.

#include "network_state.h"
#include "popup.h"

extern int tag_player_it;
int send_tag_players(void);
int show_tag_page(void);
int memcpy();
int rand();

void start_tag_game(void)
{
    unsigned int buffer_o_2[12] = {0x14, 0x14, 100, 0x25c, 0x14, 100, 0x14, 0x19e, 100, 0x25c, 0x19e, 100};

    tag_player_it = (rand() * network.players) / 0x7fff;
    memcpy(&tag_players[0], &buffer_o_2[0], 0x30);
    if (network.mode != 0) {
        send_tag_players();
    }
    else {
        show_tag_page();
    }
}
