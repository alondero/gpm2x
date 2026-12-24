/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046a260.

#include "chassis.h"
#include "control.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int control_pictures;
extern int page_button_pictures;
extern int control_count;
int no_key_action(void);
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int disable_control(int control);
int add_icon_bar(void);
int fill_setup_fields(void);
int draw_car_setup_page(void);
int car_setup_page_action(void);
int add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_car_setup_page(void)
{
    int control;
    char this_text [200];

    control_pictures = page_button_pictures;
    if ((page_context == 5) || (page_context == 7)) {
        open_page(draw_car_setup_page, car_setup_page_action, no_key_action);
    }
    else {
        open_page(draw_car_setup_page, car_setup_page_action, ignore_key);
    }
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(2, "", 0x23a, 0x167, 2, 0x73, 1, 5, 0);
    if (page_context == 6) {
        disable_control(control_count - 1);
        add_control(2, "", 0x23a, 0x167, 2, 0x61, 1, 7, 0);
    }
    else {
        add_control(2, "", 0x23a, 0x135, 2, 0x6c, 1, 3, 0);
    }
    add_control(0, "", 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if (page_context == 5) {
        disable_control(control_count - 1);
    }
    add_control(2, "", 0x23a, 0x103, 2, 99, 1, 7, 0);
    add_control(2, "", 0x23a, 0x9f, 2, 0x74, 1, 9, 0);
    add_control(2, "", 0x23a, 0xd1, 2, 0x74, 1, 0xd, 0);
    if ((page_context == 7) || (page_context == 5)) {
        disable_control(control_count - 1);
        disable_control(control_count - 2);
    }
    add_control(2, "", 500, 0x199, 2, 0x61, 0, 0xb, 0);
    if ((page_context == 7) || (page_context == 0)) {
        disable_control(control_count - 1);
    }
    if (page_context == 6) {
        disable_control(control_count - 3);
        disable_control(control_count - 2);
        disable_control(control_count - 1);
    }
    sprintf(this_text, "%d",
        (int)chassis[page_choice_1][page_choice_2].gears);
    add_control(1, "", 0x4a, 0x8c, 4, 0x4026, 0, 0, 8);
    add_control(2, "", 0x36, 0x8c, 4, 0x4028, 0, 0, 0x10);
    add_text_field(0x13, 0x8c, 0x35, 0xa0, 0, 3, this_text, 0);
    page_controls[control_count - 1].value = 4;
    add_press_hotspot(3, 0x69, 0x66, 0x65, 0x3c);
    sprintf(this_text, "%d",
        (int)chassis[page_choice_1][page_choice_2].front_wing);
    add_control(0xb, "", 0xa8, 199, 4, 0x4026, 0, 0, 8);
    add_control(0xc, "", 0x94, 199, 4, 0x4028, 0, 0, 0x10);
    add_text_field(0x94, 0xdc, 0xbc, 0xee, 0, 3, this_text, 0);
    page_controls[control_count - 1].value = 0xd;
    add_press_hotspot(0xe, 0xc5, 0xb9, 0x41, 0x41);
    sprintf(this_text, "%d",
        (int)chassis[page_choice_1][page_choice_2].rear_wing);
    add_control(0x15, "", 0x15b, 199, 4, 0x4026, 0, 0, 8);
    add_control(0x16, "", 0x147, 199, 4, 0x4028, 0, 0, 0x10);
    add_text_field(0x147, 0xdc, 0x16d, 0xee, 0, 3, this_text, 0);
    page_controls[control_count - 1].value = 0x17;
    add_press_hotspot(0x18, 0x179, 0xb9, 0x3c, 0x3c);
    add_press_hotspot(0x20, 0x1c1, 0x106, 0x5a, 0x5a);
    add_control(0x1e, "", 0x19f, 0x147, 4, 0x4026, 0, 0, 8);
    add_control(0x1f, "", 0x18b, 0x147, 4, 0x4028, 0, 0, 0x10);
    add_press_hotspot(0x23, 0x20, 0x165, 0x1fd, 0x15);
    add_control(0x24, "", 0x19f, 0x17a, 0, 0, 0, 0, 8);
    add_control(0x25, "", 0x18b, 0x17a, 0, 0, 0, 0, 0x10);
    add_press_hotspot(0x34, 6, 0xb4, 0x14, 0xa4);
    add_control(0x32, "", 0x2f, 0x147, 0, 0, 0, 0, 8);
    add_control(0x33, "", 0x1b, 0x147, 0, 0, 0, 0, 0x10);
    add_control(0x28, "", 0xfc, 0x147, 0, 0, 0, 0, 8);
    add_control(0x29, "", 0xe8, 0x147, 0, 0, 0, 0, 0x10);
    sprintf(this_text, "%d",
        (int)chassis[page_choice_1][page_choice_2].ballast);
    add_text_field(0xb8, 0x147, 0xe7, 0x15b, 0, 3, this_text, 0);
    page_controls[control_count - 1].value = 0x2a;
    add_control(0x3c, "", 0x43, 0x39, 1, 0, 0, 0x57, 0x8000);
    if (((page_context == 5) || (page_context == 6)) || (page_context == 7)) {
        disable_control(control_count - 1);
    }
    add_control(0x46, "", 0x1f9, 0x3f, 1, 0, 0, 0, 0x20);
    add_control(0x47, "", 0x1f9, 0x86, 1, 0, 0, 0, 0x20);
    add_control(0x48, "", 0x178, 0x3f, 1, 0, 0, 0, 0x20);
    add_control(0x49, "", 0x178, 0x86, 1, 0, 0, 0, 0x20);
    fill_setup_fields();
    if (page_context == 6) {
        for (control = 5; control < control_count; control = control + 1) {
            if ((page_controls[control].type == 9) ||
                (page_controls[control].type == 3)) {
                disable_control(control);
            }
        }
        disable_control(5);
    }
    if (page_context == 0) {
        add_icon_bar();
    }
    show_page(0);
}
