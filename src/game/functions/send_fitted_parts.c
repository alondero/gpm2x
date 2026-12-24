/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046daa0.

#include "network_state.h"
#include "chassis.h"
#include "team.h"
#include "message_type.h"

extern int fitted_part();
extern int send_packet();

void send_fitted_parts(int team, int seat)
{
    char *data_2;
    char the_data[44];
    struct chassis *car_chassis;
    int this_component;

    data_2 = the_data;
    car_chassis = &chassis[team][seat];
    if (network.mode != 0) {
        *data_2 = (char)team;
        data_2++;
        *data_2 = (char)seat;
        data_2++;
        for (this_component = 0; this_component < 0x13; this_component++) {
            *data_2 = fitted_part(team, seat, this_component, 0, 2);
            data_2++;
            *data_2 = car_chassis->condition[this_component];
            data_2++;
        }
        *(int *)data_2 = teams[team].cash;
        send_packet(MSG_FITTED_PARTS, 0, TO_OTHERS, 0, (int)the_data, 0x2c);
    }
}
