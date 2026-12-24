/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052a7a0.

#include "network_state.h"
#include "message_type.h"

extern short two_cars_view_on;
extern int active_control;
int send_packet();
void return_to_race_page();
void open_two_cars_page();

void car_data_page_action()
{
    int data[2];

    if (active_control != 0) {
        if (network.mode != 0) {
            data[0] = PAGE_GO_ON;
            data[1] = 0;
            send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, data, 8);
        }
        if (two_cars_view_on != 0) {
            if (network.mode != 0 && network.player != 0) {
                two_cars_view_on = 0;
            }
            open_two_cars_page();
        } else {
            return_to_race_page();
        }
    }
}
