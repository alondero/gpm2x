/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504470.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcmp strcmp_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcmp
#include "packet.h"
#include "network_state.h"
#include "network.h"
#include "team.h"
#include "link_settings.h"
#include "message_type.h"

extern unsigned char dde_queue_place;
extern unsigned char dde_queue_length;
extern unsigned int loading_link_game;
extern unsigned char players_ready;
extern unsigned char difficulty_choice;
extern unsigned char team_names;
extern unsigned char game_folder;
extern unsigned int dde_game_started;
extern unsigned int dde_connections;
extern unsigned int waiting_for_link_players;
int set_up_new_game(void);
int move_players_first(void);
int save_or_load(int mode, char *name);
int send_file(unsigned int target, LPCSTR name, unsigned char kind);
int show_waiting_notice(void);
int send_dde_packet(unsigned int machine, unsigned int data, unsigned int size);
int memcpy();
int sprintf();
int strcmp();

void start_network_game(int mode)
{
    char this_name[200];
    unsigned int m;
    struct packet_header header;
    int the_team;
    int n;
    struct {
        unsigned char machine;
        unsigned char message[199];
    } packet;
    int player_count;

    m = 0;
    network.mode = 2;
    link_settings.kind = 2;
    if (dde_game_started != 0) {
        dde_queue_length = 0;
        dde_queue_place = dde_queue_length;
        player_count = dde_connections + 1;
        network.players = player_count;
        network.player = 0;
        for (the_team = 0; the_team < 0xe; the_team = the_team + 1) {
            teams[the_team].control = 0;
        }
        for (m = 0; (int)m < player_count; m = m + 1) {
            the_team = 0;
            goto player_scan_test;
        player_scan_increment:
            the_team = the_team + 1;
        player_scan_test:
            if (the_team < 0xd) {
                if (strcmp(&team_names + (unsigned int)teams[the_team].name * 0x14,
                    link_machines[m].team_name) == 0) {
                }
                else {
                    goto player_scan_increment;
                }
            }
        player_scan_done:
            ;
            link_players[m].number = (short)m;
            link_players[m].is_host = 0;
            teams[the_team].control = 1;
            if (m == 0) {
                teams[the_team].difficulty = difficulty_choice;
            }
            else {
                teams[the_team].difficulty = link_machines[m].difficulty;
            }
            move_players_first();
        }
        for (n = 1; n < 4; n = n + 1) {
            if (link_machines[n].conversation != 0) {
                teams[link_machines[n].team].difficulty =
                    link_machines[n].difficulty;
            }
        }
        teams[13].control = 2;
        teams[12].control = 2;
        teams[11].control = 2;
        link_players[0].is_host = 1;
        m = 1;
        goto send_test;
    send_increment:
        m = m + 1;
    send_test:
        if (player_count > (int)m) {
            header.mark = 0x1f;
            header.unread_01 = 0;
            header.type = MSG_PLAYER_NUMBER;
            header.size = 0;
            header.player = 0;
            header.value = player_count << 8 | m;
            packet.machine = (unsigned char)m;
            memcpy(packet.message, &header, 0x12);
            send_dde_packet(m, &packet.machine, 0x13);
            goto send_increment;
        }
    send_done:
        ;
        set_up_new_game();
        if (mode == 2) {
            save_or_load(8, "");
        }
        loading_link_game = 1;
        players_ready = 0;
        waiting_for_link_players = 1;
        sprintf(this_name, "%s\\SaveGame.Net", &game_folder);
        save_or_load(1, this_name);
        send_file(TO_EVERYONE, this_name, SM_MSG_LOAD_START_FILE);
        show_waiting_notice();
        loading_link_game = 0;
    }
}
