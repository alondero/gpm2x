/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eea30.

extern int movie_dc;
void free_memory_dc();

void free_movie_dc()
{
    if (movie_dc != 0) {
        free_memory_dc(movie_dc);
    }
}
