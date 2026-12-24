/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538a50.

#include "network_state.h"

extern int class_instance;
int sessions_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

int show_sessions_dialog()
{
    int result_a;
    int dialog_procedure;

    dialog_procedure = (int)sessions_dialog;
    result_a = DialogBoxParamA(class_instance, 0x8c, network.window, dialog_procedure, 0);
    return result_a;
}
