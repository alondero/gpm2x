/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d410.

#include "network_state.h"
#include "network.h"
#include "team.h"
#include "message_type.h"

extern unsigned char team_names;
extern int network_game;
int set_up_new_game(void);
int move_players_first(void);
int log_players(void);
int no_action(void);
char send_link_packet(int target, unsigned int data, unsigned int size);
int memcpy();
int strcpy();

void start_link_game(unsigned char is_starting)
{
    unsigned int network_2[50];
    unsigned int link_team_id;
    int player_a;
    struct {
        unsigned char kind;
        unsigned char players;
        unsigned char is_starting;
        unsigned char link_players[136];
    } lobby_packet;
    unsigned int this_length;
    int team;
    char unused_13[16];
    unsigned int result_a;

    for (team = 0; team < 0xe; team = team + 1) {
        teams[team].control = 0;
    }
    for (player_a = 0; network.players > player_a; player_a = player_a + 1) {
        link_team_id = (unsigned int)link_players[player_a].team;
        teams[link_team_id].difficulty = link_players[player_a].difficulty;
        teams[link_team_id].control = 1;
        this_length = 200;
        result_a = (*(int (__stdcall **)(int, int, unsigned int *, unsigned int *))(*(int *)network_game + 0x54))
            (network_game, link_players[player_a].connection,
            network_2, &this_length);
        strcpy(link_machines[player_a].name, (char *)network_2[2]);
        move_players_first();
    }
    for (player_a = 0; network.players > player_a; player_a = player_a + 1) {
        strcpy(link_players[player_a].name,
            &team_names + (unsigned int)teams[player_a].name * 0x14);
    }
    teams[13].control = 2;
    teams[12].control = 2;
    teams[11].control = 2;
    set_up_new_game();
    no_action("sending DP_MSG_NET_MACHINE");
    lobby_packet.kind = 8;
    lobby_packet.players = (unsigned char)network.players;
    lobby_packet.is_starting = is_starting;
    memcpy(lobby_packet.link_players, &link_players[0], 0x88);
    send_link_packet(TO_EVERYONE, &lobby_packet.kind, 0x8b);
    log_players();
}
