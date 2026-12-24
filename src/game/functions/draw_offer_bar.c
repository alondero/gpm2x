/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004253d0.

extern int sponsor_order[];
int fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int restore_area(int x, int y, int width, int height);

void draw_offer_bar(int x, int y, int width, int height, int value, int term,
    int drawn)
{
    int right;
    int full_length;
    int bar;

    right = width + x - 2;
    full_length = width - 5;
    if (sponsor_order[term + 2] != 0) {
        bar = ((value - sponsor_order[term]) * full_length) / sponsor_order[term + 2]
            ;
        bar = (bar < full_length ? bar : full_length) > 0 ? (bar < full_length ? bar : full_length) : 0;
    }
    else {
        if (value >= (int)(sponsor_order + 1)[term]) {
            bar = full_length;
        }
        else {
            bar = 0;
        }
    }
    restore_area(x, y, width, height);
    if (drawn != 0) {
        fill_rectangle(right - bar, y + 2, right + 1, height + y - 2, 0xe0);
        draw_bevel(right - bar, y + 1, right + 1, height + y - 1, 10, 10, 0);
    }
}
