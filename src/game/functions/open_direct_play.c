/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005387b0.

#include "network_state.h"
#include "network.h"

extern int chosen_session;
extern int direct_play_options;
extern int own_direct_play_player;
int create_direct_play_session(int);
int create_direct_play_player(int, int, int, int, int);
int set_cursor(int);
int show_sessions_dialog();
int join_direct_play_session(int);
void no_action(char *);
void start_link_poll_timer(int);
int sprintf(char *, char *, ...);
__declspec(dllimport) int __stdcall GetComputerNameA(char *name, int *length);

int open_direct_play(int session_name, int is_joining)
{
    char this_text[200];
    int the_result;
    int the_length;

    the_length = 0x14;
    GetComputerNameA(link_players[0].name, &the_length);
    direct_play_options = is_joining;
    if (is_joining != 0) {
        the_result = create_direct_play_session(session_name);
        if (the_result < 0) {
            return 0;
        }
        network.player = 0;
        the_result = create_direct_play_player((int)&own_direct_play_player, (int)(link_players[0].name), 0, 0, 0);
        link_players[network.player].team = 0;
        link_players[network.player].is_host = 1;
    } else {
        set_cursor(0x7f00);
        if (show_sessions_dialog() == 0) {
            return 0;
        }
        the_result = join_direct_play_session((int)&chosen_session);
        if (the_result < 0) {
            return 0;
        }
        the_result = create_direct_play_player((int)&own_direct_play_player, (int)(link_players[0].name), 0, 0, 0);
    }
    if (the_result < 0) {
        return 0;
    }
    link_players[0].connection = own_direct_play_player;
    network.players++;
    sprintf(this_text, "num=%d", network.players);
    no_action(this_text);
    start_link_poll_timer(0);
    return 1;
}
