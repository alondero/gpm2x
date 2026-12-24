/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e0e0.

extern int page_button_pictures;
extern unsigned short walking_figure_x;
extern char walking_figure_state;
extern unsigned char walking_figure_picture;
extern int draw_picture();
extern int show_area();
extern int restore_area();

void walking_figure_step(void)
{
    char unread[24] = {0, 1, 2, 3, 4, 7, 5, 6, 7, 8, 9, 7, 7, 9, 8, 7, 6, 7, 4, 3, 2, 1, 0, 0xff};

    restore_area(walking_figure_x - 4, 0x1a0, 0x20, 0x18);
    draw_picture((unsigned char)walking_figure_picture, walking_figure_x, 0x1a0, 0x18, 0x18, page_button_pictures + 0x6720);
    show_area(walking_figure_x - 4, 0x1a0, 0x20, 0x18);
    switch (walking_figure_state) {
    case 0:
        walking_figure_x = walking_figure_x + 3;
        if (walking_figure_x >= 0x1da) {
            walking_figure_state = 1;
        }
        if (walking_figure_picture++ == 5) {
            walking_figure_picture = 0;
        }
        return;
    case 1:
        if (walking_figure_picture++ == 0xc) {
            walking_figure_state = 2;
        }
        return;
    case 2:
        walking_figure_x = walking_figure_x - 3;
        if (walking_figure_x <= 0x127) {
            walking_figure_state = 3;
        }
        if (walking_figure_picture++ == 0x11) {
            walking_figure_picture = 0xd;
        }
        return;
    case 3:
        if (walking_figure_picture++ == 0x18) {
            walking_figure_state = 0;
            walking_figure_picture = 0;
        }
        return;
    }
}
