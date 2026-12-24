/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040d810.

extern char text_colour;
extern int draw_text();
extern int draw_centred_text();
extern int text_width();

void draw_aligned_text(int text, int x, int y, char colour, int width, int flags)
{
    int the_old_colour;
    int i;
    char unread;

    the_old_colour = text_colour;
    i = x;
    if (width == 0) {
        width = 0x280;
    }
    unread = 4;
    text_colour = colour;
    if ((flags & 2) != 0) {
        draw_text(text, x - text_width(text, 9), y, 9);
        return;
    }
    else {
        if ((flags & 4) != 0) {
            draw_centred_text(text, x, y, 9);
            return;
        }
    }
    draw_text(text, x, y, 9);
    return;
}
