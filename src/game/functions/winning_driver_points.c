/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411290.

extern short past_driver_points[];

int winning_driver_points(int place)
{
    return past_driver_points[place];
}
