/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e8e0.

extern int sponsor_order[];
extern unsigned int control_count;
extern int page_choice_1;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);
int draw_sponsors_time_page(void);
int sponsors_time_page_action(void);

void show_sponsors_time_page(void)
{
    int i;
    int keys[20];
    int the_count;
    int top;
    int x;

    keys[0] = 0x31;
    keys[1] = 0x71;
    keys[2] = 0x32;
    keys[3] = 0x77;
    keys[4] = 0x33;
    keys[5] = 0x65;
    keys[6] = 0x34;
    keys[7] = 0x72;
    keys[8] = 0x35;
    keys[9] = 0x74;
    keys[10] = 0x36;
    keys[11] = 0x79;
    keys[12] = 0x37;
    keys[13] = 0x75;
    keys[14] = 0x38;
    keys[15] = 0x69;
    keys[16] = 0x39;
    keys[17] = 0x6f;
    keys[18] = 0x30;
    keys[19] = 0x70;
    the_count = 0;
    open_page(draw_sponsors_time_page, sponsors_time_page_action, ignore_key);
    add_control(0, "", 0x23a, 0xd1, 2, 0, 1, 0xb, 0);
    add_control(0, "", 0x23a, 0x103, 2, 0, 1, 7, 0);
    add_control(0, "", 0x23a, 0x135, 2, 0, 1, 5, 0);
    add_control(0, "", 0x23a, 0x167, 2, 0, 1, 9, 0);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(0, "", 500, 0x199, 2, 0x4027, 1, 0xd, 0);
    if (page_choice_1 + 10 >= 0x1a) {
        dim_control(control_count - 1, 0);
    }
    add_control(0, "", 0x1ae, 0x199, 2, 0x4025, 1, 0xf, 0);
    if (page_choice_1 - 10 < 0) {
        dim_control(control_count - 1, 0);
    }
    add_control(0, "", 0x113, 0x48, 0, 0x3d, 0, 0, 8);
    add_control(0, "", 0xff, 0x48, 0, 0x2d, 0, 0, 0x10);
    for (i = 0; (i < 10 && (page_choice_1 + i < 0x1a)); i = i + 1) {
        x = 0xd2;
        top = the_count * 0x14 + 0x9b;
        add_control(sponsor_order[i], "", 0xdc + x, top - 2, 0,
            keys[the_count * 2], 0, 0, 8);
        add_control(sponsor_order[i], "", x + 200, top - 2, 0,
            keys[the_count * 2 + 1], 0, 0, 0x10);
        add_press_hotspot(sponsor_order[i], x + 0x46, top, 0x82, 0x10);
        the_count = the_count + 1;
    }
    add_icon_bar();
    show_page(0);
}
