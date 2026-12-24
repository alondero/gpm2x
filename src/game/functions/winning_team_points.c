/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411240.

extern short past_team_points[];

int winning_team_points(int place)
{
    return past_team_points[place];
}
