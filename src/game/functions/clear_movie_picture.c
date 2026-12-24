/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004edb60.

extern int movie_picture;
int memset();

void clear_movie_picture()
{
    memset(movie_picture, 0xa, 0xfa00);
}
