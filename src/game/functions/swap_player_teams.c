/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005032c0.

int swap_teams();

void swap_player_teams(int team, int other_team)
{
    swap_teams(other_team, team);
}
