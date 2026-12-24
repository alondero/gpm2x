/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0049d7a0.

extern short track_points;
extern short track_path[];
extern short track_path_y[];

int find_track_point(int x, int y)
{
    int index;

    for (index = 0; index < (int)track_points; index = index + 2) {
        if (((int)track_path[index] == x) &&
            ((int)track_path_y[index] == y)) {
            return index;
        }
    }
}
