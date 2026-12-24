/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052b4d0.

#include "network_state.h"
#include "message_type.h"

extern short focus_car;
extern int page_choice_1;
void show_page();
void set_cursor();
int send_packet();

void show_lap_times_of(int car)
{
    int data[3];

    page_choice_1 = car;
    if (network.mode != 0 && network.player != 0) {
        focus_car = page_choice_1;
        set_cursor(0x7f02);
        data[0] = PAGE_RACE_LIST;
        data[1] = 0xb;
        data[2] = (unsigned char)focus_car;
        send_packet(MSG_SHOW_PAGE, 0, TO_HOST, 0, data, 0xc);
    } else {
        show_page(0);
    }
}
