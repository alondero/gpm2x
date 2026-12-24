/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a690.

#include "network_state.h"
#include "question.h"
#include "message_type.h"

extern unsigned char session_type;
int answer_arrived_packets();
int finish_network_transfer();
int start_network_transfer();
int close_notice();

void __stdcall notice_timer(int window, int message, int timer, int time)
{
    struct network_question header;

    if (network.mode != 0) {
        if (session_type != 0) {
            header.kind = QUESTION_IS_BUSY;
            start_network_transfer(TO_OTHERS, 0, &header, finish_network_transfer);
        } else {
            close_notice();
            answer_arrived_packets();
        }
    }
}
