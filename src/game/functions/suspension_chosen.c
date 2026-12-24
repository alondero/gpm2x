/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046d3d0.

#include "network_state.h"
#include "chassis.h"
#include "message_type.h"

extern int page_choice_1;
extern int page_choice_2;
extern short player_team;
int draw_mechanics_bar(unsigned int x, unsigned int y, unsigned int redraw);
int send_car_setup(unsigned int target, unsigned int team, unsigned int seat);
int draw_suspension_choices(int choice, int redraw);
int setup_item_changed(int team, int seat, int item);
unsigned int take_mechanics_work(int team, int work);

void suspension_chosen(char suspension, unsigned char control)
{
    if (suspension != -1) {
        if (take_mechanics_work((int)player_team, 10) != 0) {
            chassis[page_choice_1][page_choice_2].suspension[control - 0x10] = suspension;
            draw_suspension_choices(control - 0x10, 1);
            draw_mechanics_bar(0x56, 0x3a, 1);
            setup_item_changed(page_choice_1, page_choice_2, 5);
            if (network.mode != 0) {
                send_car_setup(TO_OTHERS, page_choice_1, page_choice_2);
            }
        }
    }
}
