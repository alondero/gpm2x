/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00531b70.

#include "network_state.h"
#include "message_type.h"

extern unsigned short race_flags;
int send_packet();
int strcpy();
int strchr();
int strlen();

void send_race_text(int type, int target, int unused, char *first, char *second, int extra)
{
    char packet[252];

    if (network.mode != 0 && network.player == 0 && (race_flags & 8) == 0) {
        packet[0] = type;
        packet[1] = extra;
        strcpy(packet + 2, first);
        strcpy(strchr(packet + 2, 0) + 1, second);
        send_packet(MSG_RACE_TEXT, 0, target, 0, packet, strlen(second) + strlen(first) + 4);
    }
}
