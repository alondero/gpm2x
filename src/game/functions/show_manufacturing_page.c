/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00461900.

extern int page_choice_2;
extern int page_choice_1;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_manufacturing_page(void);
int manufacturing_page_action(void);
int show_advice_panel(int advice);

void show_manufacturing_page(void)
{
    int the_count;
    int shown_component;
    int the_value;
    int xbase_2;
    int keys[18];
    int ypos_4;

    the_count = 0;
    shown_component = page_choice_1;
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
    open_page((void *)draw_manufacturing_page, (void *)manufacturing_page_action, (void *)ignore_key);
    add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_choice_1 == 0) {
        add_control(0, "", 500, 0x199, 2, 0x4027, 1, 9, 0);
    }
    else {
        add_control(0, "", 500, 0x199, 2, 0x4025, 1, 7, 0);
    }
    add_control(0, "", 0xf3, 0x50, 0, 0x3d, 0, 0, 8);
    add_control(0, "", 0xdf, 0x50, 0, 0x2d, 0, 0, 0x10);
    for (the_value = 0; the_value < page_choice_2; the_value = the_value + 1, shown_component = shown_component + 1) {
        if ((((shown_component != 8) && (shown_component != 9)) && (shown_component != 10)) &&
            (shown_component != 0x10)) {
            xbase_2 = 0x32;
            ypos_4 = the_count * 0x14 + 0x91;
            add_control(the_value, "", xbase_2 + 0xdc, ypos_4 - 3, 0, keys[the_count * 2], 0, 0, 8);
            add_control(the_value, "", xbase_2 + 0xc8, ypos_4 - 3, 0, keys[the_count * 2 + 1], 0, 0, 0x10);
            add_press_hotspot(the_value, xbase_2 + 0x46, ypos_4 - 2, 0x82, 0x10);
            the_count = the_count + 1;
        }
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x29);
}
