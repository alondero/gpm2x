/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d39c0.

extern unsigned int page_choice_2;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void blink_password_cursor(void)
{
    unsigned int colour;

    if (page_choice_2 != 0) {
        colour = 0xb;
        page_choice_2 = 0;
    }
    else {
        colour = 0xf;
        page_choice_2 = 1;
    }
    draw_line(0x222, 0x136, 0x227, 0x136, colour);
    show_area(0x222, 0x136, 5, 1);
}
