/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a3d80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "question.h"
#include "message_type.h"

extern unsigned int going_to_race;
extern unsigned int go_to_race_timer_number;
extern unsigned int page_choice_1;
int go_to_race_timer(void);
int show_race_announcement_page(void);
int finish_network_transfer();
int start_network_transfer(unsigned int target, unsigned int flags, struct network_question *header, int mode);
int wait_for_other_players(void);

void go_to_race(void)
{
    struct network_question question;

    if ((network.mode != 0) && (network.player != 0) && (page_choice_1 == 0)) {
        going_to_race = (void *)go_to_race_timer;
        go_to_race_timer_number = SetTimer((HWND)0, 0, 5000, going_to_race);
        wait_for_other_players();
        question.kind = QUESTION_CAN_RACE_START;
        start_network_transfer(TO_HOST, 0, &question, (void *)finish_network_transfer);
    }
    else {
        show_race_announcement_page();
    }
}
