/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a4ed0.

#include "network_state.h"
#include "team.h"
#include "message_type.h"

int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int draw_banned_teams_page(void);
int banned_teams_page_action(void);
int show_transport_page(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void show_banned_teams_page(void)
{
    unsigned int data;
    int team;
    int count;

    count = 0;
    for (team = 0; team < 0xd; team = team + 1) {
        if (teams[team].absent != 0) {
            count = count + 1;
        }
    }
    if ((network.mode != 0) && (network.player == 0)) {
        data = PAGE_BANNED_TEAMS;
        if (count == 0) {
            data = PAGE_TRANSPORT;
        }
        send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, &data, 4);
    }
    if (count == 0) {
        show_transport_page();
    }
    else {
        open_page(draw_banned_teams_page, banned_teams_page_action, no_key_action);
        if ((network.mode != 0) && (network.player != 0)) {
        }
        else {
            add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        }
        show_page(0);
    }
}
