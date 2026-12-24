/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c620.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "network_state.h"
#include "text.h"
#include "network.h"
#include "team.h"
#include "question.h"
#include "message_type.h"

extern unsigned int page_choice_1;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned char title_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int start_network_transfer(unsigned int target, unsigned int flags, struct network_question *header, int mode);
int close_notice(void);
int strcpy();

void team_choice_answered(struct network_transfer *transfer)
{
    int question_kind;
    struct network_answer *row;
    struct network_question question;
    int is_free;
    int this_row;

    this_row = 0;
    is_free = 1;
    question_kind = transfer->question.kind;
    row = transfer->answers;
    for (; this_row < 4; this_row = this_row + 1) {
        if (row->came != 0) {
            switch (question_kind) {
            case 2:
                if (row->value != 0) {
                    is_free = 0;
                }
                break;
            }
        }
        row = row + 1;
    }
    switch (question_kind) {
    case 2:
        if (is_free == 0) {
            close_notice();
            show_message(main_window, load_text(0x3aa0), load_title(0x3a9f), 0);
        }
        else {
            question.kind = QUESTION_CHOOSE_TEAM;
            question.value = page_choice_1;
            question.player = network.player;
            strcpy(link_players[network.player].name,
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14);
            start_network_transfer(TO_HOST, 0, &question, 0);
        }
        break;
    }
}
