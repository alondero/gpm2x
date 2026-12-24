/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004112b0.

extern short past_driver_points[];

int set_winning_driver_points(int season, int season_points)
{
    past_driver_points[season] = season_points;
    return season_points;
}
