/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044cd00.

#include "network_state.h"
#include "network.h"
#include "direct_play.h"

extern int link_dialog;
extern unsigned char link_team_player[];
extern int list_link_players();
extern int send_link_teams();
extern int list_link_teams();
extern int no_action();
extern int send_direct_play();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();

int add_link_player(struct direct_play_message *message)
{
    char the_data[24];
    char *this_buffer;
    char the_text[200];
    int i;

    for (i = 0; i < 0xe; i++) {
        if (link_team_player[i] >= 0x64) {
            link_team_player[i] = (char)network.players;
            break;
        }
    }
    this_buffer = the_data;
    *this_buffer = 3;
    this_buffer++;
    *this_buffer = (char)i;
    this_buffer++;
    *this_buffer = (char)network.players;
    this_buffer++;
    memcpy(this_buffer, (int)link_team_player, 0xe);
    this_buffer += 14;
    *(int *)this_buffer = link_players[network.player].connection;
    this_buffer += 4;
    list_link_teams(GetDlgItem(link_dialog, 0x3f5));
    sprintf((int)the_text, "sending DP_MSG_INITIAL_TEAM to %d", network.players);
    no_action((int)the_text);
    send_direct_play(link_players[network.player].connection, message->player, 1, (int)the_data, 0x16);
    link_players[network.players].team = (char)i;
    link_players[network.players].connection = message->player;
    strcpy((int)(link_players[network.players].name), message->long_name);
    network.players++;
    send_link_teams();
    list_link_players();
    return 1;
}
