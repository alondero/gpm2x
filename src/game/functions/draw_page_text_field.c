/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046f3a0.

#include "text_field.h"
#include "control.h"

int draw_text_field(char *text, unsigned int flags);

void draw_page_text_field(int control, unsigned int text_x, unsigned int text, unsigned int length)
{
    text_field.left = page_controls[control].left;
    text_field.top = page_controls[control].top;
    text_field.right = page_controls[control].right;
    text_field.bottom = page_controls[control].bottom;
    text_field.text_x = text_field.left + 5;
    text_field.text_y = page_controls[control].picture;
    text_field.length = text_x;
    text_field.overtype = 0;
    draw_text_field(text, length);
}
