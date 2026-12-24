/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538f30.

#include "network_state.h"
#include "network.h"
#include "direct_play.h"
#include "message_type.h"

extern int direct_play_host_left;
extern unsigned char enough_players;
extern int own_direct_play_player;
extern int link_teams_dialog_handle;
extern int link_dialog;
extern char link_team_player[];
extern int show_career_options_page();
extern int add_link_player();
extern int list_link_players();
extern int list_link_teams();
extern int send_direct_play();
extern int stop_link_play();
extern int send_link_packet();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
extern int memcpy();

void direct_play_system_message(struct direct_play_message *message)
{
    char unused[4];
    struct direct_play_message *joined;
    struct {
        char kind;
        char player;
        char teams[14];
    } this_packet;
    struct direct_play_message *leave_message_2;
    char refusal[204];
    int n;

    switch ((unsigned int)message->type) {
    case 0x103:
        break;
    case 3:
        joined = message;
        if (network.player == 0) {
            if (network.players < 4 && enough_players == 0) {
                direct_play_host_left = 0;
                add_link_player(joined);
            }
            else {
                refusal[0] = 9;
                direct_play_host_left = 1;
                send_direct_play(own_direct_play_player, joined->player, 1, (int)refusal, 3);
            }
        }
        return;
    case 5:
    case 0x31:
    case 0x101:
        if (direct_play_host_left != 0) {
            direct_play_host_left = 0;
        }
        else {
            if (enough_players != 0 || message->type != 5) {
                if (network.player != 0 && message->type == 5) {
                }
                else {
                    stop_link_play();
                    show_career_options_page();
                }
            }
            else {
                if (network.player == 0) {
                    leave_message_2 = message;
                    for (n = 0; network.players > n; n++) {
                        if (link_players[n].connection == leave_message_2->player) {
                            link_team_player[link_players[n].team] = 0x64;
                            this_packet.kind = 7;
                            this_packet.player = (char)n;
                            memcpy((int)this_packet.teams, (int)link_team_player, 0xe);
                            send_link_packet(TO_EVERYONE, (int)&this_packet.kind, 0x10);
                            network.players--;
                            for (; (network.players - 1) > n; n++) {
                                link_players[n] = link_players[n + 1];
                            }
                            list_link_players();
                            list_link_teams(GetDlgItem(link_dialog, 0x3f5));
                            break;
                        }
                    }
                }
                else {
                    PostMessageA(link_teams_dialog_handle, 0x10, 0, 0);
                }
            }
        }
        return;
    case 6:
        ;
    }
}
