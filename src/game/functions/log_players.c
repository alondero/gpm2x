/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c070.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef memset
#undef sprintf
#include "network_state.h"
#include "text.h"
#include "network.h"
#include "team.h"

extern unsigned char team_names;
extern unsigned char text_buffer[];
extern int app_instance;
extern int network_game;
int log_link_text(LPARAM text);
int memset();
int sprintf();

void log_players(void)
{

    unsigned int player_details [50];
    int team;
    int details_size;
    char the_line [200];

    log_link_text(load_text(0x3b93));
    for (team = 0; team < network.players; team = team + 1) {
        details_size = 200;
        (*(int (__stdcall **)(int, int, unsigned int *, int *))(*(int *)network_game + 0x54))
            (network_game, link_players[team].connection, player_details,
            &details_size);
        sprintf(the_line, "%s - %s", player_details[2],
            &team_names + (unsigned int)teams[team].name * 0x14);
        log_link_text(the_line);
    }
    memset(the_line, 0x2d, 199);
    log_link_text(the_line);
}
