/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee7d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int movie_file;

unsigned int read_movie(LPVOID buffer, int size)
{
    int the_length;
    long the_result;

    the_length = size;
    the_result = _hread(movie_file, buffer, the_length);
    if (the_result != the_length) {
        return 0xfffffffa;
    }
    else {
        return 0;
    }
}
