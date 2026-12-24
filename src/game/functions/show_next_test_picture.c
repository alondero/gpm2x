/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d4f30.

extern unsigned char page_text;
extern unsigned int test_picture;
extern unsigned char test_picture_number;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int atoi();

void show_next_test_picture(void)
{
    int the_width;
    unsigned int entered_4;
    int this_height;

    the_width = atoi(&page_text + 0x64);
    this_height = atoi(&page_text + 0x96);
    entered_4 = atoi(&page_text + 0xc8);
    fill_area(400, 0xfa, the_width, this_height, 0xe);
    draw_picture(test_picture_number, 400, 0xfa, the_width, this_height, test_picture);
    show_area(400, 0xfa, the_width, this_height);
    test_picture_number++;

    if (entered_4 <= test_picture_number) {
        test_picture_number = 0;
    }
}
