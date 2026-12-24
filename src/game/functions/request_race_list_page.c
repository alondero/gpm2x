/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00532820.

#include "network_state.h"
#include "message_type.h"

extern int race_list_owner;
extern short focus_car;
extern int page_choice_1;
void send_wait_for_team(int value);
int send_packet();
void start_race_list_timer(int argument);
void show_race_list_page();

void request_race_list_page()
{
    int data[4];

    race_list_owner = 0xc8;
    send_wait_for_team(network.player);
    if (network.mode != 0) {
        data[0] = PAGE_RACE_LIST;
        data[1] = page_choice_1;
        data[2] = focus_car;
        data[3] = network.player;
        send_packet(MSG_SHOW_PAGE, 0, TO_HOST, 0, data, 0x10);
        if (network.player != 0 && network.mode == 2) {
            start_race_list_timer(page_choice_1);
        }
        goto end;
    } else {
        show_race_list_page();
    }
end: ;
}
