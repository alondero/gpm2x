/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504130.

#include "message_type.h"

extern short player_team;
void send_team_file();

void send_own_team_to_master()
{
    send_team_file(TO_HOST, player_team, MSG_TEAM_BEFORE_RACE);
}
