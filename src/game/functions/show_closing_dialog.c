/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005082b0.

#include "network_state.h"

extern int closing_packet_number;
int closing_dialog_proc();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_closing_dialog(int packet)
{
    int dialog_procedure;

    closing_packet_number = packet;
    dialog_procedure = (int)closing_dialog_proc;
    DialogBoxParamA(network.instance, 0x71, network.window, dialog_procedure, 0);
}
