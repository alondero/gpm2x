/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d6b20.
//
// (other_x + 0), (other_y + 0) and (other_y + 0x10) add no code. The exact code loads the own place first, as beside a
// member, but y lies below x on the stack, so the other place is no struct map_point. One order serves two of the
// three comparisons that need it.

#include "network_state.h"
#include "popup.h"

extern int saved_screen;

int tag_player_touches(int player)
{
    int ground;
    int bottom_3;
    int other_x;
    int right_3;
    int other_y;
    int i;

    right_3 = tag_players[player].x;
    bottom_3 = tag_players[player].y;
    for (i = 0; network.players > i; i++) {
        if (player != i) {
            other_x = tag_players[i].x;
            other_y = tag_players[i].y;
            if (((other_x + 0) <= right_3 && other_x + 0x10 >= right_3 && (other_y + 0) <= bottom_3 && other_y + 0x10 >= bottom_3) || (right_3 + 0x10 >= other_x && right_3 + 0x10 <= other_x + 0x10 && (other_y + 0) <= bottom_3 && other_y + 0x10 >= bottom_3) || (right_3 + 0x10 >= other_x && right_3 + 0x10 <= other_x + 0x10 && bottom_3 + 0x10 >= other_y && (other_y + 0x10) >= bottom_3 + 0x10) || ((other_x + 0) <= right_3 && other_x + 0x10 >= right_3 && bottom_3 + 0x10 >= other_y && (other_y + 0x10) >= bottom_3 + 0x10)) {
                return i + 1;
            }
        }
    }
    other_x = right_3;
    other_y = bottom_3;
    for (i = 0; i < 4; i++) {
        right_3 = other_x;
        bottom_3 = other_y;
        switch (i) {
        case 1:
            right_3 += 0x10;
            break;
        case 2:
            bottom_3 += 0x10;
            break;
        case 3:
            right_3 += 0x10;
            bottom_3 += 0x10;
            break;
        }
        ground = *(unsigned char *)(bottom_3 * 0x280 + right_3 + saved_screen);
        if (ground > 0xc8) {
            return 5;
        }
        else {
            if (ground > 0x80) {
                return 6;
            }
        }
    }
    return 0;
}
