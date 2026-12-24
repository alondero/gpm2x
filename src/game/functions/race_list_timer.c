/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
#include "network_state.h"

extern int race_list_owner;
extern int active_control;
void stop_race_list_timer();
void race_list_page_action();

void __stdcall race_list_timer(int a, int b, int c, int d)
{
    stop_race_list_timer();
    race_list_owner = network.player;
    active_control = 1;
    race_list_page_action();
}
