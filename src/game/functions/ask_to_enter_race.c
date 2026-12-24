/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00502f50.

#include "question.h"
#include "message_type.h"

int enter_race_answered();
int ask_other_players();

void ask_to_enter_race()
{
    struct network_question question;

    question.kind = QUESTION_ARE_YOU_THERE;
    question.value = 2;
    ask_other_players(TO_HOST, 0, &question, enter_race_answered);
}
