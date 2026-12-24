/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f8b0.

#include "text_field.h"

extern char text_field_text[52];
extern int mouse_x;
extern unsigned char menu_mode;
extern unsigned char ui_mode;
int place_text_cursor(void);
int strcpy();

void open_text_field(unsigned int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int picture, unsigned int text_x, char *text, unsigned int flags)
{
    text_field.left = left;
    text_field.top = top;
    text_field.right = right;
    text_field.bottom = bottom;
    text_field.text_x = text_field.left + 5;
    text_field.text_y = picture;
    text_field.length = text_x;
    text_field.overtype = 0;
    menu_mode = ui_mode;
    ui_mode = 0xc;
    strcpy(text_field_text, text);
    text_field.target = text;
    text_field.flags = flags | 0x10;
    text_field.overtype = 1;
    mouse_x = text_field.right;
    place_text_cursor();
    text_field.is_fresh = 1;
}
