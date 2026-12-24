/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d64d0.

#include "network_state.h"
#include "popup.h"

extern unsigned int tag_player_it;
extern unsigned char tag_player_picture;
extern char *saved_screen;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int tag_player_touches(int player);

void draw_tag_player(int player, int flags)
{
    int the_picture;
    int the_tile;

    the_picture = player;
    the_tile = (unsigned char)((char *)saved_screen)[tag_players[player].y * 0x280 + tag_players[player].x];
    if (((flags & 2) == 0) && (player == tag_player_it)) {
        the_picture = 4;
    }
    if ((tag_player_touches(player) == 5) && (network.player != player)) {
    }
    else {
        draw_picture(the_picture, tag_players[player].x,
            tag_players[player].y, 0x10, 0x10, &tag_player_picture);
    }
    if ((flags & 1) != 0) {
        show_area(tag_players[player].x,
            tag_players[player].y, 0x10, 0x10);
    }
}
