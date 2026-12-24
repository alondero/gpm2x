/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00416e90.

#include "network_state.h"
#include "question.h"
#include "message_type.h"

extern int page_choice_1;
extern char staff_kind;
int close_panel();
int show_driver_offer_page();
int show_area();
int finish_network_transfer();
int start_network_transfer();
int wait_for_other_players();

void open_driver_offer()
{
    struct network_question header;

    staff_kind = 8;
    if (network.mode != 0) {
        close_panel(4);
        show_area(0, 0, 0x280, 0x1cc);
        wait_for_other_players();
        header.kind = QUESTION_IS_NEGOTIATING;
        header.value = staff_kind;
        header.person = page_choice_1;
        start_network_transfer(TO_OTHERS, 0, &header, finish_network_transfer);
    } else {
        show_driver_offer_page();
    }
}
