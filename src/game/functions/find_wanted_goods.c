/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047c780.

#include "team.h"

extern char goods_wanted[];
extern short player_team;
extern unsigned int goods_values[];
extern char goods_waiting_races[];
extern unsigned char goods_flags[];
int licence_is_not_needed(int team, int goods);

void find_wanted_goods(void)
{
    int i;

    for (i = 0; i < 0x14; i = i + 1) {
        goods_wanted[i] = 1;
        if (((goods_flags[i] & 4) != 0) &&
            (teams[player_team].goods_state[i] == 0xff)) {
            if ((0x10 - teams[player_team].last_position <=
                goods_values[i]) ||
                ((unsigned int)teams[player_team].last_position + (unsigned int)(unsigned char)goods_waiting_races[i] +
                0xb > teams[player_team].last_merchandising_time) ||
                (licence_is_not_needed((int)player_team, i) == 1)) {
                goods_wanted[i] = 0;
            }
        }
    }
}
