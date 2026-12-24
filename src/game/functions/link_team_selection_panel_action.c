/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c500.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "network_state.h"
#include "question.h"
#include "message_type.h"

extern unsigned int page_choice_1;
extern unsigned char game_folder;
extern unsigned int panel_control;
int show_panel(unsigned char flags);
int close_panel(unsigned char flags);
int show_career_options_page(void);
int team_choice_answered();
int save_or_load(int mode, char *name);
unsigned int tell_players_leaving(void);
int send_file(unsigned int target, LPCSTR name, unsigned char kind);
int start_network_transfer(unsigned int target, unsigned int flags, struct network_question *header, int mode);
int show_waiting_notice(void);
int sprintf();

void link_team_selection_panel_action(void)
{
    char this_text[100];
    struct network_question question;

    switch (panel_control) {
    case 0:
        show_waiting_notice();
        question.kind = QUESTION_TEAM_IS_TAKEN;
        question.value = page_choice_1;
        start_network_transfer(TO_HOST, 0, &question, (void *)team_choice_answered);
        break;
    case 1:
        close_panel(4);
        tell_players_leaving();
        show_career_options_page();
        break;
    case 2:
        if (((save_or_load(8, "") == 0) && (network.mode != 0)) && (network.player == 0)) {
            sprintf(this_text, "%s\\SaveGame.GPS", &game_folder);
            save_or_load(1, this_text);
            send_file(TO_OTHERS, this_text, MSG_HOST_LOADED_GAME);
        }
        break;
    default:
        page_choice_1 = panel_control - 3;
        show_panel(0);
        break;
    }
}
