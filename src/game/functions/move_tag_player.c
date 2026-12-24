/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d66d0.

#include "popup.h"
#include "message_type.h"

extern int tag_player_it;
extern int tag_player_touches();
extern int pass_tag();
extern int send_packet();

void move_tag_player(int player, int key)
{
    struct {
        int has_moved;
        int player;
        int x;
        int y;
        char unused_1[4];
    } packet;
    int old_y;
    int speed;
    int x_5;
    int old_x;
    int y;

    speed = 8;
    x_5 = tag_players[player].x;
    old_x = x_5;
    y = tag_players[player].y;
    old_y = y;
    packet.has_moved = 0;
    packet.player = player;
    switch (key) {
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x61:
    case 0x64:
    case 0x67:
        if (x_5 > speed) {
            x_5 -= speed;
            packet.has_moved = 1;
        }
        break;
    case 0x21:
    case 0x22:
    case 0x27:
    case 0x63:
    case 0x66:
    case 0x69:
        if (x_5 + speed < 0x26c) {
            x_5 += speed;
            packet.has_moved = 1;
        }
        break;
    }
    switch (key) {
    case 0x21:
    case 0x24:
    case 0x26:
    case 0x67:
    case 0x68:
    case 0x69:
        if (y > speed) {
            y -= speed;
            packet.has_moved = 1;
        }
        else {
            packet.has_moved = 0;
        }
        break;
    case 0x22:
    case 0x23:
    case 0x28:
    case 0x61:
    case 0x62:
    case 0x63:
        if (y + speed < 0x17c) {
            y += speed;
            packet.has_moved = 1;
        }
        else {
            packet.has_moved = 0;
        }
        break;
    }
    tag_players[player].x = x_5;
    tag_players[player].y = y;
    if (packet.has_moved == 1 && tag_player_touches(player) != 6) {
        tag_players[player].x = old_x;
        tag_players[player].y = old_y;
        packet.x = x_5;
        packet.y = y;
        player = tag_player_it;
        pass_tag();
        if (player == tag_player_it && packet.has_moved == 1) {
            send_packet(MSG_TAG_PLAYERS, 0, TO_EVERYONE, 0, (int)&packet.has_moved, 0x14);
        }
    }
    else {
        tag_players[player].x = old_x;
        tag_players[player].y = old_y;
    }
}
