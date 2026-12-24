/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee590.

extern unsigned int movie_picture;

void copy_movie_pixels(int x, int y, unsigned char *pixels, unsigned short count)
{
    unsigned char *local;

    local = (unsigned char *)movie_picture;
    local = local + y * 0x140;
    local = local + x;
    while (count--) {
        *local = *pixels;
        pixels = pixels + 1;
        local = local + 1;
    }
}
