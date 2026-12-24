/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005025b0.

#include "question.h"
#include "message_type.h"

extern int player_team;
void finish_network_transfer();
int send_packet();

void answer_arrived_packets()
{
    int count;

    count = 0;
    if (arriving_transfer.sent == 0 && arriving_transfer.done == 0) {
        return;
    }
    while (arriving_transfer.sent > arriving_transfer.done) {
        arriving_transfer.done++;
        arriving_transfer.answers[count].came = 1;
        if (arriving_transfer.question.kind == QUESTION_IS_BUSY) {
            arriving_transfer.answers[count].value = 0;
        } else {
            arriving_transfer.answers[count].value = 1;
        }
        finish_network_transfer(&arriving_transfer);
        count++;
    }
    send_packet(MSG_PACKETS_ANSWERED, 0, TO_OTHERS, 0, &player_team, 2);
}
