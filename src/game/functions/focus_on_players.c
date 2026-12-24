/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050bd90.

#include "network_state.h"

extern short race_team;
extern unsigned char focus_car;
extern unsigned char player_focus_cars[];
extern short player_team;
void focus_on_team();

void focus_on_players()
{
    int i;

    if (network.mode != 0 && network.player == 0) {
        for (i = 0; network.players > i; i++) {
            focus_on_team(i);
            player_focus_cars[i] = focus_car;
        }
        race_team = network.player;
        focus_on_team(race_team);
    } else {
        race_team = player_team;
        focus_on_team(player_team);
    }
}
