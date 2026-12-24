/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee560.

extern char *movie_picture;

void set_movie_pixel(int x, int y_2, char y)
{
    movie_picture[y_2 * 320 + x] = y;
}
