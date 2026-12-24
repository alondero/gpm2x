/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00502f90.

#include "packet.h"
#include "question.h"

extern char session_started;
void enter_race();
void wait_to_enter_race();

void enter_race_answered(struct packet_header *packet, struct network_question *question, char *reply)
{
    int the_unread;
    int unread;
    int this_unread;
    this_unread = packet->player;
    the_unread = packet->size;
    unread = question->value;
    switch (question->kind) {
    case QUESTION_NOTHING:
        break;
    case QUESTION_RACE_HAS_STARTED:
        session_started = *reply;
        if (question->value == 0) {
            if (session_started != 0) {
                enter_race();
            } else {
                wait_to_enter_race();
            }
        }
        break;
    }
}
