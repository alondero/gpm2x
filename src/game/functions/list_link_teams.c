/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044d030.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "network.h"
#include "team.h"

extern char link_team_player[];
extern unsigned char team_names;

void list_link_teams(HWND handle)
{
    int this_team;
    WPARAM this_wparam;
    int item;

    SendMessageA(handle, 0x14b, 0, 0);
    this_wparam = 0;
    for (this_team = 0; this_team < 0xd; this_team = this_team + 1) {
        if (((unsigned char)link_team_player[0 + this_team] >= 100) || ((unsigned char)link_team_player[0 + this_team] == network.player)) {
            item = SendMessageA(handle, 0x143, 0,
                (LPARAM)(&team_names + (unsigned int)teams[this_team].name * 0x14));
            SendMessageA(handle, 0x151, this_wparam, this_team);
            this_wparam = this_wparam + 1;
            if ((unsigned char)link_team_player[this_team] == network.player) {
                link_players[network.player].team = (unsigned char)this_team;
            }
        }
    }
    SendMessageA(handle, 0x14d, 0xffffffff,
        (LPARAM)(&team_names +
        (unsigned int)teams[(unsigned int)link_players[network.player].team].name * 0x14
        ));
}
