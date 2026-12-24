/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned char team_names;
extern unsigned short player_team;
extern unsigned int main_window;
int run_cheat(int cheat);

unsigned int __stdcall cheating_dialog(HWND handle, unsigned int message, unsigned int wparam, int lparam)
{
    WPARAM item;
    HWND pHVar1_2;

    switch((unsigned short)message) {
    case 0x110:
        pHVar1_2 = GetDlgItem(handle, 0x3ee);
        for (item = 0; (int)item < 2; item = item + 1) {
        }
        SendMessageA(pHVar1_2, 0x186, 0, 0);
        pHVar1_2 = GetDlgItem(handle, 0x3ff);
        SendMessageA(pHVar1_2, 0x14b, 0, 0);
        for (item = 0; (int)item < 0xe; item = item + 1) {
            if (SendMessageA(pHVar1_2, 0x143, item,
                (LPARAM)(&team_names +
                (unsigned int)teams[item].name * 0x14)) != 0) {
                MessageBoxA(main_window, "NO SPACE IN COMBO BOX", "", 0);
            }
        }
        SendMessageA(pHVar1_2, 0x14e, 0, 0);
        return 1;
    case 0x111:
        switch((unsigned short)wparam) {
        case 1:
            pHVar1_2 = GetDlgItem(handle, 0x3ff);
            player_team = (unsigned short)SendMessageA(pHVar1_2, 0x147, 0, 0);
            pHVar1_2 = GetDlgItem(handle, 0x3ee);
            run_cheat(SendMessageA(pHVar1_2, 0x188, 0, 0));
        case 2:
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
