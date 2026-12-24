/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005040a0.

#include "question.h"
#include "message_type.h"

extern int shared_saves_received;
extern int shared_save_kind;
void request_transfer();

void request_shared_save(int mode)
{
    struct network_question header;

    shared_saves_received = 1;
    shared_save_kind = mode;
    header.kind = QUESTION_TEAM_TO_SAVE;
    request_transfer(TO_OTHERS, 0, &header);
}
