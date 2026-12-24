/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d190.

#include "network_state.h"

void set_cursor();
void allow_timer_calls();
int link_teams_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_link_teams_dialog()
{
    int dialog_procedure;

    set_cursor(0x7f00);
    allow_timer_calls();
    dialog_procedure = (int)link_teams_dialog;
    DialogBoxParamA(network.instance, 0x68, network.window, dialog_procedure, 0);
}
