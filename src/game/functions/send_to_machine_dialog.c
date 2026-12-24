/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00536de0.

#include "network.h"

extern int connection_window;
extern int send_list_row;
extern int dde_connections;
extern int centre_window();
extern int allocate();
extern int release();
extern int send_dde_packet();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);

int __stdcall send_to_machine_dialog(int handle, int message, int wparam, int lparam)
{
    int item;
    int this_lparam;
    int k;
    int the_wparam;

    switch (message) {
    case 0x110:
        centre_window(handle, connection_window);
        for (k = 1; dde_connections >= k; k++) {
            item = SendDlgItemMessageA(handle, 0x3eb, 0x180, 0, (int)(link_machines[k].name));
        }
        return 1;
    case 0x111:
        switch (wparam) {
        case 0x3ec:
            send_list_row = SendDlgItemMessageA(handle, 0x3eb, 0x188, 0, 0);
            send_list_row++;
            the_wparam = SendDlgItemMessageA(handle, 0x3ee, 0xe, 0, 0) + 1;
            if (allocate((int)&this_lparam, the_wparam) == 0) {
                SendDlgItemMessageA(handle, 0x3ee, 0xd, the_wparam, this_lparam);
                send_dde_packet(send_list_row, this_lparam, the_wparam);
                release((int)&this_lparam);
            }
            return 1;
        case 2:
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
