/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00405410.

int draw_pixel(int x, int y);

void draw_shallow_line(int x, int y, int width, int height, int step)
{
    int straight_step;
    int diagonal_step;
    int line_error;

    straight_step = height * 2;
    diagonal_step = straight_step - width * 2;
    line_error = straight_step - width;
    draw_pixel(x, y);
    while (width-- != 0) {
        if (0 <= line_error) {
            y = y + 1;
            line_error = line_error + diagonal_step;
        }
        else {
            line_error = line_error + straight_step;
        }
        x = x + step;
        draw_pixel(x, y);
    }
}
