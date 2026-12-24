/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee650.

extern unsigned int movie_picture;

void repeat_movie_pair(int x, int y, unsigned short colours, int count)
{
    unsigned short *the_ptr;
    int the_odd;
    unsigned char *this_tail;

    count = count << 1;
    the_odd = count & 1;
    count = count >> 1;
    the_ptr = (unsigned short *)(y * 0x140 + x + movie_picture);
    while (--count >= 0) {
        *the_ptr = colours;
        the_ptr = the_ptr + 1;
    }
    if (the_odd != 0) {
        this_tail = (unsigned char *)the_ptr;
        *this_tail = (unsigned char)colours;
    }
}
