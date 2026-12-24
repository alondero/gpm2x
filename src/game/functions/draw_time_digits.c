/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052ba40.

extern int scratch_buffer;
extern int draw_picture();

void draw_time_digits(int picture, int minutes, int seconds, int fraction, int x, int the_y, int flags)
{
    int picture_3;
    int picture_2;
    int y;
    int i;
    int gap;

    gap = 6;
    i = x;
    y = the_y;
    if ((flags & 2) != 0) {
        if ((flags & 4) != 0) {
            i -= gap * 0xb;
        }
        else {
            i -= gap * 9;
        }
    }
    if ((flags & 4) != 0) {
        draw_picture(picture, i, y, 0x10, 0x10, scratch_buffer);
        i += 2;
    }
    i += gap;
    draw_picture(minutes / 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += gap;
    draw_picture(minutes % 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += 2;
    i += gap;
    draw_picture(seconds / 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += gap;
    draw_picture(seconds % 0xa, i, y, 0x10, 0x10, scratch_buffer);
    i += 4;
    i += gap;
    picture_3 = fraction / 0x64;
    draw_picture(picture_3, i, y, 0x10, 0x10, scratch_buffer);
    i += gap;
    picture_2 = (fraction - picture_3 * 0x64) / 0xa;
    draw_picture(picture_2, i, y, 0x10, 0x10, scratch_buffer);
    i += gap;
    draw_picture(fraction - (picture_3 * 0x64 + picture_2 * 0xa), i, y, 0x10, 0x10, scratch_buffer);
}
