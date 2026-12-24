/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e5950.

#include "network_state.h"
#include "message_type.h"

int add_news();
int send_packet();

void send_news(int story, int subject, int other_subject)
{
    int data[3];

    add_news(story, subject, other_subject);
    if (network.mode != 0) {
        data[0] = story;
        data[1] = subject;
        data[2] = other_subject;
        send_packet(MSG_NEWS, 0, TO_OTHERS, 0, data, 0xc);
    }
}
