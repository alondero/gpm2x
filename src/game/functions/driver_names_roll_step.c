/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eb740.

extern unsigned char roll_row;
extern unsigned int roll_y;
extern unsigned char driver_names;
extern unsigned char invented_names;
extern unsigned int graphics_buffer;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void driver_names_roll_step(void)
{
    int row;
    int this_scroll;
    int this_ypos;
    int this_xpos;

    this_scroll = roll_y;
    row = 0;
    this_ypos = 0x32;
    for (; row < 10; row = row + 1) {
        if (this_scroll < 0x32) {
            this_xpos = 0x32;
        }
        else {
            this_xpos = this_scroll;
        }
        if ((0x32 < this_xpos) && (this_xpos < 0x1fe)) {
            restore_area(this_xpos, this_ypos, 0x27e - this_xpos, 0x1e);
            draw_picture(row, this_xpos, this_ypos, 0x80, 0x1e, graphics_buffer);
            if (this_xpos + 0x82 < 0x1fe) {
                draw_aligned_text((int)((unsigned int)roll_row + row) >= 0 ? &driver_names + ((unsigned int)roll_row + row) * 0x15 : &invented_names + (-(int)((unsigned int)roll_row + row) - 1) * 0x14, this_xpos + 0x82, this_ypos, 10, 0x1fe, 0);
            }
        }
        this_scroll = this_scroll + 0x32;
        this_ypos = this_ypos + 0x23;
    }
    roll_y = roll_y - 10;
    show_area(0x32, 0x32, 0x1d6, 400);
}
