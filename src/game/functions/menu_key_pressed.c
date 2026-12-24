/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402590.

#include <windows.h>

#include "team.h"

extern short player_team;
extern char ui_mode;
extern int main_window;
extern unsigned char team_bar_shown;
int open_menu();
int close_menu();
int close_toolbar_menu();
int menu_command();

int menu_key_pressed(unsigned short key, int command)
{
    unsigned short lower_case[3];
    unsigned short upper_case[3];

    if (team_bar_shown != 0) {
        lower_case[0] = 0x66;
        lower_case[1] = 0x6f;
        lower_case[2] = 0x68;
        upper_case[0] = 0x46;
        upper_case[1] = 0x4f;
        upper_case[2] = 0x48;
        close_toolbar_menu();
        if (ui_mode == 2) {
            close_menu();
        }
        if (lower_case[0] == key || upper_case[0] == key) {
            open_menu(1);
            return 0;
        }
        else if (lower_case[1] == key || upper_case[1] == key) {
            open_menu(2);
            return 0;
        }
        else if (lower_case[2] == key || upper_case[2] == key) {
            open_menu(3);
            return 0;
        }
    } else {
        if (command == 0x64) {
            GetSystemMenu((HWND)main_window, 1);
            MessageBeep(0x10);
            teams[player_team].cash <<= 1;
        }
    }
    if (menu_command(command) != 0) {
        return 0;
    }
    return 1;
}
