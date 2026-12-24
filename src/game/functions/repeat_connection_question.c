/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508210.

#include "question.h"
#include "message_type.h"

extern int connecting_timer_proc;
extern int connecting_timer_id;
void ask_other_players();
void connection_question_answered(int, int *);
__declspec(dllimport) int __stdcall KillTimer(int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void __stdcall repeat_connection_question(int window, int message, int timer, int time)
{
    struct network_question question;

    KillTimer(0, connecting_timer_id);
    question.kind = QUESTION_ARE_YOU_THERE;
    ask_other_players(TO_OTHERS, 0, &question, connection_question_answered);
    connecting_timer_id = SetTimer(0, 1, 0x7d0, connecting_timer_proc);
}
