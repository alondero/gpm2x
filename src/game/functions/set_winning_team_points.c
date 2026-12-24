/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411260.

extern short past_team_points[];

int set_winning_team_points(int season, int points)
{
    past_team_points[season] = points;
    return points;
}
