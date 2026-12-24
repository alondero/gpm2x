/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fccf0.

int free_track_pictures();
int free_race_cars();
int return_from_testing();

void leave_testing()
{
    free_track_pictures();
    free_race_cars();
    return_from_testing();
}
