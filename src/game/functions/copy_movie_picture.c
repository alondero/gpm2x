/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004edb80.

extern int movie_picture;
int memcpy();

void copy_movie_picture(int buffer)
{
    memcpy(movie_picture, buffer, 0xfa00);
}
