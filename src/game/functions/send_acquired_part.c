/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00464bd0.

#include "network_state.h"
#include "team.h"
#include "message_type.h"

extern int send_packet();

void send_acquired_part(int team, char other_team, int component, char is_bought)
{
    int i;
    struct {
        char is_bought;
        char team;
        char component;
        char values[17];
    } part_packet;

    i = 0;
    if (network.mode == 0) {
    }
    else {
        part_packet.is_bought = is_bought;
        if (component >= 0x13) {
            part_packet.team = other_team;
            part_packet.component = component - 0x13;
            part_packet.values[0] = teams[team].line_progress[component - 0x13];
            send_packet(MSG_LINE_PROGRESS, 0, TO_OTHERS, 0, (int)&part_packet.is_bought, 4);
        }
        else {
            part_packet.team = other_team;
            part_packet.component = (char)component;
            for (i = 0; i < 0x10; i++) {
                part_packet.values[i] = teams[team].part_owned[component][i];
            }
            send_packet(MSG_NEW_PARTS, 0, TO_OTHERS, 0, (int)&part_packet.is_bought, 0x13);
        }
    }
}
