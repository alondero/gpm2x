/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00536700.

#include "network.h"

extern int computer_name;
extern unsigned char short_team_names[];
int find_machine();
int strcmp();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);

void list_free_teams(int handle)
{
    int the_lparam;
    int i;
    int machine;
    int this_wparam;

    this_wparam = 0;
    SendDlgItemMessageA(handle, 0x3f5, 0x14b, 0, 0);
    machine = find_machine((int)&computer_name);
    for (the_lparam = 0; the_lparam < 0xd; the_lparam++) {
        for (i = 0; i < 4; i++) {
            if (strcmp((char *)(short_team_names + the_lparam * 10), (char *)(link_machines[i].team_name)) == 0) {
                break;
            }
        }
        if (i < 4 && i != machine) {
            continue;
        }
        {
            SendDlgItemMessageA(handle, 0x3f5, 0x143, 0, (int)(short_team_names + the_lparam * 10));
            SendDlgItemMessageA(handle, 0x3f5, 0x151, this_wparam, the_lparam);
            this_wparam++;
        }
    }
    SendDlgItemMessageA(handle, 0x3f5, 0x14d, -1, (int)(link_machines[machine].team_name));
}
