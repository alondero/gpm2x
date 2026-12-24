/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6e60.

#include "popup.h"

extern unsigned int tag_player_it;
extern unsigned int tag_beat;
int draw_tag_names(void);
int draw_tag_player(int player, unsigned char flags);

void __stdcall tag_timer(int window, int message, int timer, int time)
{
    draw_tag_player(tag_player_it, 1);
    tag_beat = 1 - tag_beat;
    tag_players[tag_player_it].ticks = tag_players[tag_player_it].ticks - 1;
    draw_tag_names(1);
    if (tag_players[tag_player_it].ticks == 0) {
        tag_players[tag_player_it].ticks = 100;
    }
}
