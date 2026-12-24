/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee240.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "movie.h"

extern unsigned int movie_file;
extern struct movie_header *movie;
unsigned int read_movie(LPVOID buffer, int size);

int skip_first_movie_frame(void)
{
    int result;
    struct movie_frame frame;

    _llseek(movie_file, movie->first_frame, 0);
    result = read_movie(&frame, 0x10);
    if (result < 0) {
        return result;
    }
    movie->second_frame = movie->first_frame + frame.size;
    return 0;
}
