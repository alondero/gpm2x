/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00503030.

#include "packet.h"
#include "question.h"

extern int question_data;
extern int session_started;
void close_timed_notice();

void keep_question_data(struct packet_header *packet, struct network_question *question, struct network_answer *answer)
{
    int the_unread;
    int unread;
    int this_unread;
    the_unread = packet->type;
    unread = packet->size;
    this_unread = question->value;
    switch (question->kind) {
    case QUESTION_NOTHING:
        break;
    case QUESTION_ARE_YOU_THERE:
        answer->value = 1;
        answer->data = (int)&question_data;
        close_timed_notice();
        break;
    case QUESTION_RACE_HAS_STARTED:
        answer->value = 1;
        answer->data = (int)&session_started;
        break;
    }
}
