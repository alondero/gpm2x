/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004793d0.

#include "network_state.h"
#include "question.h"
#include "message_type.h"

int show_sponsor_zones_page(int transfer_came);
int finish_network_transfer();
int start_network_transfer(unsigned int target, unsigned int flags, struct network_question *header, int mode);
int wait_for_other_players(void);

void open_sponsor_zones_page(void)
{
    struct network_question question;

    if (network.mode != 0) {
        wait_for_other_players();
        question.kind = QUESTION_IS_AT_SPONSORS;
        start_network_transfer(TO_OTHERS, 0, &question, finish_network_transfer);
        goto prompt_done;
    }
    else {
        show_sponsor_zones_page(1);
    }
prompt_done:
    ;
}
