/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f600.

#include "text_field.h"
#include "control.h"

extern unsigned char page_text;
extern unsigned int control_count;
int add_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int draw_page_text_field(int control, unsigned int length, unsigned int text, unsigned int flags);
int strcpy();

void add_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x,
    char *text, unsigned int length)
{
    add_hotspot(0, left, top, right - left, bottom - top);
    strcpy(&page_text + (control_count - 1) * 50, text);
    page_controls[control_count - 1].type = 3;
    page_controls[control_count - 1].text_x = text_x;
    page_controls[control_count - 1].pressed_picture = length;
    page_controls[control_count - 1].refresh_right = right;
    if (text_y == 0) {
        page_controls[control_count - 1].picture = top + 2;
    }
    else {
        page_controls[control_count - 1].picture = text_y;
    }
    draw_page_text_field(control_count - 1, text_x, text, length);
    text_field.cursor = 0;
}
