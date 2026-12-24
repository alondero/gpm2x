/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044cea0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "network_state.h"
#include "text.h"
#include "network.h"
#include "team.h"

extern unsigned int link_dialog;
extern unsigned char team_names;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
int sprintf();

void list_link_players(void)
{
    HWND handle;
    int h;
    int unread_8;
    char lparam_2[200];

    handle = link_dialog;
    SendMessageA(GetDlgItem(handle, 0x3f4), 0x184, 0, 0);
    for (h = 1; network.players > h; h = h + 1) {
        sprintf(lparam_2, "%s %s %s", link_players[h].name, load_text(0x3e95),
            &team_names +
            (unsigned int)teams[(unsigned int)link_players[h].team].name * 0x14
            );
        unread_8 = SendDlgItemMessageA(handle, 0x3f4, 0x180, 0, (LPARAM)lparam_2);
    }
}
