/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a3cf0.

extern unsigned int allocated_track_picture;
int free();

void free_track_pictures(void)
{
    if (allocated_track_picture != (void *)0x0) {
        free(allocated_track_picture);
        allocated_track_picture = (void *)0x0;
    }
}
