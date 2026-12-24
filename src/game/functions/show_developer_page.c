/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d2240.

#include "text_field.h"
#include "control.h"

extern unsigned char page_text;
extern unsigned char unread_developer_flag;
extern unsigned int page_choice_1;
extern unsigned int mouse_x;
extern unsigned int mouse_y;
extern unsigned char ui_mode;
extern unsigned int control_count;
int no_key_action(void);
int start_page_timer(unsigned int callback, unsigned int rate);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_hotspot_key(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height, unsigned int key);
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int add_drag_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int edit_page_text_field(int control);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int place_text_cursor(void);
int draw_developer_page(void);
int developer_page_action(void);
int blink_password_cursor(void);
int strcpy();

void show_developer_page(void)
{
    int the_item = 4;
    int the_index = 0;
    char this_keys[12] = {'1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '='};
    int this_saved1;
    int this_saved2;

    open_page((void *)draw_developer_page, (void *)developer_page_action, (void *)no_key_action);
    if (page_choice_1 == 0) {
        unread_developer_flag = 0;
        add_text_field(0x15e, 0x8c, 0x1d6, 0x9e, 0, 0x14, &page_text + 0x32, 8);
    }
    else if (page_choice_1 == 10) {
        for (the_item = 0; the_item < 0xe; the_item = the_item + 1) {
            add_hotspot(the_item, 100, the_item * 0xf + 0x3c, 100, 0xf);
        }
    }
    else if (page_choice_1 == 0xb) {
        add_text_field(100, 0x8c, 200, 0x9e, 0, 0x14, "", 8);
        add_text_field(100, 0xaa, 200, 0xbc, 0, 0x14, "", 0);
        add_text_field(100, 200, 200, 0xda, 0, 0x14, "", 0);
        add_text_field(100, 0xe6, 200, 0xf8, 0, 0x14, "", 0);
        strcpy(&page_text + 0x32, "welcome");
        strcpy(&page_text + 100, "240");
        strcpy(&page_text + 150, "120");
        strcpy(&page_text + 200, "1");
        add_hotspot_key(0, 0x32, 0x104, 100, 0x14, 0x400d);
        add_hotspot_key(0, 0x32, 0x122, 100, 0x14, 0x61);
        add_text_field(0xa0, 0x122, 200, 0x134, 0, 0x14, "", 0);
        strcpy(&page_text + (control_count - 1) * 5 * 10, "10");
    }
    else {
        switch (page_choice_1) {
        case 2:
            the_item = 9;
            break;
        case 3:
            the_item = 0xb;
            break;
        case 4:
            the_item = 6;
            break;
        }
        for (; 0 < the_item; the_item = the_item - 1) {
            add_hotspot(the_index, 200, the_index * 0x14 + 0x50, 300, 0x14);
            page_controls[the_index + 1].key = (int)this_keys[the_index];
            the_index = the_index + 1;
        }
        add_hotspot(the_index + 5, 0x1b8, 0x127, 0x82, 0x1e);
        page_controls[the_index + 1].key = 0x400d;
        start_page_timer((void *)blink_password_cursor, 3);
    }
    add_control(0x66, "", 0x235, 0x19d, 0, 0x401b, 0, 1, 0);
    add_drag_hotspot(100, 0x20a, 0x182, 0x2c, 0x23);
    add_drag_hotspot(0x65, 0, 0, 0x280, 0x1e0);
    show_page(0);
    if (page_choice_1 == 0) {
        this_saved1 = mouse_x;
        this_saved2 = mouse_y;
        mouse_x = text_field.right;
        mouse_y = text_field.bottom;
        ui_mode = 0xc;
        place_text_cursor();
        edit_page_text_field(1);
        mouse_x = this_saved1;
        mouse_y = this_saved2;
    }
}
