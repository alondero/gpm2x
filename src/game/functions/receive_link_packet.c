/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005391f0.

#include "network_state.h"
#include "text.h"
#include "network.h"
#include "message_type.h"

extern char app_title[];
extern char enough_players;
extern int session_details;
extern int own_direct_play_player;
extern int link_teams_dialog_handle;
extern int link_dialog;
extern unsigned char link_team_player[];
extern char difficulty_choice;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int list_link_players();
extern int send_link_teams();
extern int list_link_teams();
extern int show_link_teams_dialog();
extern int show_message();
extern int create_chat_window();
extern int link_event();
extern int show_waiting_notice();
extern int no_action();
extern int set_cursor();
extern int release_input();
extern int read_session_details();
extern int stop_link_play();
extern int send_link_packet();
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void receive_link_packet(unsigned char *packet)
{
    char the_unused[4];
    int this_player;
    char unused_16[200];
    int team_3;
    struct {
        char kind;
        char player;
        char difficulty_choice;
        char pad_3[5];
    } the_difficulty_packet;
    struct {
        int cursor;
        char text[200];
    } reading;
    int result_2;

    reading.cursor = packet;
    switch (*packet) {
    case 1:
        return;
    case 9:
        set_cursor(0x7f00);
        release_input();
        result_2 = read_session_details();
        if (result_2 >= 0) {
            sprintf((int)reading.text, load_text(0x3e98), *(int *)(session_details + 0x30));
            show_message(main_window, (int)reading.text, app_title, 0);
        }
        stop_link_play();
        return;
    case 4:
        reading.cursor++;
        this_player = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        team_3 = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        if (link_team_player[team_3] >= 0x64) {
            link_team_player[team_3] = (char)this_player;
            link_team_player[link_players[this_player].team] = 0x64;
            link_players[this_player].team = (char)team_3;
        }
        else {
            team_3 = link_players[this_player].team;
        }
        send_link_teams();
        list_link_players();
        list_link_teams(GetDlgItem(link_dialog, 0x3f5));
        return;
    case 2:
        reading.cursor++;
        network.players = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        memcpy((int)link_team_player, reading.cursor, 0xe);
        list_link_teams(GetDlgItem(link_teams_dialog_handle, 0x3f5));
        sprintf((int)reading.text, "dplay data: num=%d", network.players);
        no_action((int)reading.text);
        return;
    case 7:
        reading.cursor++;
        team_3 = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        if ((network.player) > team_3) {
            network.player--;
            link_players[network.player] = link_players[network.player + 1];
        }
        memcpy((int)link_team_player, reading.cursor, 0xe);
        list_link_teams(GetDlgItem(link_teams_dialog_handle, 0x3f5));
        return;
    case 3:
        reading.cursor++;
        team_3 = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        network.player = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        sprintf((int)reading.text, "num=%d", network.players);
        no_action((int)reading.text);
        link_players[network.player].team = (char)team_3;
        link_players[network.player].difficulty = difficulty_choice;
        link_players[network.player].connection = own_direct_play_player;
        link_players[network.player].is_host = 0;
        sprintf((int)reading.text, "index=%d\tid=%ld", network.player, own_direct_play_player);
        no_action((int)reading.text);
        memcpy((int)link_team_player, reading.cursor, 0xe);
        reading.cursor += 0xe;
        link_players[0].connection = *(int *)(reading.cursor);
        release_input();
        set_cursor(0x7f00);
        the_difficulty_packet.kind = 6;
        the_difficulty_packet.player = (char)network.player;
        the_difficulty_packet.difficulty_choice = difficulty_choice;
        send_link_packet(TO_HOST, (int)&the_difficulty_packet.kind, 3);
        show_link_teams_dialog();
        return;
    case 8:
        no_action("DP_MSG_NET_MACHINE rcv'd");
        reading.cursor++;
        network.players = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        sprintf((int)reading.text, "num=%d", network.players);
        no_action((int)reading.text);
        team_3 = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        memcpy((int)link_players, reading.cursor, 0x88);
        PostMessageA(link_teams_dialog_handle, 0x10, 0, 0);
        create_chat_window();
        enough_players = 1;
        if (team_3 == 2) {
            show_waiting_notice();
        }
        return;
    case 6:
        reading.cursor++;
        team_3 = *(unsigned char *)(reading.cursor);
        reading.cursor++;
        link_players[team_3].difficulty = *(char *)(reading.cursor);
        reading.cursor++;
        no_action("Diff rcv");
        return;
    default:
        reading.cursor++;
        link_event(reading.cursor, reading.cursor + 0x12);
        return;
    }
}
