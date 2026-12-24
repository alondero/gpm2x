/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507f10.

#include "question.h"
#include "message_type.h"

int send_packet();

void ask_other_players(int target, int send_options, struct network_question *question, int answer_call)
{
    int the_send_options;

    the_send_options = 0;
    player_question.answered = answer_call;
    player_question.question = *question;
    if ((send_options & 1) != 0) {
        the_send_options |= 1;
        send_options &= ~1;
    }
    send_packet(MSG_PLAYER_QUESTION, the_send_options, target, send_options | 4, &player_question);
}
