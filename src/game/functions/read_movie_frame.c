/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee820.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

unsigned int read_movie(LPVOID buffer, int size);

int read_movie_frame(int *frame, unsigned int size)
{
    unsigned int the_position;
    unsigned int the_chunk;
    int the_result;

    the_position = *frame;
    while (size != 0) {
        the_chunk = size < 0xfff0 ? size : 0xfff0;
        the_result = read_movie(the_position, the_chunk);
        if (the_result < 0) {
            return the_result;
        }
        the_position += the_chunk;
        size -= the_chunk;
    }
    return 0;
}
