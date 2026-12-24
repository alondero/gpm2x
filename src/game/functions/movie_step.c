/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee1b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "movie.h"

extern int wanted_music;
extern int movie_file;
extern struct movie_header *movie;
extern int movie_played_to_end;
extern int movie_last_frame;
extern int movie_frame;
extern unsigned int movie_loops;
int stop_movie(int run_callback);
int next_movie_frame(void);
int skip_first_movie_frame(void);

void movie_step(void)
{
    if ((movie_frame > movie_last_frame) || (next_movie_frame() < 0)) {
        if (movie_loops != 0) {
            movie_frame = 1;
            skip_first_movie_frame();
            _llseek(movie_file, movie->second_frame, 0);
            next_movie_frame();
        }
        else {
            if (wanted_music == 0) {
                movie_played_to_end = 1;
                stop_movie(1);
            }
        }
    }
}
