/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450380.

#include "control.h"

extern unsigned char page_text;
int label_letter_width(unsigned char letter);
int strcpy();
int tolower();

void set_up_control(int control, char *label, unsigned int key, int key_position, int picture, unsigned int flags)
{
    int x;
    char *the_cursor;
    int the_width;

    x = 0;
    the_width = page_controls[control].right - page_controls[control].left;
    the_cursor = label;
    page_controls[control].flags = flags;
    if (((key != 0) && (key_position != 0)) && ((key & 0x4000) == 0)) {
        key = tolower((int)label[key_position - 1]);
    }
    page_controls[control].key = key;
    page_controls[control].underline_width = 0;
    page_controls[control].underline_x = 0;
    if (the_cursor != (char *)0x0) {
        while (*the_cursor != 0) {
            key_position = key_position - 1;
            if (key_position == 0) {
                page_controls[control].underline_width = label_letter_width(*the_cursor) - 1;
                page_controls[control].underline_x = x;
            }
            x = x + label_letter_width(*the_cursor++);
        }
    }
    page_controls[control].text_x =
        page_controls[control].left + ((the_width - x) >> 1);
    page_controls[control].is_picture_button = picture;
    if (page_controls[control].is_picture_button != 0) {
        if ((page_controls[control].type != -0x8000) &&
            (page_controls[control].type != 0x11)) {
            page_controls[control].right = page_controls[control].left + 0x3c;
            page_controls[control].bottom = page_controls[control].top + 0x2c;
            page_controls[control].refresh_right = page_controls[control].left + 0x3c;
        }
        if (picture < 0) {
            page_controls[control].pressed_picture = picture;
            page_controls[control].picture = picture - 1;
        }
        else {
            page_controls[control].pressed_picture = picture - 1;
            page_controls[control].picture = picture;
        }
        page_controls[control].is_picture_button = 1;
    }
    strcpy(&page_text + control * 0x32, label);
}
