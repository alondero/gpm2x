/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a8000.

extern int page_choice_1;
extern int scratch_buffer;
extern unsigned char scrutineer_picture;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void draw_next_scrutineer(void)
{
    restore_area(page_choice_1, 100, 0x46, 0x3c);
    draw_picture(scrutineer_picture, page_choice_1, 100, 0x46, 0x3c, scratch_buffer);
    scrutineer_picture++;

    if (scrutineer_picture == 6) {
        scrutineer_picture = 0;
    }
    show_area(page_choice_1, 100, 0x46, 0x3c);
}
