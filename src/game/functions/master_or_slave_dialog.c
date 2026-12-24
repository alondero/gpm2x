/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005361a0.

#include "network_state.h"
#include "network.h"

extern char host_game_dialog[];
extern char ask_master_name_dialog[];
extern int connection_window;
extern int dde_instance_handle;
extern int dde_request;
extern int host_dialog_proc;
extern int master_name_dialog_proc;
extern char computer_name[];
extern char dde_dialog_result;
extern char short_team_names[];
extern int dde_game_started;
extern int dde_role;
extern int centre_window();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
extern int strcpy();

int __stdcall master_or_slave_dialog(int handle, int message, int wparam, int lparam)
{
    switch (message) {
    case 0x110:
        dde_request = 2;
        centre_window(handle, connection_window);
        return 1;
    case 0x111:
        switch ((unsigned int)wparam) {
        case 0x3ee:
            EndDialog(handle, 0);
            dde_game_started = 0;
            network.player = 1;
            master_name_dialog_proc = (int)ask_master_name_dialog;
            DialogBoxParamA(dde_instance_handle, 0x6b, connection_window, master_name_dialog_proc, 0);
            return 1;
        case 0x3ef:
            dde_role = 2;
            strcpy((int)link_machines, (int)computer_name);
            link_machines[0].conversation = 0;
            strcpy((int)(link_machines[0].team_name), (int)short_team_names);
            dde_game_started = 1;
            EndDialog(handle, 0);
            host_dialog_proc = (int)host_game_dialog;
            DialogBoxParamA(dde_instance_handle, 0x67, connection_window, host_dialog_proc, 0);
            return 1;
        case 2:
        case 0x3eb:
            EndDialog(handle, 0);
            dde_dialog_result = 0;
            return 1;
        }
        break;
    }
    return 0;
}
