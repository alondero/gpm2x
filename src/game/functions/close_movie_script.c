/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee530.

extern int movie_script;
extern int movie_script_frame;
int fclose();

void close_movie_script()
{
    if (movie_script != 0) {
        fclose(movie_script);
        movie_script_frame = 0;
    }
}
