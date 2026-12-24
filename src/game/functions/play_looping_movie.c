/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ed570.

extern unsigned int movie_loops;
int start_page_timer(unsigned int callback, unsigned int rate);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int movie_step(void);

int play_looping_movie(unsigned int name, unsigned int script, unsigned int rate, unsigned int x,
    unsigned int y, unsigned int flags, unsigned int callback)
{
    int result;

    result = 0;
    if ((int)play_movie(name, script, rate, x, y, flags, callback) == 1) {
        start_page_timer(movie_step, rate);
        result = 1;
        movie_loops = 1;
    }
    return result;
}
