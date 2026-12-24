/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e06a0.

#include "text.h"
#include "settings.h"

extern char draw_advice_panel[];
extern char advice_panel_action[];
extern char advice_number;
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int app_instance;
extern int advice_seen[];
extern int open_panel();
extern int add_panel_buttons();
extern int show_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int strcpy();

void show_advice_panel(int advice)
{
    int unread_9;
    int height_2;
    int unread_8;
    char text_10[92];
    int width_9;

    height_2 = 0xe4;
    width_9 = 0x1a0;
    unread_8 = 0x32;
    unread_9 = 0x32;
    switch (advice) {
        break;
    default:
        if ((settings.game_options & 8) == 0) {
            return;
        }
        if ((advice_seen[player_team] & 1 << advice - 0x14) != 0) {
            return;
        }
    case 0x25:
    case 0x26:
    case 0x27:
        ;
    }
    switch (advice) {
    case 0x24:
        strcpy((int)text_10, load_text(0x22b6));
        break;
    case 0x1b:
        strcpy((int)text_10, load_text(0x2358));
        break;
    case 0x1a:
    case 0x23:
    case 0x27:
        strcpy((int)text_10, load_text(0x22b7));
        break;
    case 0x25:
        width_9 -= 0x40;
        height_2 -= 0x20;
    case 0x15:
    case 0x22:
        strcpy((int)text_10, load_text(0x22b8));
        break;
    case 0x1c:
    case 0x20:
        strcpy((int)text_10, load_text(0x7d4));
        break;
    case 0x1d:
    case 0x28:
    case 0x29:
        strcpy((int)text_10, load_text(0x22b9));
        break;
    case 0x17:
    case 0x18:
    case 0x21:
        strcpy((int)text_10, load_text(0x7d5));
        break;
    case 0x14:
        strcpy((int)text_10, load_text(0x7d6));
        break;
    default:
        strcpy((int)text_10, load_text(0x7d7));
        break;
    }
    switch (advice) {
    case 0x15:
        unread_8 = 0x17;
        unread_9 = 0x30;
        break;
    case 0x21:
        unread_8 = 0x16;
        unread_9 = 0x33;
        break;
    case 0x1b:
        unread_8 = 0x17;
        unread_9 = 0x30;
        break;
    case 0x24:
        unread_8 = 0xf;
        unread_9 = 0x30;
        break;
    case 0x1d:
        unread_8 = 0x16;
        unread_9 = 0x2b;
        break;
    }
    open_panel(load_text(0x3b01), width_9, height_2, 0, (int)draw_advice_panel, (int)advice_panel_action);
    panel_y = 0x3c;
    advice_number = (char)advice;
    add_panel_buttons(1);
    show_panel(0);
}
