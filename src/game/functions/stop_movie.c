/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004edd10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int movie_file;
extern int (*movie_finished_call)();
extern unsigned int main_window;
extern unsigned int movie;
int close_movie_script(void);

void stop_movie(int run_callback)
{
    if (movie != 0) {
        KillTimer(main_window, 0x1f);
        _lclose(movie_file);
        movie = 0;
    }
    close_movie_script();
    if (run_callback != 0) {
        (*movie_finished_call)();
    }
}
