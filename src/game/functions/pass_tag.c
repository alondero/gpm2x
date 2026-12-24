/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6d80.

#include "network_state.h"
#include "popup.h"

extern unsigned int tag_player_it;
int show_page(unsigned int flags);
int send_tag_players(void);
int tag_player_touches(int player);
int rand();

void pass_tag(void)
{
    int count;

    if (network.player == 0) {
        count = tag_player_touches(tag_player_it);
        if (count >= 1) {
            if (count <= 4) {
                count = count - 1;
                do {
                    tag_players[tag_player_it].x = ((rand() * 0x4b) / 0x7fff) * 8 + 0x14;
                    tag_players[tag_player_it].y = ((rand() * 0x34) / 0x7fff) * 8 + 10;
                    tag_players[tag_player_it].ticks = 100;
                } while (tag_player_touches(tag_player_it) != 0);
                tag_player_it = count;
                send_tag_players();
                show_page(0);
            }
        }
    }
}
