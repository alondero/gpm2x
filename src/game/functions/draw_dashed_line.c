/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004052d0.

extern unsigned int framebuffer;
extern unsigned int glyph_index;

void draw_dashed_line(int left, int top, int right, int bottom, unsigned int colour)
{
    int length;
    int cache_y;
    int the_cache_x;
    unsigned char *screen_2;
    int the_count;

    screen_2 = (unsigned char *)framebuffer;
    the_cache_x = left;
    cache_y = top;
    glyph_index = colour;
    if (top == bottom) {
        if (right < left) {
            the_count = left;
            left = right;
            right = the_count;
        }
        length = right - left;
        screen_2 += cache_y * 0x280 + the_cache_x;
        the_count = 0;
        do {
            if (the_count < 2) {
                *screen_2 = (unsigned char)glyph_index;
            }
            screen_2 = screen_2 + 1;
            length = length - 1;
            the_count = the_count + 1;
            if (the_count >= 4) {
                the_count = 0;
            }
        } while (0 < length);
        goto function_end;
    }
    if (left == right) {
        if (bottom < top) {
            the_count = top;
            top = bottom;
            bottom = the_count;
        }
        length = bottom - top;
        screen_2 += cache_y * 0x280 + the_cache_x;
        the_count = 0;
        do {
            if (the_count < 2) {
                *screen_2 = (unsigned char)glyph_index;
            }
            screen_2 = screen_2 + 0x280;
            length = length - 1;
            the_count = the_count + 1;
            if (the_count >= 4) {
                the_count = 0;
            }
        } while (0 < length);
        goto function_end;
    }
function_end:
    ;
}
